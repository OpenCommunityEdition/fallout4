#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>
#include <windows.h>
#include <setjmp.h>
#include <string.h>
#include <limits.h>
#include "MemoryManager.h"
#include <new>
#include <atomic>
#include <pshpack1.h>
#include <poppack.h>
#include <share.h>
#include <ctype.h>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <locale.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <utility>
#include <time.h>
#include <errno.h>

// @f4 0x141a02b10
// hkbLuaBase::openLua   hkbscriptinit.cxx:38
namespace f4m_141a02b20 {
extern "C" void hkbInternal_HksStateSettings_ctor(void* self);
extern "C" void* hkbInternal_hks_newstate(void* settings);
extern "C" char hkLuaMemoryCallback_f;

class hkbLuaBase
{
public:
    static void* openLua();
};

struct HksStateSettings
{
    char m_pad[8];
    void* m_callback;
    char m_rest[0x80];
};

// src: PC_PDB_2019 0x141a02b20
void* hkbLuaBase::openLua()
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    settings.m_callback = &hkLuaMemoryCallback_f;
    return hkbInternal_hks_newstate(&settings);
}
}   // namespace f4m_141a02b20

// @f4 0x141a02b50
// hkbLuaBase::initDebugger   hkbscriptinit.cxx:53
namespace f4m_141a02b60 {
class hkbLuaBase
{
public:
    static bool isLuaDebuggerConnected(void* vL);
};

// src: PC_PDB_2019 0x141a02b60
bool hkbLuaBase::isLuaDebuggerConnected(void* vL)
{
    return false;
}
}   // namespace f4m_141a02b60

// @f4 0x141a02b60
// hkbLuaBase::closeLuaDebugger   hkbscriptinit.cxx:92
namespace f4m_141a02b70 {
// src: PC_PDB_2019 0x141a02b70
struct hkbLuaBase
{
    static void closeLuaDebugger(void* vL);
};

// Closes the debugger session attached to the Lua state vL.
void hkbLuaBase::closeLuaDebugger(void* vL)
{
}
}   // namespace f4m_141a02b70

// @f4 0x141a02b70
// hkbLuaBase::isLuaDebuggerConnected   hkbscriptinit.cxx:106
namespace f4m_141a02b80 {
bool hkbLuaBase_isLuaDebuggerConnected()
{
    return false;
}
}   // namespace f4m_141a02b80

// @f4 0x141a02c70
// hkbLuaBase::convertToLuaState   hkbscriptinit.cxx:146
namespace f4m_141a02c80 {
// src: PC_PDB_2019 0x141a02c80  static hkbInternal::lua_State* hkbLuaBase::convertToLuaState(void* luaState)
struct hkbLuaBase_convertToLuaState
{
    hkbLuaBase_convertToLuaState();
};

hkbLuaBase_convertToLuaState::hkbLuaBase_convertToLuaState()
{
}
}   // namespace f4m_141a02c80

// @f4 0x141a02da0
// hkbInternal::HksCompilerSettings::setStrip   vm-core.cpp:338
namespace f4m_141a02db0 {
// src: PC_PDB_2019 0x141a02db0
namespace hkbInternal {
class HksCompilerSettings {
public:
    void setStrip(char const * *);
};
}

void hkbInternal::HksCompilerSettings::setStrip(char const * * value)
{
    *reinterpret_cast<char const * **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_141a02db0

// @f4 0x141a02ec0
// hkbInternal::HksStateSettings::setDefaultCompilerSettings   vm-core.cpp:380
namespace f4m_141a02ed0 {
extern uint64_t hkbInternal_HksStateSettings_getDefaultCompilerSettings(void);

void hkbInternal_HksStateSettings_setDefaultCompilerSettings(uint64_t *argument1)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_HksStateSettings_getDefaultCompilerSettings();
  *value1 = *argument1;
  value1[1] = argument1[1];
  value1[2] = argument1[2];
  value1[3] = argument1[3];
  value1[4] = argument1[4];
  return;
}
}   // namespace f4m_141a02ed0

// @f4 0x141a02f00
// hkbInternal::HksStateSettings::getDefaultCompilerSettings   vm-core.cpp:385
namespace f4m_141a02f10 {
extern unsigned char s_defaultCompilerSettings_f[];

void* hkbInternal_HksStateSettings_getDefaultCompilerSettings()
{
    return s_defaultCompilerSettings_f;
}
}   // namespace f4m_141a02f10

// @f4 0x141a02f10
// hkbInternal::hks_seterrorfunction   assert.cpp:24
namespace f4m_141a02f20 {
extern void* hksErrorFunction;

void hkbInternal_hks_seterrorfunction(void* apArg1)
{
    hksErrorFunction = apArg1;
}
}   // namespace f4m_141a02f20

// @f4 0x141a03130
// hkbInternal::hks::HksGcWeights::initialize   garbagecollectorweights.cpp:20
namespace f4m_141a03140 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
};


void hks_HksGcWeights_initialize(Object* apArg1)
{
    apArg1->m0 = 0x3c;
    apArg1->m4 = 0x54;
    apArg1->m8 = 0x78;
    apArg1->mc = 0x18;
    apArg1->m10 = 0x3c;
    apArg1->m14 = 0xc;
    apArg1->m18 = 3;
    apArg1->m1c = 4;
    apArg1->m20 = 4;
    apArg1->m24 = 4;
    apArg1->m28 = 0xc0;
    apArg1->m2c = 0xc;
}
}   // namespace f4m_141a03140

// @f4 0x141a031f0
// hkbInternal::lua_call   vm-core.cpp:826
namespace f4m_141a03200 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_call(lua_State* s, int nargs, int nresults);

    // src: PC_PDB_2019 0x141a03200
    void lua_call(lua_State* s, int nargs, int nresults)
    {
        hksi_lua_call(s, nargs, nresults);
    }
}
}   // namespace f4m_141a03200

// @f4 0x141a032d0
// hkbInternal::lua_concat   vm-core.cpp:1395
namespace f4m_141a032e0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_concat(lua_State* s, int n);

    // src: PC_PDB_2019 0x141a032e0
    void lua_concat(lua_State* s, int n)
    {
        hksi_lua_concat(s, n);
    }
}
}   // namespace f4m_141a032e0

// @f4 0x141a032e0
// hkbInternal::lua_cpcall   vm-core.cpp:938
namespace f4m_141a032f0 {
void hkbInternal_hksi_lua_cpcall();

void hkbInternal_lua_cpcall(void)
{
    hkbInternal_hksi_lua_cpcall();
    return;
}
}   // namespace f4m_141a032f0

// @f4 0x141a032f0
// hkbInternal::lua_createtable   vm-core.cpp:1416
namespace f4m_141a03300 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_createtable(lua_State* s, int narr, int nrec);

    // src: PC_PDB_2019 0x141a03300
    void lua_createtable(lua_State* s, int narr, int nrec)
    {
        hksi_lua_createtable(s, narr, nrec);
    }
}
}   // namespace f4m_141a03300

// @f4 0x141a03300
// hkbInternal::lua_dump   vm-core.cpp:1050
namespace f4m_141a03310 {
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_141a03310

// @f4 0x141a03310
// hkbInternal::lua_error   vm-core.cpp:1429
namespace f4m_141a03320 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_error(lua_State* s);

    // src: PC_PDB_2019 0x141a03320
    int lua_error(lua_State* s)
    {
        return hksi_lua_error(s);
    }
}
}   // namespace f4m_141a03320

// @f4 0x141a03320
// hkbInternal::lua_gc   vm-core.cpp:1000
namespace f4m_141a03330 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_gc(lua_State* s, int what, int data);

    // src: PC_PDB_2019 0x141a03330
    int lua_gc(lua_State* s, int what, int data)
    {
        return hksi_lua_gc(s, what, data);
    }
}
}   // namespace f4m_141a03330

// @f4 0x141a03340
// hkbInternal::lua_load   vm-core.cpp:1109
namespace f4m_141a03350 {
void hkbInternal_hksi_lua_load();

void hkbInternal_lua_load(void)
{
    hkbInternal_hksi_lua_load();
    return;
}
}   // namespace f4m_141a03350

// @f4 0x141a03350
// hkbInternal::lua_newstate   vm-core.cpp:392
namespace f4m_141a03360 {
struct Context_141a03360
{
    void* unk00;          
    void* unk08;          
    void* unk10;          
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
    uint64_t unk80;       
    uint64_t unk88;       
};

void hkbInternal_HksStateSettings_ctor(Context_141a03360* context);
void hkbInternal_hksi_hks_newstate(Context_141a03360* context);

void hkbInternal_lua_newstate(void* first, void* second)
{
    Context_141a03360 context;
    hkbInternal_HksStateSettings_ctor(&context);
    context.unk08 = first;
    context.unk10 = second;
    hkbInternal_hksi_hks_newstate(&context);
}
}   // namespace f4m_141a03360

// @f4 0x141a033a0
// hkbInternal::lua_newthread   vm-core.cpp:555
namespace f4m_141a033b0 {
namespace hkbInternal
{
    struct lua_State;
    lua_State* hksi_lua_newthread(lua_State* s);

    // src: PC_PDB_2019 0x141a033b0
    lua_State* lua_newthread(lua_State* s)
    {
        return hksi_lua_newthread(s);
    }
}
}   // namespace f4m_141a033b0

// @f4 0x141a033b0
// hkbInternal::lua_newuserdata   vm-core.cpp:1548
namespace f4m_141a033c0 {
namespace hkbInternal
{
    struct lua_State;
    void* hksi_lua_newuserdata(lua_State* s, size_t size);

    // src: PC_PDB_2019 0x141a033c0
    void* lua_newuserdata(lua_State* s, size_t size)
    {
        return hksi_lua_newuserdata(s, size);
    }
}
}   // namespace f4m_141a033c0

// @f4 0x141a033c0
// hkbInternal::lua_pcall   vm-core.cpp:914
namespace f4m_141a033d0 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc)
    {
        return hksi_lua_pcall(s, nargs, nresults, errfunc);
    }
}
}   // namespace f4m_141a033d0

// @f4 0x141a03400
// hkbInternal::lua_pushvfstring   vm-core.cpp:1228
namespace f4m_141a03410 {
void hkbInternal_hksi_lua_pushvfstring();

void hkbInternal_lua_pushvfstring(void)
{
    hkbInternal_hksi_lua_pushvfstring();
    return;
}
}   // namespace f4m_141a03410

// @f4 0x141a03410
// hkbInternal::lua_resume   vm-core.cpp:1710
namespace f4m_141a03420 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_resume(lua_State* s, int narg);

    // src: PC_PDB_2019 0x141a03420
    int lua_resume(lua_State* s, int narg)
    {
        return hksi_lua_resume(s, narg);
    }
}
}   // namespace f4m_141a03420

// @f4 0x141a03420
// hkbInternal::lua_setallocf   vm-core.cpp:1780
namespace f4m_141a03430 {
void hkbInternal_hksi_lua_setallocf();

void hkbInternal_lua_setallocf(void)
{
    hkbInternal_hksi_lua_setallocf();
    return;
}
}   // namespace f4m_141a03430

// @f4 0x141a03430
// hkbInternal::lua_typename   vm-core.cpp:1246
namespace f4m_141a03440 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_typename(lua_State* s, int tp);

    // src: PC_PDB_2019 0x141a03440
    const char* lua_typename(lua_State* s, int tp)
    {
        return hksi_lua_typename(s, tp);
    }
}
}   // namespace f4m_141a03440

// @f4 0x141a03440
// hkbInternal::lua_yield   vm-core.cpp:1766
namespace f4m_141a03450 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_yield(lua_State* s, int nresults);

    // src: PC_PDB_2019 0x141a03450
    int lua_yield(lua_State* s, int nresults)
    {
        return hksi_lua_yield(s, nresults);
    }
}
}   // namespace f4m_141a03450

// @f4 0x141a03450
// hkbInternal::hks_pushnamedcclosure   vm-core.cpp:1123
namespace f4m_141a03460 {
void hkbInternal_hksi_hks_pushnamedcclosure();

void hkbInternal_hks_pushnamedcclosure(void)
{
    hkbInternal_hksi_hks_pushnamedcclosure();
    return;
}
}   // namespace f4m_141a03460

// @f4 0x141a03460
// hkbInternal::hks_profile   vm-debug.cpp:1162
namespace f4m_141a03470 {
struct Obj_141a03470
{
    void hkbInternal_hks_profile();
};

void Obj_141a03470::hkbInternal_hks_profile()
{
}
}   // namespace f4m_141a03470

// @f4 0x141a03470
// hkbInternal::hks_dump   vm-core.cpp:1036
namespace f4m_141a03480 {
void hkbInternal_hksi_hks_dump();

void hkbInternal_hks_dump(void)
{
    hkbInternal_hksi_hks_dump();
    return;
}
}   // namespace f4m_141a03480

// @f4 0x141a03480
// hkbInternal::hks_dumpstats   vm-core.cpp:610
namespace f4m_141a03490 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_dumpstats(lua_State* s);

    // src: PC_PDB_2019 0x141a03490
    void hks_dumpstats(lua_State* s)
    {
        hksi_hks_dumpstats(s);
    }
}
}   // namespace f4m_141a03490

// @f4 0x141a03490
// hkbInternal::hks_tick   vm-debug.cpp:1211
namespace f4m_141a034a0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a034a0
void hks_tick(lua_State* s)
{
}

}
}   // namespace f4m_141a034a0

// @f4 0x141a034a0
// hkbInternal::hks_load   vm-core.cpp:1095
namespace f4m_141a034b0 {
void hkbInternal_hksi_hks_load();

void hkbInternal_hks_load(void)
{
    hkbInternal_hksi_hks_load();
    return;
}
}   // namespace f4m_141a034b0

// @f4 0x141a034b0
// hkbInternal::hks_newstate   vm-core.cpp:508
namespace f4m_141a034c0 {
void hkbInternal_hksi_hks_newstate();

void hkbInternal_hks_newstate(void)
{
    hkbInternal_hksi_hks_newstate();
    return;
}
}   // namespace f4m_141a034c0

// @f4 0x141a034c0
// hkbInternal::hks_setname   vm-core.cpp:294
namespace f4m_141a034d0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_setname(lua_State* s, const char* name);

    // src: PC_PDB_2019 0x141a034d0
    void hks_setname(lua_State* s, const char* name)
    {
        hksi_hks_setname(s, name);
    }
}
}   // namespace f4m_141a034d0

// @f4 0x141a034d0
// hkbInternal::hks_getname   vm-core.cpp:309
namespace f4m_141a034e0 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_hks_getname(lua_State* s);

    // src: PC_PDB_2019 0x141a034e0
    const char* hks_getname(lua_State* s)
    {
        return hksi_hks_getname(s);
    }
}
}   // namespace f4m_141a034e0

// @f4 0x141a034e0
// hkbInternal::hks_graphheap   vm-core.cpp:1793
namespace f4m_141a034f0 {
void hkbInternal_hksi_hks_graphheap();

void hkbInternal_hks_graphheap(void)
{
    hkbInternal_hksi_hks_graphheap();
    return;
}
}   // namespace f4m_141a034f0

// @f4 0x141a034f0
// hkbInternal::hks_memorystats   vm-core.cpp:1806
namespace f4m_141a03500 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_memorystats(lua_State* s, char const* filename);

    // src: PC_PDB_2019 0x141a03500
    void hks_memorystats(lua_State* s, char const* filename)
    {
        hksi_hks_memorystats(s, filename);
    }
}
}   // namespace f4m_141a03500

// @f4 0x141a03510
// hkbInternal::lua_gethookcount   vm-debug.cpp:83
namespace f4m_141a03520 {
void hkbInternal_hksi_lua_gethookcount();

void hkbInternal_lua_gethookcount(void)
{
    hkbInternal_hksi_lua_gethookcount();
    return;
}
}   // namespace f4m_141a03520

// @f4 0x141a03520
// hkbInternal::lua_gethookmask   vm-debug.cpp:98
namespace f4m_141a03530 {
void hkbInternal_hksi_lua_gethookmask();

void hkbInternal_lua_gethookmask(void)
{
    hkbInternal_hksi_lua_gethookmask();
    return;
}
}   // namespace f4m_141a03530

// @f4 0x141a03530
// hkbInternal::lua_sethook   vm-debug.cpp:133
namespace f4m_141a03540 {
void hkbInternal_hksi_lua_sethook();

void hkbInternal_lua_sethook(void)
{
    hkbInternal_hksi_lua_sethook();
    return;
}
}   // namespace f4m_141a03540

// @f4 0x141a03540
// hkbInternal::lua_getinfo   vm-debug.cpp:817
namespace f4m_141a03550 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03550
    int lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
    {
        return hksi_lua_getinfo(s, what, ar);
    }
}
}   // namespace f4m_141a03550

// @f4 0x141a03550
// hkbInternal::lua_getlocal   vm-debug.cpp:841
namespace f4m_141a03560 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03560
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_getlocal(s, ar, n);
    }
}
}   // namespace f4m_141a03560

// @f4 0x141a03560
// hkbInternal::lua_getstack   vm-debug.cpp:895
namespace f4m_141a03570 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03570
    int lua_getstack(lua_State* s, int level, lua_Debug* ar)
    {
        return hksi_lua_getstack(s, level, ar);
    }
}
}   // namespace f4m_141a03570

// @f4 0x141a03570
// hkbInternal::lua_getupvalue   vm-debug.cpp:959
namespace f4m_141a03580 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a03580
    const char* lua_getupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_getupvalue(s, funcindex, n);
    }
}
}   // namespace f4m_141a03580

// @f4 0x141a03580
// hkbInternal::lua_setlocal   vm-debug.cpp:988
namespace f4m_141a03590 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03590
    const char* lua_setlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_setlocal(s, ar, n);
    }
}
}   // namespace f4m_141a03590

// @f4 0x141a03590
// hkbInternal::lua_setupvalue   vm-debug.cpp:1057
namespace f4m_141a035a0 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a035a0
    const char* lua_setupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_setupvalue(s, funcindex, n);
    }
}
}   // namespace f4m_141a035a0

// @f4 0x141a035a0
// hkbInternal::hks_error   vm-core.cpp:1504
namespace f4m_141a035b0 {
void hkbInternal_hksi_hks_error();

void hkbInternal_hks_error(void)
{
    hkbInternal_hksi_hks_error();
    return;
}
}   // namespace f4m_141a035b0

// @f4 0x141a035b0
// hkbInternal::hks_pushcclosure   vm-core.cpp:1162
namespace f4m_141a035c0 {
void hkbInternal_hksi_hks_pushcclosure();

void hkbInternal_hks_pushcclosure(void)
{
    hkbInternal_hksi_hks_pushcclosure();
    return;
}
}   // namespace f4m_141a035c0

// @f4 0x141a035c0
// hkbInternal::hks_setfname   vm-debug.cpp:1251
namespace f4m_141a035d0 {
void hkbInternal_hksi_hks_setfname();

void hkbInternal_hks_setfname(void)
{
    hkbInternal_hksi_hks_setfname();
    return;
}
}   // namespace f4m_141a035d0

// @f4 0x141a035d0
// hkbInternal::hks_setgcweights   vm-core.cpp:1844
namespace f4m_141a035e0 {
void hkbInternal_hksi_hks_setgcweights();

void hkbInternal_hks_setgcweights(void)
{
    hkbInternal_hksi_hks_setgcweights();
    return;
}
}   // namespace f4m_141a035e0

// @f4 0x141a035e0
// hkbInternal::hks_getgcweights   vm-core.cpp:1856
namespace f4m_141a035f0 {
void hkbInternal_hksi_hks_getgcweights();

void hkbInternal_hks_getgcweights(void)
{
    hkbInternal_hksi_hks_getgcweights();
    return;
}
}   // namespace f4m_141a035f0

// @f4 0x141a035f0
// hkbInternal::hks_debugprint   vm-debug.cpp:53
namespace f4m_141a03600 {
void hkbInternal_hksi_hks_debugprint();

void hkbInternal_hks_debugprint(void)
{
    hkbInternal_hksi_hks_debugprint();
    return;
}
}   // namespace f4m_141a03600

// @f4 0x141a03600
// hkbInternal::hks_debugbreakpoint   vm-core.cpp:1831
namespace f4m_141a03610 {
void hkbInternal_hksi_hks_debugbreakpoint();

void hkbInternal_hks_debugbreakpoint(void)
{
    hkbInternal_hksi_hks_debugbreakpoint();
    return;
}
}   // namespace f4m_141a03610

// @f4 0x141a03610
// hkbInternal::hks_structname   vm-core_struct.cpp:66
namespace f4m_141a03620 {
void hkbInternal_hksi_hks_structname();

void hkbInternal_hks_structname(void)
{
    hkbInternal_hksi_hks_structname();
    return;
}
}   // namespace f4m_141a03620

// @f4 0x141a03620
// hkbInternal::hks_structid   vm-core_struct.cpp:148
namespace f4m_141a03630 {
void hkbInternal_hksi_hks_structid();

void hkbInternal_hks_structid(void)
{
    hkbInternal_hksi_hks_structid();
    return;
}
}   // namespace f4m_141a03630

// @f4 0x141a03630
// hkbInternal::hks_newstruct   vm-core_struct.cpp:107
namespace f4m_141a03640 {
void hkbInternal_hksi_hks_newstruct();

void hkbInternal_hks_newstruct(void)
{
    hkbInternal_hksi_hks_newstruct();
    return;
}
}   // namespace f4m_141a03640

// @f4 0x141a03640
// hkbInternal::hksL_checkstruct   vm-aux.cpp:1570
namespace f4m_141a03650 {
void hkbInternal_hksi_hksL_checkstruct();

void hkbInternal_hksL_checkstruct(void)
{
    hkbInternal_hksi_hksL_checkstruct();
    return;
}
}   // namespace f4m_141a03650

// @f4 0x141a03650
// hkbInternal::hks_combine   vm-core.cpp:1983
namespace f4m_141a03660 {
void hkbInternal_hksi_hks_combine();

void hkbInternal_hks_combine(void)
{
    hkbInternal_hksi_hks_combine();
    return;
}
}   // namespace f4m_141a03660

// @f4 0x141a036a0
// hkbInternal::hksi_lua_close   vm-core.cpp:617
namespace f4m_141a036b0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a036b0
void hksi_lua_close(lua_State* s)
{
}

}
}   // namespace f4m_141a036b0

// @f4 0x141a03810
// hkbInternal::hksi_lua_cpcall   vm-core.cpp:922
namespace f4m_141a03820 {
struct StampEntry_141a03820 {
    uint32_t kind;        
    void* object;         
};

struct OwnerData_141a03820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    StampEntry_141a03820* entry; 
};

void hkbInternal_hksi_hks_pushcclosure(void* self, void* arg, void* unused, uint32_t zero, uint32_t zeroStack, uint32_t zeroStack2);
void hkbInternal_hksi_lua_pcall(void* self, uint32_t count, void* unused, uint32_t zero);

void hkbInternal_hksi_lua_cpcall(OwnerData_141a03820* owner, void* arg, void* object)
{
    hkbInternal_hksi_hks_pushcclosure(owner, arg, 0, 0, 0, 0);

    StampEntry_141a03820* entry = owner->entry;
    entry->object = object;
    entry->kind = 2;
    owner->entry = entry + 1;

    hkbInternal_hksi_lua_pcall(owner, 1, 0, 0);
}
}   // namespace f4m_141a03820

// @f4 0x141a038b0
// hkbInternal::hksi_lua_dump   vm-core.cpp:1044
namespace f4m_141a038c0 {
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_hksi_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_141a038c0

// @f4 0x141a038c0
// hkbInternal::hksi_lua_error   vm-core.cpp:1423
namespace f4m_141a038d0 {
void hkbInternal_hksi_hks_error(void*, unsigned int);

void hkbInternal_hksi_lua_error(void* apArg1)
{
    hkbInternal_hksi_hks_error(apArg1, 0xffffff9c);
}
}   // namespace f4m_141a038d0

// @f4 0x141a03a40
// hkbInternal::hksi_lua_load   vm-core.cpp:1103
namespace f4m_141a03a50 {
extern void hkbInternal_hksi_hks_load(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_lua_load(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkbInternal_hksi_hks_load((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141a03a50

// @f4 0x141a04180
// hkbInternal::hksi_lua_typename   vm-core.cpp:1236
namespace f4m_141a04190 {
// src: PC_PDB_2019 0x141a04190

namespace hkbInternal
{
struct lua_State;

extern char const* DAT_14383b658[];

char const* hksi_lua_typename(lua_State* s, int tp)
{
    return DAT_14383b658[tp];
}
}
}   // namespace f4m_141a04190

// @f4 0x141a04290
// hkbInternal::hksi_hks_pushnamedcclosure   vm-core.cpp:1117
namespace f4m_141a042a0 {
// src: PC_PDB_2019 0x141a042a0
//
// hksi_hks_pushnamedcclosure: pushes a C closure and gives it a name, with the
// profiler flag forwarded and no extra closure values.

namespace hkbInternal
{
struct lua_State;

void hksi_hks_pushcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName, int uiFlags,
                           int bTreatClosureAsFuncForProf);

void hksi_hks_pushnamedcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName,
                                int bTreatClosureAsFuncForProf)
{
	hksi_hks_pushcclosure(s, pfn, n, functionName, 0, bTreatClosureAsFuncForProf);
}
}
}   // namespace f4m_141a042a0

// @f4 0x141a044b0
// hkbInternal::hksi_hks_load   vm-core.cpp:1058
namespace f4m_141a044c0 {
int hkbInternal_hks_Compiler(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName);

int hkbInternal_hksi_hks_load(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName)
{
    return hkbInternal_hks_Compiler(pState, pOptions, pReader, pReaderData, pChunkName ? pChunkName : "?");
}
}   // namespace f4m_141a044c0

// @f4 0x141a04a00
// hkbInternal::hksi_hks_graphheap   vm-core.cpp:1787
namespace f4m_141a04a10 {
namespace hkbInternal {
struct lua_State;
namespace hks {
class HeapVisualizer {
public:
    HeapVisualizer(lua_State* s, const char* filename);
    virtual ~HeapVisualizer();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}
void hksi_hks_graphheap(lua_State* s, const char* filename);
}

// src: PC_PDB_2019 0x141a04a10
void hkbInternal::hksi_hks_graphheap(lua_State* s, const char* filename) {
    hks::HeapVisualizer visualizer(s, filename);
}
}   // namespace f4m_141a04a10

// @f4 0x141a04ad0
// hkbInternal::hksi_lua_gethookcount   vm-debug.cpp:76
namespace f4m_141a04ae0 {
struct Record_141a04ae0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned int unkd0;
    int value;
};
int hkbInternal_hksi_lua_gethookcount(const Record_141a04ae0* record)
{
    return record->value;
}
}   // namespace f4m_141a04ae0

// @f4 0x141a04ae0
// hkbInternal::hksi_lua_gethookmask   vm-debug.cpp:91
namespace f4m_141a04af0 {
struct Record_141a04af0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    int value;
};
int hkbInternal_hksi_lua_gethookmask(const Record_141a04af0* record)
{
    return record->value;
}
}   // namespace f4m_141a04af0

// @f4 0x141a04af0
// hkbInternal::hksi_lua_sethook   vm-debug.cpp:106
namespace f4m_141a04b00 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
};


int hkbInternal_hksi_lua_sethook(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->md4 = apArg4;
    apArg1->me0 = 0;
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->md8 = 0;
            apArg1->mc8 = apArg2;
            apArg1->md0 = apArg3;
            return 1;
        }
    }
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return 1;
}
}   // namespace f4m_141a04b00

// @f4 0x141a05460
// hkbInternal::hksi_hks_debugbreakpoint   vm-core.cpp:1813
namespace f4m_141a05470 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The debug breakpoint handler is stubbed out.
// src: PC_PDB_2019 0x141a05470
int hksi_hks_debugbreakpoint(lua_State* s, const char* message)
{
    return 0;
}

}
}   // namespace f4m_141a05470

// @f4 0x141a05470
// hkbInternal::hksi_hks_setgcweights   vm-core.cpp:1839
namespace f4m_141a05480 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hks_GarbageCollector_setWeights(void*);

void hkbInternal_hksi_hks_setgcweights(Object* apArg1)
{
    hks_GarbageCollector_setWeights(&apArg1->m10->m58);
}
}   // namespace f4m_141a05480

// @f4 0x141a05490
// hkbInternal::hksi_hks_getgcweights   vm-core.cpp:1851
namespace f4m_141a054a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};


void* hkbInternal_hksi_hks_getgcweights(Object* apArg1)
{
    return &apArg1->m10->m64;
}
}   // namespace f4m_141a054a0

// @f4 0x141a05a50
// hkbInternal::hksi_hks_createstruct   vm-core_struct.cpp:156
namespace f4m_141a05a60 {
extern uint64_t hks_StructUtil_newInstance(void);

void hkbInternal_hksi_hks_createstruct(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  value2 = hks_StructUtil_newInstance();
  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = value2;
  *value1 = 0xc;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a05a60

// @f4 0x141a05f10
// hkbInternal::hkss_stringCopy   hksstring.cpp:18
namespace f4m_141a05f20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void hkbInternal_hkss_stringCopy(char* destination, uint64_t destinationSize, const char* source);
}

void hkbInternal::hkbInternal_hkss_stringCopy(char* destination, uint64_t destinationSize, const char* source)
{
    strncpy_s(destination, destinationSize, source, (size_t)-1);
    destination[destinationSize - 1] = 0;
}
}   // namespace f4m_141a05f20

// @f4 0x141a05f40
// hkbInternal::hkss_stringPrint   hksstring.cpp:61
namespace f4m_141a05f50 {
// addr: 0x141a05f50
// src: reasoned name

int hkbInternal_hkss_stringPrint(char* buffer, size_t fallback, const char* format, ...)
{
    va_list args;
    __va_start(&args, format);
    int result = _vsnprintf_s(buffer, fallback, (size_t)-1, format, args);
    if (result < 0)
        return (int)fallback;
    return result;
}
}   // namespace f4m_141a05f50

// @f4 0x141a05f80
// hkbInternal::hkss_stringPrintVector   hksstring.cpp:33
namespace f4m_141a05f90 {
extern "C" int (__cdecl* imp_vsnprintf_s)(char*, size_t, size_t, const char*, va_list);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a05f90
int hkss_stringPrintVector(char* __restrict destination, unsigned __int64 destinationSize, const char* format, va_list args)
{
    int written = imp_vsnprintf_s(destination, destinationSize, static_cast<size_t>(-1), format, args);
    if (written == -1) written = static_cast<int>(destinationSize) - 1;
    destination[destinationSize - 1] = 0;
    return written;
}

} // namespace hkbInternal
}   // namespace f4m_141a05f90

// @f4 0x141a05fc0
// hkbInternal::hks::MemoryManager::init   memorymanager.cpp:112
namespace f4m_141a05fd0 {
void hks_MemoryManager_init(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  memset((void *)(argument1), (int)(0), (size_t)(0x58));
  *argument1 = argument2;
  argument1[1] = argument3;
  argument1[3] = 0x5a8;
  argument1[4] = 0x5a8;
  return;
}
}   // namespace f4m_141a05fd0

// @f4 0x141a064c0
// hkbInternal::hks::MemoryManager::release   memorymanager.cpp:191
namespace f4m_141a064d0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hks_MemoryManager_release(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  argument1[3] = argument1[3] - argument3;
                     ((Callback4V)(*argument1))((uint64_t)(argument1[1]), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a064d0

// @f4 0x141a064e0
// hkbInternal::hks::InternString::getStringMemory   internstring.cpp:44
namespace f4m_141a064f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b];
    unsigned char m1b; // +0x1b
};

void hkbInternal_hks_getMemoryNoSweep(void*, void*, int);

void hks_InternString_getStringMemory(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_getMemoryNoSweep(apArg1, &apArg2->m1b, 0x1c);
}
}   // namespace f4m_141a064f0

// @f4 0x141a06700
// hkbInternal::hks::StringTable::naturalPosition   internstring.cpp:247
namespace f4m_141a06710 {
uint32_t hks_StringTable_naturalPosition(int64_t *argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)
                    (*argument1 + (uint64_t)(*(uint32_t *)((int64_t)argument1 + 0xc) & argument2) * 8) +
                  0x10) & *(uint32_t *)((int64_t)argument1 + 0xc);
}
}   // namespace f4m_141a06710

// @f4 0x141a06730
// hkbInternal::hks::StringTable::internHashed   internstring.cpp:166
namespace f4m_141a06740 {
void hks_StringTable_real_intern_inplace(void* a, void* b, void* c, void* d, void* e, uint32_t f);

void hks_StringTable_internHashed(void* a, void* b, void* c, void* d, uint32_t stackArg)
{
    hks_StringTable_real_intern_inplace(a, b, 0, c, d, stackArg);
}
}   // namespace f4m_141a06740

// @f4 0x141a06d50
// hkbInternal::hks::StringTable::popPinnedStack   internstring.cpp:238
namespace f4m_141a06d60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hks_MemoryManager_release(void*, void*, int, int);
void hks_StringPinner_dtor(void*, void*);

void hks_StringTable_popPinnedStack(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m10->m8;
    hks_StringPinner_dtor(apArg1->m10, apArg2);
    hks_MemoryManager_release(apArg2->m10, apArg1->m10, 0x128, 0x1e);
    apArg1->m10 = (Object2*)value;
}
}   // namespace f4m_141a06d60

// @f4 0x141a07870
// hkbInternal::hks::CallStack::recoverFromError   callstack.cpp:147
namespace f4m_141a07880 {
extern void hkbInternal_hks_closePendingUpvalues(uint64_t, uint64_t);

void hks_CallStack_recoverFromError(int64_t *argument1,uint64_t argument2,int argument3,uint64_t argument4)
{
  hkbInternal_hks_closePendingUpvalues((uint64_t)(argument2), (uint64_t)(argument4));
  argument1[2] = *argument1 + (int64_t)argument3 * 0x18;
  return;
}
}   // namespace f4m_141a07880

// @f4 0x141a07b70
// hkbInternal::hks::CallStack::isLua   callstack.cpp:207
namespace f4m_141a07b80 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hks_CallStack_getFunction();

bool hks_CallStack_isLua()
{
    return ((hks_CallStack_getFunction()->m0 & 0xf) == 9);
}
}   // namespace f4m_141a07b80

// @f4 0x141a07b90
// hkbInternal::hks::CallStack::getLuaFunction   callstack.cpp:212
namespace f4m_141a07ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

Object* hks_CallStack_getFunction();

void* hks_CallStack_getLuaFunction()
{
    return hks_CallStack_getFunction()->m8;
}
}   // namespace f4m_141a07ba0

// @f4 0x141a07bb0
// hkbInternal::hks::CallStack::getTailCallDepth   callstack.cpp:218
namespace f4m_141a07bc0 {
struct Object_141a07bc0
{
    uint64_t unk00;
    uint64_t unk08;
    int16_t value;      
};

struct Container_141a07bc0
{
    Object_141a07bc0* entries;   
};

int hks_CallStack_getTailCallDepth(Container_141a07bc0* self, int index)
{
    return self->entries[index].value;
}
}   // namespace f4m_141a07bc0

// @f4 0x141a0a330
// hkbInternal::hks::GarbageCollector::saveTableValue   garbagecollector.cpp:1233
namespace f4m_141a0a340 {
void hks_GarbageCollector_saveTableValue(int64_t argument1,uint64_t *argument2)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *(uint64_t *)(argument1 + 0xc0) = *argument2;
    *(uint64_t *)(argument1 + 200) = argument2[1];
  }
  return;
}
}   // namespace f4m_141a0a340

// @f4 0x141a0a390
// hkbInternal::hks::GarbageCollector::profileDumpAllocations   garbagecollector.cpp:2273
namespace f4m_141a0a3a0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    void profileDumpAllocations() const;
};

}
}

// Allocation profiling is not compiled in.
// src: PC_PDB_2019 0x141a0a3a0
void hkbInternal::hks::GarbageCollector::profileDumpAllocations() const
{
}
}   // namespace f4m_141a0a3a0

// @f4 0x141a0a3a0
// hkbInternal::hks::GarbageCollector::clearTableValue   garbagecollector.cpp:1244
namespace f4m_141a0a3b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
namespace hks
{
struct GarbageCollector
{
    uint8_t unknown000[0x40];
    void* jumpPoint;
    uint8_t unknown048[0x78];
    uint32_t safeTableValue;
};
}
}

void hks_GarbageCollector_clearTableValue(hkbInternal::hks::GarbageCollector* object)
{
    if (object->jumpPoint == 0)
        object->safeTableValue = 0;
}
}   // namespace f4m_141a0a3b0

// @f4 0x141a0a3e0
// hkbInternal::hks::GarbageCollector::clearValue   garbagecollector.cpp:1258
namespace f4m_141a0a3f0 {
struct Object_141a0a3f0
{
    uint8_t unk000[0xe8];   
    uint32_t unk0e8;        
};

void hks_GarbageCollector_clearValue(Object_141a0a3f0* object)
{
    object->unk0e8 = 0;
}
}   // namespace f4m_141a0a3f0

// @f4 0x141a0a400
// hkbInternal::hks::GarbageCollector::checkStep   garbagecollector.cpp:308
namespace f4m_141a0a410 {
struct Object_141a0a570;

struct Stream_141a0a410 {
    uint8_t unk00[4];
    uint32_t unk04;              
    uint8_t unk08[0x34];
    uint32_t unk3c;              
    uint8_t unk40[8];
    void* unk48;                 
    uint8_t unk50[8];
    struct Object_141a0a410* unk58;  
    uint8_t unk60[0xb4];
    uint32_t unk114;             
    uint8_t unk118;              
    uint8_t unk119[7];
    int (__fastcall* unk120)(void*);  
    uint64_t unk128;             
    int32_t unk130;              
};

struct Object_141a0a410 {
    uint8_t unk00[0x18];
    uint64_t unk18;
};
int hks_GarbageCollector_increment(Object_141a0a570*,void*,int,int);

void hks_GarbageCollector_checkStep(Stream_141a0a410* stream, void* data, uint32_t amount)
{
    stream->unk130 -= amount;
    Object_141a0a410* buffer = stream->unk58;
    if (buffer->unk18 > stream->unk128)
    {
        if (stream->unk130 <= 0)
        {
            if (stream->unk118 == 0)
            {
                int (__fastcall* callback)(void*) = stream->unk120;
                stream->unk130 = 0x13d;
                if (callback == 0 || callback(stream->unk48) == 0)
                {
                    stream->unk04 = stream->unk114 * stream->unk3c * 0x13d;
                    hks_GarbageCollector_increment((Object_141a0a570*)stream, data, 0, 0);
                }
            }
        }
    }
}
}   // namespace f4m_141a0a410

// @f4 0x141a0a510
// hkbInternal::hks::GarbageCollector::setStepMul   garbagecollector.cpp:383
namespace f4m_141a0a520 {
struct State_141a0a520
{
    int32_t unk00;        
    int32_t unk04;        
    int32_t unk08;        
    uint8_t unk0c[0x30];
    int32_t unk3c;        
    uint8_t unk40[0xd4];
    int32_t unk114;       
};

int32_t hks_GarbageCollector_setStepMul(State_141a0a520* state, int32_t count)
{
    int32_t previous = state->unk114;

    if (count > 0)
    {
        int32_t stride = state->unk3c;
        state->unk114 = count;
        state->unk00 = 1;
        int32_t total = stride * count;
        state->unk08 = total;
        state->unk04 = total;
    }
    else
    {
        int32_t stride = state->unk3c;
        state->unk114 = 1;
        state->unk00 = (int32_t)0x80000000;
        state->unk08 = stride;
        state->unk04 = stride;
    }

    return previous;
}
}   // namespace f4m_141a0a520

// @f4 0x141a0a560
// hkbInternal::hks::GarbageCollector::stepNonIncremental   garbagecollector.cpp:363
namespace f4m_141a0a570 {
struct Object_141a0a570
{
    int flags;                   
    uint8_t unk04[0x44];
    void* unk48;                 
    uint8_t unk50[0xd0];
    int (*callback)(void*);      
};

int hks_GarbageCollector_increment(Object_141a0a570* object, void* arg, int count, int flags);

int hks_GarbageCollector_stepNonIncremental(Object_141a0a570* object, void* arg, int count)
{
    if (object->callback != 0)
    {
        if (object->callback(object->unk48))
            return 0;
    }

    int savedFlags = object->flags;
    object->flags = 0x80000000;
    int result = hks_GarbageCollector_increment(object, arg, count, -1);
    object->flags = savedFlags;
    return result;
}
}   // namespace f4m_141a0a570

// @f4 0x141a0a5e0
// hkbInternal::hks::GarbageCollector::stepIncremental   garbagecollector.cpp:338
namespace f4m_141a0a5f0 {
// src: PC_PDB_2019 0x141a0a5f0

namespace hkbInternal
{

struct lua_State;

namespace hks
{

enum GC_Call_Type
{
    GC_CALL_NONE = 0
};

class MemoryManager;

// One cost weight per garbage collection step.
class HksGcWeights
{
public:
    int m_weight[12];
};

// A stack of states visited by one collection phase.
template <int N>
class StateStack
{
public:
    lua_State* m_states[N];
};

// A script value: the type tag followed by the value itself.
class HksObject
{
public:
    unsigned int m_type;
    union
    {
        void* p;
        double n;
        bool b;
    } m_value;
};

class GarbageCollector
{
public:
    int stepIncremental(lua_State* callingState, GC_Call_Type callType, int size);

private:
    int increment(lua_State* callingState, GC_Call_Type callType, int size);

public:
    int m_target;                              // 0x00
    int m_stepsLeft;                           // 0x04
    int m_stepLimit;                           // 0x08
    HksGcWeights m_costs;                      // 0x0c
    int m_unit;                                // 0x3c
    void* m_jumpPoint;                         // 0x40
    lua_State* m_mainState;                    // 0x48
    lua_State* m_finalizerState;               // 0x50
    MemoryManager* m_memory;                   // 0x58
    int m_phase;                               // 0x60
    StateStack<2> m_resumeStack;               // 0x68
    StateStack<3> m_greyStack;                 // 0x78
    StateStack<3> m_remarkStack;               // 0x90
    StateStack<2> m_weakStack;                 // 0xa8
    int m_finalizing;                          // 0xb8
    HksObject m_safeTableValue;                // 0xc0
    lua_State* m_startOfStateStackList;        // 0xd0
    lua_State* m_endOfStateStackList;          // 0xd8
    lua_State* m_currentState;                 // 0xe0
    HksObject m_safeValue;                     // 0xe8
    void* m_compiler;                          // 0xf8
    void* m_bytecodeReader;                    // 0x100
    void* m_bytecodeWriter;                    // 0x108
    int m_pauseMultiplier;                     // 0x110
    int m_stepMultiplier;                      // 0x114
    bool m_stopped;                            // 0x118
    int (*m_gcPolicy)(lua_State*);             // 0x120
};

int GarbageCollector::stepIncremental(lua_State* callingState, GC_Call_Type callType, int size)
{
    if (m_gcPolicy && m_gcPolicy(m_mainState))
        return 0;

    if (size)
        m_stepLimit = m_unit * size;

    int previousTarget = m_target;
    m_stepsLeft = m_stepLimit;
    m_target = 1;

    int result = increment(callingState, callType, size);
    m_target = previousTarget;
    return result;
}

} // namespace hks

} // namespace hkbInternal
}   // namespace f4m_141a0a5f0

// @f4 0x141a0a790
// hkbInternal::hks::GarbageCollector::setWeights   garbagecollector.cpp:2301
namespace f4m_141a0a7a0 {
namespace hkbInternal
{
	namespace hks
	{
		struct HksGcWeights
		{
			int calculateScale();

			int m_initialTimeMs;
			int m_maxTimeMs;
			int m_incrementalWorkUnits;
			int m_workUnitsPerMs;
			int m_maxWorkUnits;
			int m_stepMultiplier;
			int m_pauseMultiplier;
			int m_stringWeight;
			int m_userdataWeight;
			int m_tableWeight;
			int m_closureWeight;
			int m_otherWeight;
		};

		class GarbageCollector
		{
		public:
			void setWeights(const HksGcWeights& weights);

			uint8_t unk00[0xC];
			HksGcWeights m_weights;  // 0C
			int m_scale;             // 3C
		};

		// src: PC_PDB_2019 0x141a0a7a0
		void GarbageCollector::setWeights(const HksGcWeights& weights)
		{
			m_weights = weights;
			m_scale = m_weights.calculateScale();
		}
	}
}
}   // namespace f4m_141a0a7a0

// @f4 0x141a0b4f0
// hkbInternal::hks_obj_setmetatable   hksobject.cpp:254
namespace f4m_141a0b500 {
void hkbInternal_hks_setMetaTable();

int hkbInternal_hks_obj_setmetatable()
{
    hkbInternal_hks_setMetaTable();
    return 0;
}
}   // namespace f4m_141a0b500

// @f4 0x141a0c180
// hkbInternal::hks::StructProto::canAddSlot   hksstruct.cpp:188
namespace f4m_141a0c190 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
};


uint32_t hks_StructProto_canAddSlot(Object* __restrict apArg1)
{
    auto t1 = apArg1->m0;
    return ((unsigned __int64)(((((((((t1))))))))) < 0xe0);
}
}   // namespace f4m_141a0c190

// @f4 0x141a0c1a0
// hkbInternal::hks::StructProto::checkNewSlotName   hksstruct.cpp:194
namespace f4m_141a0c1b0 {
uint64_t hks_StructProto_checkNewSlotName(uint64_t *argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value2 = 0;
  if (*argument1 != 0) {
    value1 = argument1 + 4;
    do {
      if (*value1 == argument2) {
        return 0;
      }
      value2 = value2 + 1;
      value1 = value1 + 3;
    } while (value2 < *argument1);
  }
  return 1;
}
}   // namespace f4m_141a0c1b0

// @f4 0x141a0c1d0
// hkbInternal::hks::StructProto::addSlot   hksstruct.cpp:134
namespace f4m_141a0c1e0 {
void hks_StructProto_addSlotImpl(void*, void*, int, int);

void hks_StructProto_addSlot(void* apArg1, void* apArg2)
{
    hks_StructProto_addSlotImpl(apArg1, apArg2, 0, 0xffff);
}
}   // namespace f4m_141a0c1e0

// @f4 0x141a0c1f0
// hkbInternal::hks::StructProto::addSlot   hksstruct.cpp:142
namespace f4m_141a0c200 {
void hks_StructProto_addSlotImpl(void*, void*, void*, int);

void hks_StructProto_addSlot_2(void* apArg1, void* apArg2, void* apArg3)
{
    hks_StructProto_addSlotImpl(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace f4m_141a0c200

// @f4 0x141a0c210
// hkbInternal::hks::StructProto::addSlot   hksstruct.cpp:152
namespace f4m_141a0c220 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    unsigned short m14; // +0x14
};

void hks_StructProto_addSlotImpl(void*, void*, int, int);

void hks_StructProto_addSlot_3(void* apArg1, void* apArg2, Object* apArg3)
{
    hks_StructProto_addSlotImpl(apArg1, apArg2, 0xc, apArg3->m14);
}
}   // namespace f4m_141a0c220

// @f4 0x141a0c230
// hkbInternal::hks::StructProto::enableBacking   hksstruct.cpp:182
namespace f4m_141a0c240 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


void hks_StructProto_enableBacking(Object* apArg1)
{
    apArg1->mc = 1;
}
}   // namespace f4m_141a0c240

// @f4 0x141a0def0
// hkbInternal::hks::StructUtil::findProto   hksstruct.cpp:1064
namespace f4m_141a0df00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class StructProto;

struct ProtoTable {
    uint8_t unknown000[0x1d8];
    StructProto const** prototypes;
};

}

struct lua_State {
    uint8_t unknown000[0x10];
    hks::ProtoTable* unknown010;
};

namespace hks {

StructProto const* hks_StructUtil_findProto_2(lua_State* state, unsigned int index)
{
    return state->unknown010->prototypes[index - 1];
}

}
}
}   // namespace f4m_141a0df00

// @f4 0x141a0df10
// hkbInternal::hks::StructUtil::findProtoSafe   hksstruct.cpp:1074
namespace f4m_141a0df20 {
struct EntryArray_141a0df20
{
    char pad00[0x1d8];
    void** entries;      
    uint16_t count;      
};

struct Owner_141a0df20
{
    char pad00[0x10];
    EntryArray_141a0df20* array;  
};

void* hks_StructUtil_findProtoSafe(Owner_141a0df20* owner, uint32_t index)
{
    if (index != 0)
    {
        EntryArray_141a0df20* array = owner->array;
        if (index <= array->count)
            return array->entries[index - 1];
    }
    return 0;
}
}   // namespace f4m_141a0df20

// @f4 0x141a0e140
// hkbInternal::hks::StructUtil::canAddAnotherProto   hksstruct.cpp:1083
namespace f4m_141a0e150 {
// src: PC_PDB_2019 0x141a0e150

namespace hkbInternal
{
namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header[2];
};

struct HksGlobal
{
    // The script-global layout is engine-internal and not part of the shared include set; only
    // the prototype counter that StructUtil bounds-checks is modelled.
    unsigned __int64 m_internals[0x3c];
    unsigned short m_numProtos;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
namespace StructUtil
{
int canAddAnotherProto(lua_State* s)
{
    unsigned short numProtos = s->m_global->m_numProtos;
    ++numProtos;
    return numProtos < 0x400;
}
}
}
}
}   // namespace f4m_141a0e150

// @f4 0x141a0e410
// hkbInternal::luaopen_base   lib-base.cpp:748
namespace f4m_141a0e420 {
// src: PC_PDB_2019 0x141a0e420

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;
struct HksGlobal;
struct UpValue;

namespace hks {

struct ApiStack {
    HksObject* m_top;     // +0x00
    HksObject* m_base;    // +0x08
    HksObject* m_end;     // +0x10
    HksObject* m_bottom;  // +0x18
    void push(const HksObject& o) { HksObject* t = m_top; *t = o; m_top = t + 1; }
};

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    void*             m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48 (32 bytes) -> +0x68
    UpValue*           pending;      // +0x68
    HksObject          globals;      // +0x70
};

struct luaL_Reg {
    const char* m_name;
    int (*m_func)(lua_State*);
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int n);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, uint32_t hash);
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value);

int vm_intern_next(lua_State* s);
int vm_intern_inext(lua_State* s);

int luaopen_base(lua_State* s);

} // namespace hkbInternal

extern const hkbInternal::luaL_Reg base_functions[];
extern const char DAT_142dfb444[];
extern int hkbInternal_hks_base_pairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_ipairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_hpairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_next_placeholder(hkbInternal::lua_State* s);
extern int hkbInternal_hks_registerGlobalFunctionWithClosure(hkbInternal::lua_State* s, int (*cfunc)(hkbInternal::lua_State*),
                          const char* name, int (*intern)(hkbInternal::lua_State*), const char* helper);
extern int hkbInternal_luaopen_coroutine(hkbInternal::lua_State* s);

int hkbInternal::luaopen_base(hkbInternal::lua_State* s)
{
    s->m_apistack.push(s->globals);
    hkbInternal::hksL_register(s, 0, base_functions, 1);

    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_pairs, "pairs", &hkbInternal::vm_intern_next, "pairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_ipairs, "ipairs", &hkbInternal::vm_intern_inext, "ipairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_hpairs, "hpairs", hkbInternal_hks_next_placeholder, "next helper");

    hkbInternal::HksObject gkey = hkbInternal::hks_obj_newlstringhashed(s, DAT_142dfb444, 2, 0x29090168u);
    s->m_apistack.push(gkey);
    s->m_apistack.push(s->globals);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal::HksObject vkey = hkbInternal::hks_obj_newlstringhashed(s, "_VERSION", 8, 0x6a79c2f4u);
    s->m_apistack.push(vkey);
    hkbInternal::HksObject vval = hkbInternal::hks_obj_newlstringhashed(s, "$release r$build", 16, 0xc0fdaf83u);
    s->m_apistack.push(vval);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal_luaopen_coroutine(s);
    return 2;
}
}   // namespace f4m_141a0e420

// @f4 0x141a0e5f0
// hkbInternal::luaopen_coroutine   lib-coroutine.cpp:218
namespace f4m_141a0e600 {
extern unsigned char coroutine_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_coroutine(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "coroutine", coroutine_functions, 1);
    return 1;
}
}   // namespace f4m_141a0e600

// @f4 0x141a0e620
// hkbInternal::luaopen_table   lib-table.cpp:358
namespace f4m_141a0e630 {
extern unsigned char table_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_table(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "table", table_functions, 1);
    return 1;
}
}   // namespace f4m_141a0e630

// @f4 0x141a0e650
// hkbInternal::luaopen_struct   lib-struct.cpp:155
namespace f4m_141a0e660 {
extern unsigned char struct_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_struct(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "struct", struct_functions, 1);
    return 1;
}
}   // namespace f4m_141a0e660

// @f4 0x141a0e680
// hkbInternal::luaopen_io   lib-io.cpp:698
namespace f4m_141a0e690 {
namespace hkbInternal
{
struct lua_State;
struct HksFile;
struct _iobuf;
struct luaL_Reg;
struct HashTable;

namespace hks
{
// src: reasoned names for the garbage collector's chunk links and flags
class ChunkHeader
{
public:
    ChunkHeader* next;
    unsigned int flags;
};

struct HksGlobal;
struct UpValue;
}

// src: reasoned names for a closure and its environment table
struct HksClosure : hks::ChunkHeader
{
    void* function;
    HashTable* environment;
};

// src: reasoned names for the tagged values on the Lua stack
enum HksType
{
    HKS_TTABLE = 5
};

struct HksObject
{
    HksType type;
    union
    {
        HashTable* table;
        HksClosure* closure;
    } value;
};

namespace hks
{
// src: reasoned names for the call records and stack boundaries
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        HksObject* top;
        const void* returnAddress;
    };

    ActivationRecord* base;
    ActivationRecord* limit;
    ActivationRecord* current;
    HksObject* stack;
    HksObject* stackLimit;
    HksObject* stackTop;

    // src: PC_PDB_2019 0x141a4f920
    int getLevel() const
    {
        return static_cast<int>(current - base);
    }
};

// src: reasoned names for the API stack pointers
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};
}

// src: PC_PDB_2019 0x141a0e690
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

int luaL_newmetatable(lua_State* s, const char* name);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, size_t length, unsigned int hash);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);
void hksL_register(lua_State* s, const char* name, const luaL_Reg* functions, int upvalues);
HksFile* hksf_wrapFileHandle(_iobuf* stream, lua_Alloc allocator, void* allocatorUD);
void hks_obj_rawseti(lua_State* s, const HksObject* table, int index, const HksObject* value);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* value);
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);
int hksi_lua_error(lua_State* s);
void hks_obj_gc_write_barrier(lua_State* s, hks::ChunkHeader* object, const HksObject* value);
void hksi_lua_setfield(lua_State* s, int tableIndex, const char* key);

namespace hks
{
void createFileHandle(lua_State* s, void* file, int handleType);
}

int luaopen_io(lua_State* s);
}

extern void hkbInternal_lua_createtable(hkbInternal::lua_State* s, int arrayCapacity, int hashCapacity);
extern hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** allocatorUD);
extern const hkbInternal::luaL_Reg helpers_f[];
extern const hkbInternal::luaL_Reg io_functions[];
extern const char DAT_142df60f8[];

// src: PC_PDB_2019 0x141a0e690
int hkbInternal::luaopen_io(lua_State* s)
{
    luaL_newmetatable(s, "FILE*");

    HksObject indexName = hks_obj_newlstringhashed(s, "__index", 7, 0xf6fa1f49);
    HksObject* indexSlot = s->m_apistack.top;
    *indexSlot = indexName;
    s->m_apistack.top = indexSlot + 1;

    HksObject* top = s->m_apistack.top;
    *top = top[-2];
    s->m_apistack.top = ++top;
    hks_obj_settable(s, top - 3, top - 2, top - 1);
    s->m_apistack.top -= 2;
    hksL_register(s, NULL, helpers_f, 1);
    --s->m_apistack.top;

    hkbInternal_lua_createtable(s, 3, 0);
    void* allocatorUD;
    lua_Alloc allocator = hkbInternal_lua_getallocf(s, &allocatorUD);

    FILE* output = stdout;
    void* allocatorContext = allocatorUD;
    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(output), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 2, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stdin), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 1, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stderr), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 3, top - 1);
    --s->m_apistack.top;

    if (s->m_callStack.getLevel() < 0)
    {
        hksi_lua_pushlstring(s, "no calling environment", sizeof("no calling environment") - 1);
        hksi_lua_error(s);
    }

    HksObject* base = s->m_apistack.base;
    top = s->m_apistack.top;
    HksObject* environment = &s->m_cEnv;
    HksClosure* caller = base[-1].value.closure;
    HksObject* newEnvironment = top - 1;
    HashTable* callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    *environment = *newEnvironment;
    HksClosure* closure = s->m_apistack.base[-1].value.closure;
    closure->environment = newEnvironment->value.table;
    hks_obj_gc_write_barrier(s, closure, newEnvironment);
    s->m_apistack.top = newEnvironment;

    hksL_register(s, DAT_142df60f8, io_functions, 1);

    caller = s->m_apistack.base[-1].value.closure;
    top = s->m_apistack.top;
    callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 2, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdout");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.value.table = callerEnvironment;
    s->m_cEnv.type = HKS_TTABLE;
    hks_obj_rawgeti(s, environment, 1, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdin");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 3, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stderr");

    return 1;
}
}   // namespace f4m_141a0e690

// @f4 0x141a0e9d0
// hkbInternal::luaopen_os   lib-os.cpp:482
namespace f4m_141a0e9e0 {
extern unsigned char os_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_os(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "os", os_functions, 1);
    return 1;
}
}   // namespace f4m_141a0e9e0

// @f4 0x141a0eb50
// hkbInternal::luaopen_math   lib-math.cpp:336
namespace f4m_141a0eb60 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    union {
        float number;
        double real;
        void* pointer;
    } value;
};

struct luaL_Reg {
    const char* name;
    void* func;
};

namespace hks {
struct ChunkHeader { char data[16]; };
struct ApiStack { HksObject* top; };
}

struct lua_State {
    hks::ChunkHeader header;
    void* m_global;
    char m_callStack[48];
    hks::ApiStack m_apistack;
    char rest[128];
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int nup);
void hksi_lua_setfield(lua_State* s, int idx, const char* name);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

}

extern const hkbInternal::luaL_Reg math_functions[];
extern const char DAT_142df5778[];
extern const char DAT_142df5710[];
extern const char DAT_142dfb99c[];
extern const char DAT_142dfb9a0[];
extern const char DAT_142dfb9a8[];
extern double* imp_HUGE;

// src: PC_PDB_2019 0x141a0eb60
namespace hkbInternal {
int luaopen_math(lua_State* s)
{
    hksL_register(s, DAT_142df5778, math_functions, 1);

    HksObject* t = s->m_apistack.top;
    t->value.number = 3.14159265358979323846f;
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, DAT_142dfb99c);

    t = s->m_apistack.top;
    t->value.number = static_cast<float>(*imp_HUGE);
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, DAT_142dfb9a0);

    HksObject table = s->m_apistack.top[-1];
    hksi_lua_pushlstring(s, DAT_142df5710, 4);
    HksObject key = s->m_apistack.top[-1];
    HksObject fmod = hks_obj_getfield(s, table, key);
    HksObject* t2 = s->m_apistack.top;
    t2[-1] = fmod;
    s->m_apistack.top = t2;
    hksi_lua_setfield(s, -2, DAT_142dfb9a8);
    return 1;
}
}
}   // namespace f4m_141a0eb60

// @f4 0x141a0ec70
// hkbInternal::luaopen_debug   lib-debug.cpp:973
namespace f4m_141a0ec80 {
extern unsigned char debug_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_debug(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "debug", debug_functions, 1);
    return 1;
}
}   // namespace f4m_141a0ec80

// @f4 0x141a0eca0
// hkbInternal::luaopen_profile   lib-profile.cpp:273
namespace f4m_141a0ecb0 {
extern unsigned char profile_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_profile(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "profile", profile_functions, 1);
    return 1;
}
}   // namespace f4m_141a0ecb0

// @f4 0x141a0efc0
// hkbInternal::luaopen_hks   lib-havokscript.cpp:137
namespace f4m_141a0efd0 {
extern unsigned char hks_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_hks(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "havokscript", hks_functions, 1);
    return 1;
}
}   // namespace f4m_141a0efd0

// @f4 0x141a0eff0
// hkbInternal::luaopen_serialize   lib-serialize.cpp:167
namespace f4m_141a0f000 {
extern unsigned char serialize_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_serialize(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "serialize", serialize_functions, 1);
    return 1;
}
}   // namespace f4m_141a0f000

// @f4 0x141a0f150
// hkbInternal::luaL_addchar   vm-aux.cpp:96
namespace f4m_141a0f160 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addchar(luaL_Buffer* buffer, char c);

    // src: PC_PDB_2019 0x141a0f160
    void luaL_addchar(luaL_Buffer* buffer, char c)
    {
        hksi_luaL_addchar(buffer, c);
    }
}
}   // namespace f4m_141a0f160

// @f4 0x141a0f1b0
// hkbInternal::luaL_addlstring   vm-aux.cpp:132
namespace f4m_141a0f1c0 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);

    // src: PC_PDB_2019 0x141a0f1c0
    void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len)
    {
        hksi_luaL_addlstring(buffer, s, len);
    }
}
}   // namespace f4m_141a0f1c0

// @f4 0x141a0f250
// hkbInternal::luaL_addsize   vm-aux.cpp:140
namespace f4m_141a0f260 {
// src: PC_PDB_2019 0x141a0f260  void hkbInternal::luaL_addsize(hkbInternal::luaL_Buffer* buffer, unsigned __int64 n)
struct hkbInternal_luaL_addsize
{
    uint64_t value;           // 0x00
    void add(uint64_t v);
};

void hkbInternal_luaL_addsize::add(uint64_t v)
{
    value += v;
}
}   // namespace f4m_141a0f260

// @f4 0x141a0f260
// hkbInternal::luaL_addstring   vm-aux.cpp:153
namespace f4m_141a0f270 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addstring(luaL_Buffer* b, const char* s);

    // src: PC_PDB_2019 0x141a0f270
    void luaL_addstring(luaL_Buffer* b, const char* s)
    {
        hksi_luaL_addstring(b, s);
    }
}
}   // namespace f4m_141a0f270

// @f4 0x141a0f290
// hkbInternal::luaL_addvalue   vm-aux.cpp:201
namespace f4m_141a0f2a0 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addvalue(luaL_Buffer* buffer);

    // src: PC_PDB_2019 0x141a0f2a0
    void luaL_addvalue(luaL_Buffer* buffer)
    {
        hksi_luaL_addvalue(buffer);
    }
}
}   // namespace f4m_141a0f2a0

// @f4 0x141a0f430
// hkbInternal::luaL_argcheck   vm-aux.cpp:209
namespace f4m_141a0f440 {
void hkbInternal_luaL_argerror(void* self, uint32_t index, void* value);

void hkbInternal_luaL_argcheck(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index == 0)
        hkbInternal_luaL_argerror(self, count, value);
}
}   // namespace f4m_141a0f440

// @f4 0x141a0f450
// hkbInternal::luaL_argerror   vm-aux.cpp:243
namespace f4m_141a0f460 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg);

    // src: PC_PDB_2019 0x141a0f460
    int luaL_argerror(lua_State* s, int narg, const char* extramsg)
    {
        return hksi_luaL_argerror(s, narg, extramsg);
    }
}
}   // namespace f4m_141a0f460

// @f4 0x141a0f530
// hkbInternal::luaL_buffinit   vm-aux.cpp:260
namespace f4m_141a0f540 {
namespace hkbInternal
{
    struct lua_State;
    struct luaL_Buffer;
    void hksi_luaL_buffinit(lua_State* s, luaL_Buffer* b);

    // src: PC_PDB_2019 0x141a0f540
    void luaL_buffinit(lua_State* s, luaL_Buffer* b)
    {
        hksi_luaL_buffinit(s, b);
    }
}
}   // namespace f4m_141a0f540

// @f4 0x141a0f540
// hkbInternal::hksi_luaL_buffinit   vm-aux.cpp:251
namespace f4m_141a0f550 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};


void* hkbInternal_hksi_luaL_buffinit(void* apArg1, Object* apArg2)
{
    apArg2->m10 = apArg1;
    apArg2->m8 = 0;
    apArg2->m0 = &apArg2->m18;
    return &apArg2->m18;
}
}   // namespace f4m_141a0f550

// @f4 0x141a0f5d0
// hkbInternal::luaL_checkany   vm-aux.cpp:300
namespace f4m_141a0f5e0 {
void hkbInternal_luaL_argerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_luaL_checkany(void* apArg1, int apArg2)
{
    if (hkbInternal_hksi_lua_type(apArg1, apArg2) == -1)
    {
        hkbInternal_luaL_argerror(apArg1, apArg2, "value expected");
    }
}
}   // namespace f4m_141a0f5e0

// @f4 0x141a0f670
// hkbInternal::luaL_checklstring   vm-aux.cpp:334
namespace f4m_141a0f680 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_checklstring(lua_State* s, int narg, size_t* len);

    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(lua_State* s, int narg, size_t* len)
    {
        return hksi_luaL_checklstring(s, narg, len);
    }
}
}   // namespace f4m_141a0f680

// @f4 0x141a0f820
// hkbInternal::luaL_checkstack   vm-aux.cpp:397
namespace f4m_141a0f830 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checkstack(lua_State* s, int sz, const char* msg);

    // src: PC_PDB_2019 0x141a0f830
    void luaL_checkstack(lua_State* s, int sz, const char* msg)
    {
        hksi_luaL_checkstack(s, sz, msg);
    }
}
}   // namespace f4m_141a0f830

// @f4 0x141a0f830
// hkbInternal::hksi_luaL_checkstack   vm-aux.cpp:387
namespace f4m_141a0f840 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    char m_data[16];
};

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00 of ApiStack (lua_State +0x48)
    void*      m_pad;    // +0x08
    HksObject* m_last;   // +0x10 of ApiStack (lua_State +0x58)
};

struct CallStack {
    char m_data[48];     // lua_State +0x18 .. +0x48
    void growApiStack(lua_State* s, int n);
};

} // namespace hks

struct lua_State {
    char                 m_chunk[0x18];   // +0x00 ChunkHeader and m_global
    hks::CallStack       m_callStack;      // +0x18
    hks::ApiStack        m_apistack;       // +0x48
    char                 m_rest[232 - 0x68];
};

void hksi_luaL_checkstack(lua_State* s, int sz, char const* msg);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a0f840
void hkbInternal::hksi_luaL_checkstack(hkbInternal::lua_State* s, int sz, char const* msg)
{
    if (sz > 0 && s->m_apistack.m_top + sz > s->m_apistack.m_last)
        s->m_callStack.growApiStack(s, sz);
}
}   // namespace f4m_141a0f840

// @f4 0x141a0f860
// hkbInternal::luaL_checktype   vm-aux.cpp:414
namespace f4m_141a0f870 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checktype(lua_State* s, int narg, int t);

    // src: PC_PDB_2019 0x141a0f870
    void luaL_checktype(lua_State* s, int narg, int t)
    {
        hksi_luaL_checktype(s, narg, t);
    }
}
}   // namespace f4m_141a0f870

// @f4 0x141a0f870
// hkbInternal::hksi_luaL_checktype   vm-aux.cpp:404
namespace f4m_141a0f880 {
uint32_t hkbInternal_hksi_lua_type(void* self);
void* hkbInternal_hksi_lua_typename(void* self, uint32_t index);
void hkbInternal_hksi_luaL_typerror(void* self, uint32_t index, void* value);

void hkbInternal_hksi_luaL_checktype(void* self, uint32_t arg2, uint32_t arg3)
{
    if (hkbInternal_hksi_lua_type(self) != arg3)
    {
        void* value = hkbInternal_hksi_lua_typename(self, arg3);
        hkbInternal_hksi_luaL_typerror(self, arg2, value);
    }
}
}   // namespace f4m_141a0f880

// @f4 0x141a0fa20
// hkbInternal::luaL_getmetafield   vm-aux.cpp:552
namespace f4m_141a0fa30 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e);

    // src: PC_PDB_2019 0x141a0fa30
    int luaL_getmetafield(lua_State* s, int obj, const char* e)
    {
        return hksi_luaL_getmetafield(s, obj, e);
    }
}
}   // namespace f4m_141a0fa30

// @f4 0x141a0fe20
// hkbInternal::luaL_loadbuffer   vm-aux.cpp:856
namespace f4m_141a0fe30 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name);

    // src: PC_PDB_2019 0x141a0fe30
    int luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name)
    {
        return hksi_luaL_loadbuffer(s, buff, sz, name);
    }
}
}   // namespace f4m_141a0fe30

// @f4 0x141a0fe30
// hkbInternal::hksi_luaL_loadbuffer   vm-aux.cpp:850
namespace f4m_141a0fe40 {
extern void hkbInternal_hksi_hksL_loadbuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_luaL_loadbuffer(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkbInternal_hksi_hksL_loadbuffer((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141a0fe40

// @f4 0x141a0fe60
// hkbInternal::luaL_loadfile   vm-aux.cpp:755
namespace f4m_141a0fe70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksL_loadfile(Object*, void*, void*);

void hkbInternal_luaL_loadfile(Object* apArg1, void* apArg2)
{
    hkbInternal_hksL_loadfile(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace f4m_141a0fe70

// @f4 0x141a0fe80
// hkbInternal::luaL_loadstring   vm-aux.cpp:1401
namespace f4m_141a0fe90 {
void hkbInternal_hksi_luaL_loadstring();

void hkbInternal_luaL_loadstring(void)
{
    hkbInternal_hksi_luaL_loadstring();
    return;
}
}   // namespace f4m_141a0fe90

// @f4 0x141a0fe90
// hkbInternal::hksi_luaL_loadstring   vm-aux.cpp:1395
namespace f4m_141a0fea0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksi_hksL_loadstring(Object*, void*, void*);

void hkbInternal_hksi_luaL_loadstring(Object* apArg1, void* apArg2)
{
    hkbInternal_hksi_hksL_loadstring(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace f4m_141a0fea0

// @f4 0x141a0ffc0
// hkbInternal::luaL_newstate   vm-aux.cpp:886
namespace f4m_141a0ffd0 {
// src: PC_PDB_2019 0x141a0ffd0
// hkbInternal::luaL_newstate

namespace hkbInternal {

class lua_State;

class HksStateSettings
{
public:
    unsigned char m_state[0x88];
};

extern "C" void hkbInternal_HksStateSettings_ctor(HksStateSettings* self);
extern "C" lua_State* hkbInternal_hks_newstate(const HksStateSettings& settings);

lua_State* luaL_newstate();

lua_State* luaL_newstate()
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    return hkbInternal_hks_newstate(settings);
}

} // namespace hkbInternal
}   // namespace f4m_141a0ffd0

// @f4 0x141a0fff0
// hkbInternal::luaL_optinteger   vm-aux.cpp:927
namespace f4m_141a10000 {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    int luaL_optinteger(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f620
    int luaL_checkinteger(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a10000 (function name)
// src: PDB 1.10.155 (parameter names)
int hkbInternal::luaL_optinteger(hkbInternal::lua_State* s, int narg, int d)
{
    int value;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            value = hkbInternal::luaL_checkinteger(s, narg);
            return value;
        }
    }
    return d;
}
}   // namespace f4m_141a10000

// @f4 0x141a10050
// hkbInternal::luaL_optlstring   vm-aux.cpp:955
namespace f4m_141a10060 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len);

    // src: PC_PDB_2019 0x141a10060
    const char* luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len)
    {
        return hksi_luaL_optlstring(s, narg, d, len);
    }
}
}   // namespace f4m_141a10060

// @f4 0x141a100e0
// hkbInternal::luaL_optnumber   vm-aux.cpp:963
namespace f4m_141a100f0 {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    float luaL_optnumber(hkbInternal::lua_State*, int, float);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f6e0
    float luaL_checknumber(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a100f0 (function name)
// src: PDB 1.10.155 (parameter names)
float hkbInternal::luaL_optnumber(hkbInternal::lua_State* s, int narg, float d)
{
    int value;
    float amount;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            amount = hkbInternal::luaL_checknumber(s, narg);
            return amount;
        }
    }
    return d;
}
}   // namespace f4m_141a100f0

// @f4 0x141a10140
// hkbInternal::luaL_prepbuffer   vm-aux.cpp:989
namespace f4m_141a10150 {
void hkbInternal_hksi_luaL_prepbuffer();

void hkbInternal_luaL_prepbuffer(void)
{
    hkbInternal_hksi_luaL_prepbuffer();
    return;
}
}   // namespace f4m_141a10150

// @f4 0x141a10180
// hkbInternal::luaL_pushresult   vm-aux.cpp:276
namespace f4m_141a10190 {
void hkbInternal_hksi_luaL_pushresult();

void hkbInternal_luaL_pushresult(void)
{
    hkbInternal_hksi_luaL_pushresult();
    return;
}
}   // namespace f4m_141a10190

// @f4 0x141a101c0
// hkbInternal::luaL_ref   vm-aux.cpp:1094
namespace f4m_141a101d0 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_ref(lua_State* s, int t);

    // src: PC_PDB_2019 0x141a101d0
    int luaL_ref(lua_State* s, int t)
    {
        return hksi_luaL_ref(s, t);
    }
}
}   // namespace f4m_141a101d0

// @f4 0x141a103a0
// hkbInternal::hksi_luaL_typename   vm-aux.cpp:1208
namespace f4m_141a103b0 {
extern void hkbInternal_hksi_lua_typename(uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_lua_type(void);

void hkbInternal_hksi_luaL_typename(uint64_t argument1)
{
  uint32_t value1;

  value1 = (uint32_t)hkbInternal_hksi_lua_type();
  hkbInternal_hksi_lua_typename((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a103b0

// @f4 0x141a103d0
// hkbInternal::luaL_typerror   vm-aux.cpp:1233
namespace f4m_141a103e0 {
void hkbInternal_hksi_luaL_typerror();

void hkbInternal_luaL_typerror(void)
{
    hkbInternal_hksi_luaL_typerror();
    return;
}
}   // namespace f4m_141a103e0

// @f4 0x141a103e0
// hkbInternal::hksi_luaL_typerror   vm-aux.cpp:1223
namespace f4m_141a103f0 {
extern uint64_t hkbInternal_hksi_lua_pushfstring(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_argerror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_luaL_typename(void);

void hkbInternal_hksi_luaL_typerror(uint64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkbInternal_hksi_luaL_typename();
  value1 = hkbInternal_hksi_lua_pushfstring((uint64_t)(argument1), (uint64_t)("%s expected, got %s"), (uint64_t)(argument3), (uint64_t)(value1));
  hkbInternal_hksi_luaL_argerror((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a103f0

// @f4 0x141a10440
// hkbInternal::luaL_unref   vm-aux.cpp:1126
namespace f4m_141a10450 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_unref(lua_State* s, int t, int ref);

    // src: PC_PDB_2019 0x141a10450
    void luaL_unref(lua_State* s, int t, int ref)
    {
        hksi_luaL_unref(s, t, ref);
    }
}
}   // namespace f4m_141a10450

// @f4 0x141a104e0
// hkbInternal::luaL_where   vm-aux.cpp:1260
namespace f4m_141a104f0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_where(lua_State* s, int lvl);

    // src: PC_PDB_2019 0x141a104f0
    void luaL_where(lua_State* s, int lvl)
    {
        hksi_luaL_where(s, lvl);
    }
}
}   // namespace f4m_141a104f0

// @f4 0x141a10570
// hkbInternal::hks_traceback   vm-aux.cpp:1330
namespace f4m_141a10580 {
void hkbInternal_hksi_hks_traceback();

void hkbInternal_hks_traceback(void)
{
    hkbInternal_hksi_hks_traceback();
    return;
}
}   // namespace f4m_141a10580

// @f4 0x141a10780
// hkbInternal::hksL_loadbuffer   vm-aux.cpp:842
namespace f4m_141a10790 {
void hkbInternal_hksi_hksL_loadbuffer();

void hkbInternal_hksL_loadbuffer(void)
{
    hkbInternal_hksi_hksL_loadbuffer();
    return;
}
}   // namespace f4m_141a10790

// @f4 0x141a109e0
// hkbInternal::hksL_checktable   vm-aux.cpp:438
namespace f4m_141a109f0 {
void hkbInternal_hksi_hksL_checktable();

void hkbInternal_hksL_checktable(void)
{
    hkbInternal_hksi_hksL_checktable();
    return;
}
}   // namespace f4m_141a109f0

// @f4 0x141a109f0
// hkbInternal::hksi_hksL_checktable   vm-aux.cpp:421
namespace f4m_141a10a00 {
void hkbInternal_hksi_luaL_typerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_hksi_hksL_checktable(void* apArg1, int apArg2)
{
    if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 5)
    {
        if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 0xc)
        {
            hkbInternal_hksi_luaL_typerror(apArg1, apArg2, "table/struct");
        }
    }
}
}   // namespace f4m_141a10a00

// @f4 0x141a10ee0
// hkbInternal::hks::Breakpoint::Destroy   breakpoint.cpp:234
namespace f4m_141a10ef0 {
void hks_Debugger_Allocate(void*, void*, int, int);

void hks_Breakpoint_Destroy(void* apArg1, void* apArg2)
{
    hks_Debugger_Allocate(apArg2, apArg1, 0x430, 0);
}
}   // namespace f4m_141a10ef0

// @f4 0x141a12250
// hkbInternal::hks::DebugInstance::DebugInstance   debuginstance.cpp:38
namespace f4m_141a12260 {
namespace hkbInternal {
struct lua_State;
void hksi_lua_createtable(lua_State* L, int narr, int nrec);
int hksi_luaL_ref(lua_State* L, int t);
namespace hks {
class Debugger;
class DebugInstance {
    DebugInstance(Debugger* parent, lua_State* state);
public:
    int m_breakpointsRef;    // 00
    int m_tableRef;          // 04
    void* m_currentFrame;    // 08
    lua_State* m_state;      // 10
    Debugger* m_parent;      // 18
    int m_stepDepth;         // 20
    int m_callbackRef;       // 24
    bool m_paused;           // 28
    void* m_hook;            // 30
    int m_lastLine;          // 38
    int m_lastLinePad;       // 3c
    uint64_t m_unk40, m_unk48;
    int m_unk50;             // 50
};
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a12260
hks::DebugInstance::DebugInstance(Debugger* parent, lua_State* state)
    : m_breakpointsRef(-2), m_currentFrame(0), m_state(state), m_parent(parent), m_stepDepth(0), m_callbackRef(-2), m_paused(false), m_hook(0), m_lastLine(-1), m_unk50(0) {
    hksi_lua_createtable(state, 0, 1);
    m_tableRef = hksi_luaL_ref(state, -10000);
}
}   // namespace f4m_141a12260

// @f4 0x141a122d0
// hkbInternal::hks::DebugInstance::~DebugInstance   debuginstance.cpp:47
namespace f4m_141a122e0 {
extern void hkbInternal_hksi_luaL_unref(uint64_t, uint64_t, uint64_t);

void hks_DebugInstance_dtor(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x10) == 0) {
    return;
  }
  hkbInternal_hksi_luaL_unref((uint64_t)(*(int64_t *)(argument1 + 0x10)), (uint64_t)(0xffffd8f0), (uint64_t)(*(uint32_t *)(argument1 + 4)));
  return;
}
}   // namespace f4m_141a122e0

// @f4 0x141a12300
// hkbInternal::hks::Debugger::Init   debugger.cpp:60
namespace f4m_141a12310 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xff];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    unsigned char m138; // +0x138
    uint8_t pad139[0x40f];
    void* m548; // +0x548
    void* m550; // +0x550
    void* m558; // +0x558
    int m560; // +0x560
};

void hks_BreakpointList_Init(void*, void*, void*);
void memset_f(void*, int, int);

void hks_Debugger_Init(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m120 = apArg2;
    apArg1->m128 = apArg3;
    apArg1->m14 = 0xffffffff;
    apArg1->m548 = 0;
    apArg1->m18 = 0;
    apArg1->m558 = 0;
    apArg1->m130 = 0;
    apArg1->m10 = 0;
    apArg1->m560 = 0;
    apArg1->m8 = 0;
    apArg1->m550 = 0;
    hks_BreakpointList_Init(&apArg1->m138, apArg1, apArg3);
    memset_f(&apArg1->m20, 0, 0x100);
}
}   // namespace f4m_141a12310

// @f4 0x141a12530
// hkbInternal::hks::Debugger::FindBreakpoint   debugger.cpp:389
namespace f4m_141a12540 {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void hks_BreakpointList_Find(void*);

void hks_Debugger_FindBreakpoint(Object* apArg1)
{
    hks_BreakpointList_Find(&apArg1->m138);
}
}   // namespace f4m_141a12540

// @f4 0x141a12550
// hkbInternal::hks::Debugger::RemoveAllBreakpoints   debugger.cpp:93
namespace f4m_141a12560 {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void hks_BreakpointList_DeleteAll(void*);

void hks_Debugger_RemoveAllBreakpoints(Object* apArg1)
{
    hks_BreakpointList_DeleteAll(&apArg1->m138);
}
}   // namespace f4m_141a12560

// @f4 0x141a12ab0
// hkbInternal::hks::Debugger::Allocate   debugger.cpp:77
namespace f4m_141a12ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Debugger
{
    uint8_t unknown000[0x120];
    void* (*unknown120)(void*, void*, uint64_t, uint64_t);
    void* unknown128;
    uint64_t unknown130;
};

}}

void* hks_Debugger_Allocate(hkbInternal::hks::Debugger* object, void* memory, uint64_t second, uint64_t third)
{
    object->unknown130 += third - second;
    return object->unknown120(object->unknown128, memory, second, third);
}
}   // namespace f4m_141a12ac0

// @f4 0x141a12ae0
// hkbInternal::hks::Debugger::Release   debugger.cpp:86
namespace f4m_141a12af0 {
void hks_Debugger_RemoveAllBreakpoints();

void hks_Debugger_Release(void)
{
    hks_Debugger_RemoveAllBreakpoints();
    return;
}
}   // namespace f4m_141a12af0

// @f4 0x141a12af0
// hkbInternal::hks::Debugger::OnLoadNamedString   debugger.cpp:117
namespace f4m_141a12b00 {
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void hks_Debugger_OnLoadNamedString(void* pThis, void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(a0, a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_141a12b00

// @f4 0x141a12b00
// hkbInternal::hks::Debugger::OnFileLoad   debugger.cpp:126
namespace f4m_141a12b10 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void hks_Debugger_OnFileLoad(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_141a12b10

// @f4 0x141a12b10
// hkbInternal::hks::Debugger::OnPrint   debugger.cpp:136
namespace f4m_141a12b20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
};


int hks_Debugger_OnPrint(Object* apArg1)
{
    return apArg1->vf6();
}
}   // namespace f4m_141a12b20

// @f4 0x141a12b30
// hkbInternal::hks::Debugger::OnPoll   debugger.cpp:267
namespace f4m_141a12b40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int hks_Debugger_OnPoll(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace f4m_141a12b40

// @f4 0x141a13090
// hkbInternal::hks::Debugger::OnRuntimeProfileStats   debugger.cpp:201
namespace f4m_141a130a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void hks_Debugger_OnRuntimeProfileStats(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_141a130a0

// @f4 0x141a14290
// hkbInternal::hks::netTransport::netTransport   nettransport.cpp:54
namespace f4m_141a142a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142df64d8[];

Object* hks_netTransport_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142df64d8;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141a142a0

// @f4 0x141a142c0
// hkbInternal::hks::netTransport::~netTransport   nettransport.cpp:41
namespace f4m_141a142d0 {
extern void* DAT_142df64d8;

void hks_Debugger_Allocate(void* a, void* b, void* c, int d);

struct Object_141a142d0
{
    void* vtable;        
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void hks_netTransport_dtor(Object_141a142d0* self)
{
    void* p18 = self->unk18;
    self->vtable = &DAT_142df64d8;
    if (p18 != 0)
    {
        void* p20 = self->unk20;
        void* p08 = self->unk08;
        hks_Debugger_Allocate(p08, p18, p20, 0);
    }
}
}   // namespace f4m_141a142d0

// @f4 0x141a142f0
// hkbInternal::hks::netTransport::testBufferOverFlow   nettransport.cpp:18
namespace f4m_141a14300 {
extern uint64_t hks_Debugger_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);

void hks_netTransport_testBufferOverFlow(int64_t argument1,uint64_t argument2,char argument3)
{
  uint64_t value1;

  if (*(uint64_t *)(argument1 + 0x20) < argument2) {
    value1 = hks_Debugger_Allocate((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(argument2));
    if (*(int64_t *)(argument1 + 0x18) != 0) {
      if (argument3 != '\0') {
        memcpy((void *)(value1), (const void *)(*(int64_t *)(argument1 + 0x18)), (size_t)(*(uint64_t *)(argument1 + 0x20)));
      }
      hks_Debugger_Allocate((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(0));
    }
    *(uint64_t *)(argument1 + 0x18) = value1;
    *(uint64_t *)(argument1 + 0x20) = argument2;
  }
  return;
}
}   // namespace f4m_141a14300

// @f4 0x141a14830
// hkbInternal::hks::netTransportTCPIP::Disconnect   nettransporttcpip.cpp:218
namespace f4m_141a14840 {
// src: PC_PDB_2019 0x141a14840
// hkbInternal::hks::netTransportTCPIP::Disconnect

namespace hkbInternal { namespace hks {

class netTransportTCPIP
{
public:
    virtual void reservedSlot();
    virtual int Disconnect();

private:
    unsigned char m_state[0x08];    // 0x08
    int m_stateCode;                // 0x10
};

extern "C" void hks_netTransportTCPIP_resetSocket(netTransportTCPIP* self);
extern "C" void hks_netTransportTCPIP_SetupListeningSocket(netTransportTCPIP* self);

int netTransportTCPIP::Disconnect()
{
    hks_netTransportTCPIP_resetSocket(this);
    hks_netTransportTCPIP_SetupListeningSocket(this);
    m_stateCode = 2;
    return -1;
}

} } // namespace hkbInternal::hks
}   // namespace f4m_141a14840

// @f4 0x141a14860
// hkbInternal::hks::netTransportTCPIP::StartNetworking   nettransporttcpip.cpp:258
namespace f4m_141a14870 {
namespace hkbInternal { namespace hks {

class netTransport
{
public:
    virtual void vfn00();
    uint64_t unk08;
    int m_state;
    int unk14;
    uint64_t unk18[3];
};

class netTransportTCPIP : public netTransport
{
public:
    int hks_netTransportTCPIP_StartNetworking();
private:
    int isNetworkingConfigured();
    int initializeNetworking();
    void SetupListeningSocket();
    uint64_t m_sock;
    int m_port;
    int m_errorCode;
};

// src: PC_PDB_2019 0x141a14870
int netTransportTCPIP::hks_netTransportTCPIP_StartNetworking()
{
    if (!isNetworkingConfigured())
        initializeNetworking();
    if (m_state == 0)
    {
        SetupListeningSocket();
        if (m_errorCode == 0)
            m_state = 2;
    }
    return 0;
}

}}
}   // namespace f4m_141a14870

// @f4 0x141a14a10
// hkbInternal::hks::netTransportTCPIP::isInvalidSocket   nettransportmscommon.cpp:25
namespace f4m_141a14a20 {
// src: PC_PDB_2019 0x141a14a20
// hkbInternal::hks::netTransportTCPIP::isInvalidSocket
// The invalid socket value is the all-ones socket handle.

namespace hkbInternal
{
namespace hks
{
    class netTransportTCPIP
    {
    private:
        static int isInvalidSocket(unsigned __int64 sock);
    };
}
}

int hkbInternal::hks::netTransportTCPIP::isInvalidSocket(unsigned __int64 sock)
{
    return sock == (unsigned __int64)-1;
}
}   // namespace f4m_141a14a20

// @f4 0x141a14a20
// hkbInternal::hks::netTransportTCPIP::isNetworkingConfigured   nettransporttcpipwin.cpp:24
namespace f4m_141a14a30 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::netTransportTCPIP), 64 bytes
class netTransportTCPIP {
private:
    int isNetworkingConfigured();
};

}
}

// No network transport is configured.
// src: PC_PDB_2019 0x141a14a30
int hkbInternal::hks::netTransportTCPIP::isNetworkingConfigured()
{
    return 0;
}
}   // namespace f4m_141a14a30

// @f4 0x141a14ba0
// hkbInternal::LuaPlus::ReportBadArgument   luaplus.cpp:43
namespace f4m_141a14bb0 {
extern void hkbInternal_lua_pushfstring(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_obj_tolstring(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_LuaPlus_ReportStackTrace(uint64_t, uint64_t);

void hkbInternal_LuaPlus_ReportBadArgument(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  hkbInternal_lua_pushfstring((uint64_t)(argument1), (uint64_t)("bad argument #%d"), (uint64_t)(argument2));
  value2 = *(int64_t *)(argument1 + 0x48) - 0x10;
  if (value2 < *(uint64_t *)(argument1 + 0x50)) {
    value1 = 0;
  }
  else {
    value1 = hkbInternal_hks_obj_tolstring((uint64_t)(argument1), (uint64_t)(value2), (uint64_t)(0));
  }
  hkbInternal_LuaPlus_ReportStackTrace((uint64_t)(argument1), (uint64_t)(value1));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  return;
}
}   // namespace f4m_141a14bb0

// @f4 0x141a14c00
// hkbInternal::LuaPlus::ReportStackTrace   luaplus.cpp:50
namespace f4m_141a14c10 {
// src: PC_PDB_2019 0x141a14c10

namespace hkbInternal {

struct lua_State;

struct HksObject
{
    int m_type;
    union
    {
        void* m_pointer;
        double m_number;
        __int64 m_integer;
    } m_value;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    void* m_unk00;
    void* m_unk08;
};

struct CallStack
{
    void growApiStack(lua_State* L, int count);

    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* end;
    HksObject* m_buffer;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hks_traceback(lua_State* L, lua_State* L2, int level, int limit);
char const* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace LuaPlus {

void ReportStackTrace(lua_State* L, char const* extramsg)
{
    if (L->m_apistack.top + 1 > L->m_apistack.end)
        L->m_callStack.growApiStack(L, 1);

    hks_traceback(L, L, 0, 10);

    HksObject* obj = L->m_apistack.top - 1;
    char const* message;
    if (obj < L->m_apistack.base)
        message = 0;
    else
        message = hks_obj_tolstring(L, obj, 0);

    printf("%s\n%s\n", extramsg, message);
    --L->m_apistack.top;
}

}

}
}   // namespace f4m_141a14c10

// @f4 0x141a14c90
// hkbInternal::LuaPlus::LuaState::Create   luastate.cpp:23
namespace f4m_141a14ca0 {
struct LocalState_141a14ca0 {
    uint8_t data[0x90];
};

void hkbInternal_HksStateSettings_ctor(LocalState_141a14ca0* state);
void LuaPlus_LuaState_Create(LocalState_141a14ca0* state, uint8_t flag);

void LuaPlus_LuaState_Create_2(uint8_t flag)
{
    LocalState_141a14ca0 state;
    hkbInternal_HksStateSettings_ctor(&state);
    LuaPlus_LuaState_Create(&state, flag);
}
}   // namespace f4m_141a14ca0

// @f4 0x141a14cd0
// hkbInternal::LuaPlus::LuaState::Create   luastate.cpp:29
namespace f4m_141a14ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned int m70; // +0x70
};

void* hkbInternal_hks_newstate(Object*, unsigned char);
void hkbInternal_luaL_openlibs(void*);

void* LuaPlus_LuaState_Create(Object* apArg1, unsigned char apArg2)
{
    apArg1->m70 = 0xffffffff;
    void* result = hkbInternal_hks_newstate(apArg1, apArg2);
    if (apArg2 != 0)
    {
        hkbInternal_luaL_openlibs(result);
    }
    return result;
}
}   // namespace f4m_141a14ce0

// @f4 0x141a14d10
// hkbInternal::LuaPlus::LuaState::CreateThread   luastate.cpp:40
namespace f4m_141a14d20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

struct lua_State
{
    uint8_t pad0[0x48];
    HksObject* top; // m_apistack.top
};

namespace LuaPlus {
class LuaState;

class LuaObject
{
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

class LuaState
{
public:
    static LuaObject CreateThread(LuaState* parentState);
};
}
}

hkbInternal::lua_State* hkbInternal_lua_newthread(hkbInternal::LuaPlus::LuaState*, hkbInternal::LuaPlus::LuaState*);
void LuaPlus_LuaObject_ctor(hkbInternal::LuaPlus::LuaObject*, hkbInternal::lua_State*, int);

namespace hkbInternal {
namespace LuaPlus {
// src: PC_PDB_2019 0x141a14d20
LuaObject LuaState::CreateThread(LuaState* parentState)
{
    lua_State* parent = reinterpret_cast<lua_State*>(parentState);
    lua_State* thread = hkbInternal_lua_newthread(parentState, parentState);
    if (parent != thread)
    {
        HksObject* from = parent->top;
        HksObject* to = thread->top;
        thread->top->t = parent->top[-1].t;
        to->v = from[-1].v;
        ++thread->top;
        --parent->top;
    }
    LuaObject obj;
    LuaPlus_LuaObject_ctor(&obj, thread, -1);
    --thread->top;
    return obj;
}
}
}
}   // namespace f4m_141a14d20

// @f4 0x141a14da0
// hkbInternal::LuaPlus::LuaState::Equal   luastate.cpp:74
namespace f4m_141a14db0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_equal; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14db0
int hkbInternal::LuaPlus::LuaState::Equal(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_equal(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace f4m_141a14db0

// @f4 0x141a14e50
// hkbInternal::LuaPlus::LuaState::LessThan   luastate.cpp:86
namespace f4m_141a14e60 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_lessthan; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14e60
int hkbInternal::LuaPlus::LuaState::LessThan(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_lessthan(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace f4m_141a14e60

// @f4 0x141a14f00
// hkbInternal::LuaPlus::LuaState::PushFString   luastate.cpp:65
namespace f4m_141a14f10 {
// src: PC_PDB_2019 0x141a14f10
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
struct LuaStackObject { lua_State* m_state; int m_stackIndex; };
void hkbInternal_lua_pushvfstring(lua_State* L, const char* fmt, va_list args);
LuaStackObject* LuaPlus_LuaState_PushFString(lua_State* L, LuaStackObject* ret, const char* fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  hkbInternal_lua_pushvfstring(L, fmt, args);
  va_end(args);
  HksObject* top = L->top;
  ret->m_state = L;
  ret->m_stackIndex = (int)(top - L->base);
  return ret;
}
}   // namespace f4m_141a14f10

// @f4 0x141a14f50
// hkbInternal::LuaPlus::LuaState::Error   luastate.cpp:98
namespace f4m_141a14f60 {
struct HksObject
{
    uint64_t type;
    uint64_t value;
};

struct LuaState;

extern const char DAT_142c55330[];

void hkbInternal_luaL_where(LuaState* state, int level);
void hkbInternal_lua_pushvfstring(LuaState* state, const char* fmt, va_list args);
HksObject hkbInternal_hks_obj_newlstringhashed(LuaState* state, const char* str, size_t len, uint32_t hash);
void hkbInternal_hks_traceback(LuaState* state, LuaState* target, int level, int maxDepth);
void hkbInternal_lua_concat(LuaState* state, int count);
int hkbInternal_lua_error(LuaState* state);

struct LuaState
{
    uint8_t pad00[0x48];
    HksObject* top;

    int LuaPlus_LuaState_Error(const char* errorString, ...);
};

int LuaState::LuaPlus_LuaState_Error(const char* errorString, ...)
{
    va_list args;
    hkbInternal_luaL_where(this, 0);
    va_start(args, errorString);
    hkbInternal_lua_pushvfstring(this, errorString, args);
    va_end(args);

    HksObject obj = hkbInternal_hks_obj_newlstringhashed(this, DAT_142c55330, 1, 0x6b36abba);
    HksObject* slot = top;
    *slot = obj;
    top = slot + 1;
    hkbInternal_hks_traceback(this, this, 0, 10);
    hkbInternal_lua_concat(this, 4);
    return hkbInternal_lua_error(this);
}
}   // namespace f4m_141a14f60

// @f4 0x141a15b10
// hkbInternal::LuaPlus::LuaObject::LuaObject   luaobject.cpp:83
namespace f4m_141a15b20 {
extern void LuaPlus_LuaObject_AddToLinkedList(void);

uint64_t * LuaPlus_LuaObject_ctor_2(uint64_t *argument1)
{
  *argument1 = 0;
  argument1[3] = 0;
  LuaPlus_LuaObject_AddToLinkedList();
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  return argument1;
}
}   // namespace f4m_141a15b20

// @f4 0x141a15b50
// hkbInternal::LuaPlus::LuaObject::LuaObject   luaobject.cpp:102
namespace f4m_141a15b60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void LuaPlus_LuaObject_AddToLinkedList(Object*, void*);
void hkbInternal_hks_obj_getstack(void*, int, void*);

void* LuaPlus_LuaObject_ctor_3(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    LuaPlus_LuaObject_AddToLinkedList(apArg1, apArg2->m0);
    hkbInternal_hks_obj_getstack(apArg2->m0, apArg2->m8, &apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a15b60

// @f4 0x141a15ba0
// hkbInternal::LuaPlus::LuaObject::LuaObject   luaobject.cpp:92
namespace f4m_141a15bb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

void LuaPlus_LuaObject_AddToLinkedList(Object*, void*, int);
void hkbInternal_hks_obj_getstack(void*, int, void*);

Object* LuaPlus_LuaObject_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    LuaPlus_LuaObject_AddToLinkedList(apArg1, apArg2, apArg3);
    hkbInternal_hks_obj_getstack(apArg2, apArg3, &apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a15bb0

// @f4 0x141a15bf0
// hkbInternal::LuaPlus::LuaObject::LuaObject   luaobject.cpp:112
namespace f4m_141a15c00 {
extern void LuaPlus_LuaObject_AddToLinkedList(uint64_t, uint64_t);

int64_t * LuaPlus_LuaObject_ctor_4(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  *argument1 = 0;
  argument1[3] = 0;
  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    LuaPlus_LuaObject_AddToLinkedList((uint64_t)(argument1), (uint64_t)(*argument2));
  }
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  return argument1;
}
}   // namespace f4m_141a15c00

// @f4 0x141a15c40
// hkbInternal::LuaPlus::LuaObject::~LuaObject   luaobject.cpp:122
namespace f4m_141a15c50 {
void LuaPlus_LuaObject_RemoveFromLinkedList();

void LuaPlus_LuaObject_dtor(void)
{
    LuaPlus_LuaObject_RemoveFromLinkedList();
    return;
}
}   // namespace f4m_141a15c50

// @f4 0x141a15c50
// hkbInternal::LuaPlus::LuaObject::operator=   luaobject.cpp:127
namespace f4m_141a15c60 {
namespace hkbInternal {
struct HksObject {
    uint64_t a;
    uint64_t b;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject& operator=(const LuaObject& src);
    void AddToLinkedList(LuaState* state);
    void RemoveFromLinkedList();

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 0x141a15c60
LuaObject& LuaObject::operator=(const LuaObject& src)
{
    RemoveFromLinkedList();
    m_state = src.m_state;
    m_object = src.m_object;
    if (m_state)
        AddToLinkedList(m_state);
    return *this;
}
}}
}   // namespace f4m_141a15c60

// @f4 0x141a15ca0
// hkbInternal::LuaPlus::LuaObject::GetByName   luaobject.cpp:275
namespace f4m_141a15cb0 {
void LuaPlus_LuaObject_GetByType(void*, void*);

void* LuaPlus_LuaObject_GetByName(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cb0

// @f4 0x141a15cc0
// hkbInternal::LuaPlus::LuaObject::GetByIndex   luaobject.cpp:279
namespace f4m_141a15cd0 {
void LuaPlus_LuaObject_GetByType_2(void*, void*);

void* LuaPlus_LuaObject_GetByIndex(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_2(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cd0

// @f4 0x141a15ce0
// hkbInternal::LuaPlus::LuaObject::GetByObject   luaobject.cpp:283
namespace f4m_141a15cf0 {
void LuaPlus_LuaObject_GetByType_3(void*, void*);

void* LuaPlus_LuaObject_GetByObject(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_3(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15cf0

// @f4 0x141a15d00
// hkbInternal::LuaPlus::LuaObject::RawGetByName   luaobject.cpp:287
namespace f4m_141a15d10 {
void LuaPlus_LuaObject_GetByType_4(void*, void*);

void* LuaPlus_LuaObject_RawGetByName(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_4(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d10

// @f4 0x141a15d20
// hkbInternal::LuaPlus::LuaObject::RawGetByIndex   luaobject.cpp:291
namespace f4m_141a15d30 {
void LuaPlus_LuaObject_GetByType_5(void*, void*);

void* LuaPlus_LuaObject_RawGetByIndex(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_5(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d30

// @f4 0x141a15d40
// hkbInternal::LuaPlus::LuaObject::RawGetByObject   luaobject.cpp:295
namespace f4m_141a15d50 {
void LuaPlus_LuaObject_GetByType_6(void*, void*);

void* LuaPlus_LuaObject_RawGetByObject(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_6(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d50

// @f4 0x141a15d80
// hkbInternal::LuaPlus::LuaObject::operator[]   luaobject.cpp:303
namespace f4m_141a15d90 {
void LuaPlus_LuaObject_GetByType_5(void*, void*);

void* LuaPlus_LuaObject_op_at(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_5(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15d90

// @f4 0x141a15da0
// hkbInternal::LuaPlus::LuaObject::operator[]   luaobject.cpp:307
namespace f4m_141a15db0 {
void LuaPlus_LuaObject_GetByType_6(void*, void*);

void* LuaPlus_LuaObject_op_at_2(void* apArg1, void* apArg2)
{
    LuaPlus_LuaObject_GetByType_6(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a15db0

// @f4 0x141a15dc0
// hkbInternal::LuaPlus::LuaObject::Lookup   luaobject.cpp:495
namespace f4m_141a15dd0 {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { void* pointer; float number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hks_obj_isnumber(lua_State*, const HksObject*);
float hks_obj_tonumber(lua_State*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);

static __forceinline bool IsTable(lua_State* state, int index) {
    HksObject* value = state->m_apistack.top + index;
    return value >= state->m_apistack.base && ((value->t & 15) == 5 || (value->t & 15) == 12);
}
static __forceinline void Remove(lua_State* state, int index) {
    HksObject* top = state->m_apistack.top;
    for (int i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->m_apistack.top = top - 1;
}

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    LuaObject Lookup(const char* path) const;
};

LuaObject LuaObject::Lookup(const char* path) const {
    lua_State* state = m_state->GetCState();
    lua_State::ApiStack& stack = state->m_apistack;
    HksObject* top = stack.top;
    *top = m_object;
    stack.top = top + 1;
    const char* end;
    do {
        end = strchr(path, '.');
        if (!end)
            end = path + strlen(path);
        hksi_lua_pushlstring(state, path, end - path);
        HksObject* key = stack.top - 1;
        if (key >= stack.base && hks_obj_isnumber(state, key)) {
            key = stack.top - 1;
            float number = key < stack.base ? 0.0f : hks_obj_tonumber(state, key);
            HksObject* slot = stack.top;
            slot->v.number = number;
            slot->t = 3;
            stack.top = slot + 1;
            HksObject* top = stack.top;
            HksObject* replacement = top - 1;
            top[-2] = *replacement;
            stack.top = replacement;
        }
        hks_obj_rawget(state, stack.top - 2, stack.top - 1, stack.top - 1);
        if (!IsTable(state, -1)) {
            Remove(state, -2);
            break;
        }
        Remove(state, -2);
        path = end + 1;
    } while (*end == '.');
    LuaObject result(m_state, -1);
    --stack.top;
    return result;
}
}
}
}   // namespace f4m_141a15dd0

// @f4 0x141a15f70
// hkbInternal::LuaPlus::LuaObject::Insert   luaobject.cpp:312
namespace f4m_141a15f80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LuaObject;

struct LuaObject
{
    void Insert(void* obj);
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void* LuaPlus_LuaObject_ctor_3(void*, void*);
void* LuaPlus_LuaObject_ctor_4(void*, void*);
void* LuaPlus_LuaObject_dtor(void*);
void* LuaPlus_LuaObject_op_at_3(void*, void*, const char*);
void* LuaPlus_LuaFunction_op_call(void*, void*, void*);

// src: PC_PDB_2019 0x141a15f80
void LuaObject::Insert(void* obj)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    unsigned char tmp6[48];
    void* value = this->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    LuaPlus_LuaObject_ctor_3(tmp2, &tmp);
    LuaPlus_LuaObject_op_at_3(tmp2, tmp3, "table");
    LuaPlus_LuaObject_dtor(tmp2);
    LuaPlus_LuaObject_op_at_3(tmp3, tmp4, "insert");
    LuaPlus_LuaObject_ctor_4(tmp5, tmp4);
    void* result6 = LuaPlus_LuaObject_ctor_4(tmp2, obj);
    void* result7 = LuaPlus_LuaObject_ctor_4(tmp6, this);
    LuaPlus_LuaFunction_op_call(tmp5, result7, result6);
    LuaPlus_LuaObject_dtor(tmp5);
    LuaPlus_LuaObject_dtor(tmp4);
    LuaPlus_LuaObject_dtor(tmp3);
}
}   // namespace f4m_141a15f80

// @f4 0x141a16060
// hkbInternal::LuaPlus::LuaObject::Insert   luaobject.cpp:321
namespace f4m_141a16070 {
extern const char DAT_142df57f4[];  // "table"
extern const char DAT_142df57fc[];  // "insert"

namespace hkbInternal {
namespace LuaPlus {

struct LuaState;

struct LuaStackObject {
    LuaState* m_state;
    int m_stackIndex;
};

struct LuaObject {
    LuaState* m_state;
    unsigned char m_object[16];
    LuaObject* m_next;
    LuaObject* m_prev;

    void Insert(int index, const LuaObject& obj);
};

struct LuaFunction {
    LuaObject m_functionObj;
};

}  // namespace LuaPlus
}  // namespace hkbInternal

void LuaPlus_LuaObject_ctor_3(void* pThis, const void* pSrc);
void LuaPlus_LuaObject_op_at_3(void* pThis, void* pResult, const char* key);
void LuaPlus_LuaObject_dtor(void* pThis);
void* LuaPlus_LuaObject_ctor_4(void* pThis, const void* pSrc);
void LuaPlus_LuaFunction_op_call_2(void* pThis, void* a1, int index, void* a2);

// src: PC_PDB_2019 0x141a16070
void hkbInternal::LuaPlus::LuaObject::Insert(int index, const LuaObject& obj)
{
    LuaStackObject src;
    LuaObject v9;
    LuaFunction table_insert_func;
    LuaObject table_table;
    LuaObject table_insert;
    LuaObject v13;

    src.m_state = m_state;
    src.m_stackIndex = -10002;
    LuaPlus_LuaObject_ctor_3(&v9, &src);
    LuaPlus_LuaObject_op_at_3(&v9, &table_table, DAT_142df57f4);
    LuaPlus_LuaObject_dtor(&v9);
    LuaPlus_LuaObject_op_at_3(&table_table, &table_insert, DAT_142df57fc);
    LuaPlus_LuaObject_ctor_4(&table_insert_func.m_functionObj, &table_insert);

    void* copiedObj = LuaPlus_LuaObject_ctor_4(&v9, &obj);
    void* copiedThis = LuaPlus_LuaObject_ctor_4(&v13, this);
    LuaPlus_LuaFunction_op_call_2(&table_insert_func, copiedThis, index, copiedObj);

    LuaPlus_LuaObject_dtor(&table_insert_func.m_functionObj);
    LuaPlus_LuaObject_dtor(&table_insert);
    LuaPlus_LuaObject_dtor(&table_table);
}
}   // namespace f4m_141a16070

// @f4 0x141a16160
// hkbInternal::LuaPlus::LuaObject::Remove   luaobject.cpp:330
namespace f4m_141a16170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void* LuaPlus_LuaObject_ctor_3(void*, void*);
void* LuaPlus_LuaObject_ctor_4(void*, void*);
void* LuaPlus_LuaObject_dtor(void*);
void* LuaPlus_LuaObject_op_at_3(void*, void*, const char*);
void* LuaPlus_LuaFunction_op_call_3(void*, void*, int);

void LuaPlus_LuaObject_Remove(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    void* value = apArg1->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    LuaPlus_LuaObject_ctor_3(tmp2, &tmp);
    LuaPlus_LuaObject_op_at_3(tmp2, tmp3, "table");
    LuaPlus_LuaObject_dtor(tmp2);
    LuaPlus_LuaObject_op_at_3(tmp3, tmp4, "remove");
    LuaPlus_LuaObject_ctor_4(tmp5, tmp4);
    void* result6 = LuaPlus_LuaObject_ctor_4(tmp2, apArg1);
    LuaPlus_LuaFunction_op_call_3(tmp5, result6, apArg2);
    LuaPlus_LuaObject_dtor(tmp5);
    LuaPlus_LuaObject_dtor(tmp4);
    LuaPlus_LuaObject_dtor(tmp3);
}
}   // namespace f4m_141a16170

// @f4 0x141a16240
// hkbInternal::LuaPlus::LuaObject::Sort   luaobject.cpp:339
namespace f4m_141a16250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void LuaPlus_LuaObject_ctor_3(void*, void*);
void* LuaPlus_LuaObject_ctor_4(void*, void*);
void LuaPlus_LuaObject_dtor(void*);
void LuaPlus_LuaObject_op_at_3(void*, void*, const char*);
void LuaPlus_LuaFunction_op_call_4(void*, void*);

void LuaPlus_LuaObject_Sort(Object* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    void* value = apArg1->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    LuaPlus_LuaObject_ctor_3(tmp2, &tmp);
    LuaPlus_LuaObject_op_at_3(tmp2, tmp3, "table");
    LuaPlus_LuaObject_dtor(tmp2);
    LuaPlus_LuaObject_op_at_3(tmp3, tmp4, "sort");
    LuaPlus_LuaObject_ctor_4(tmp5, tmp4);
    void* result6 = LuaPlus_LuaObject_ctor_4(tmp2, apArg1);
    LuaPlus_LuaFunction_op_call_4(tmp5, result6);
    LuaPlus_LuaObject_dtor(tmp5);
    LuaPlus_LuaObject_dtor(tmp4);
    LuaPlus_LuaObject_dtor(tmp3);
}
}   // namespace f4m_141a16250

// @f4 0x141a16310
// hkbInternal::LuaPlus::LuaObject::Reset   luaobject.cpp:143
namespace f4m_141a16320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

void LuaPlus_LuaObject_RemoveFromLinkedList(void*);

int LuaPlus_LuaObject_Reset(Object* apArg1)
{
    LuaPlus_LuaObject_RemoveFromLinkedList(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return 0;
}
}   // namespace f4m_141a16320

// @f4 0x141a16340
// hkbInternal::LuaPlus::LuaObject::AssignBoolean   luaobject.cpp:149
namespace f4m_141a16350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

void LuaPlus_LuaObject_ChangeState(void*, void*, unsigned char);

bool LuaPlus_LuaObject_AssignBoolean(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    LuaPlus_LuaObject_ChangeState(apArg1, apArg2, apArg3);
    apArg1->m8 = 1;
    apArg1->m10 = (apArg3 != 0);
    return (apArg3 != 0);
}
}   // namespace f4m_141a16350

// @f4 0x141a16380
// hkbInternal::LuaPlus::LuaObject::AssignInteger   luaobject.cpp:156
namespace f4m_141a16390 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace LuaPlus {

class LuaState;

class LuaObject
{
public:
    uint8_t unknown000[0x8];
    uint32_t value008;
    uint8_t unknown00c[0x4];
    float value010;
    void ChangeState(LuaState* state);
};

}
}

void LuaPlus_LuaObject_AssignInteger(hkbInternal::LuaPlus::LuaObject* object, hkbInternal::LuaPlus::LuaState* state, int value)
{
    object->ChangeState(state);
    object->value010 = static_cast<float>(value);
    object->value008 = 3;
}
}   // namespace f4m_141a16390

// @f4 0x141a163c0
// hkbInternal::LuaPlus::LuaObject::AssignLightUserData   luaobject.cpp:163
namespace f4m_141a163d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void LuaPlus_LuaObject_ChangeState(void*, void*, void*);

void LuaPlus_LuaObject_AssignLightUserData(Object* apArg1, void* apArg2, void* apArg3)
{
    LuaPlus_LuaObject_ChangeState(apArg1, apArg2, apArg3);
    apArg1->m10 = apArg3;
    apArg1->m8 = 2;
}
}   // namespace f4m_141a163d0

// @f4 0x141a16400
// hkbInternal::LuaPlus::LuaObject::AssignNewTable   luaobject.cpp:170
namespace f4m_141a16410 {
// src: PC_PDB_2019 0x141a16410
// hkbInternal::LuaPlus::LuaObject::AssignNewTable

extern "C" void hkbInternal_lua_createtable(void* L, int narray, int numhash);

namespace hkbInternal {
    struct HksObject {
        uint64_t a;
        uint64_t b;
    };

    namespace LuaPlus {
        class LuaState {
        public:
            char pad0[0x48];
            HksObject* m_top;
        };

        class LuaObject {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;

            void ChangeState(LuaState* state);
            void AssignNewTable(LuaState* state, int narray, int numhash);
        };

        void LuaObject::AssignNewTable(LuaState* state, int narray, int numhash)
        {
            ChangeState(state);
            LuaState* s = m_state;
            hkbInternal_lua_createtable(s, narray, numhash);
            HksObject obj = *(s->m_top - 1);
            --s->m_top;
            m_object = obj;
        }
    }
}
}   // namespace f4m_141a16410

// @f4 0x141a16470
// hkbInternal::LuaPlus::LuaObject::AssignNil   luaobject.cpp:179
namespace f4m_141a16480 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void LuaPlus_LuaObject_ChangeState(void*);

void LuaPlus_LuaObject_AssignNil(Object* apArg1)
{
    LuaPlus_LuaObject_ChangeState(apArg1);
    apArg1->m8 = 0;
}
}   // namespace f4m_141a16480

// @f4 0x141a164a0
// hkbInternal::LuaPlus::LuaObject::AssignNumber   luaobject.cpp:186
namespace f4m_141a164b0 {
struct Value_141a164b0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t type;       
    uint32_t unk0c;      
    float value;         
};

void LuaPlus_LuaObject_ChangeState(Value_141a164b0* object);

void LuaPlus_LuaObject_AssignNumber(Value_141a164b0* object, float value, float extra)
{
    float saved = extra;
    LuaPlus_LuaObject_ChangeState(object);
    object->type = 3;
    object->value = saved;
}
}   // namespace f4m_141a164b0

// @f4 0x141a164e0
// hkbInternal::LuaPlus::LuaObject::AssignString   luaobject.cpp:193
namespace f4m_141a164f0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx)
    {
        const HksObject* p = L->m_apistack.top + idx;
        return (p < L->m_apistack.base) ? 0 : p;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Makes this object the string value (nil for a null pointer) in the given state.
// src: PC_PDB_2019 0x141a164f0
void hkbInternal::LuaPlus::LuaObject::AssignString(LuaState* state, const char* value)
{
    ChangeState(state);
    lua_State* L = GetCState();
    hks_pushstring(L, value);
    const HksObject o = L->m_apistack.top[-1];
    lua_pop(L, 1);
    m_object = o;
}
}   // namespace f4m_141a164f0

// @f4 0x141a16570
// hkbInternal::LuaPlus::LuaObject::AssignThread   luaobject.cpp:202
namespace f4m_141a16580 {
// src: PC_PDB_2019 0x141a16580
// Moves the object onto the thread state's current value pair and republishes it.

extern "C" void LuaPlus_LuaObject_ChangeState(void* obj, void* state);
extern "C" int hkbInternal_lua_newthread(void* state);

struct LuaThreadEntry
{
    void* m00;
    void* m08;
};

struct LuaThreadState
{
    uint8_t pad00[0x48];
    LuaThreadEntry* m48;
};

struct LuaObjectFields
{
    LuaThreadState* pState;
    void* pFirst;
    void* pSecond;
};

void LuaPlus_LuaObject_AssignThread(LuaObjectFields* obj, void* state)
{
    LuaPlus_LuaObject_ChangeState(obj, state);
    LuaThreadState* lua = obj->pState;

    hkbInternal_lua_newthread(lua);

    LuaThreadEntry* entry = lua->m48;
    LuaThreadEntry prev = entry[-1];
    lua->m48 = lua->m48 - 1;
    obj->pFirst = prev.m00;
    obj->pSecond = prev.m08;
}
}   // namespace f4m_141a16580

// @f4 0x141a165c0
// hkbInternal::LuaPlus::LuaObject::GetMetaTable   luaobject.cpp:349
namespace f4m_141a165d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkbInternal_hks_obj_getmetatable(void*, void*, void*);
void LuaPlus_LuaObject_ctor_2(void*, void*);

void* LuaPlus_LuaObject_GetMetaTable(Object* apArg1, Object2* apArg2)
{
    LuaPlus_LuaObject_ctor_2(apArg2, apArg1->m0);
    hkbInternal_hks_obj_getmetatable(apArg1->m0, &apArg1->m8, &apArg2->m8);
    return apArg2;
}
}   // namespace f4m_141a165d0

// @f4 0x141a16600
// hkbInternal::LuaPlus::LuaObject::ObjLen   luaobject.cpp:358
namespace f4m_141a16610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

void hkbInternal_hks_obj_objlen(void*, void*);

void LuaPlus_LuaObject_ObjLen(Object* apArg1)
{
    hkbInternal_hks_obj_objlen(apArg1->m0, &apArg1->m8);
}
}   // namespace f4m_141a16610

// @f4 0x141a16620
// hkbInternal::LuaPlus::LuaObject::GetTableCount   luaobject.cpp:363
namespace f4m_141a16630 {
struct Object_141a16630 {
    uint8_t unk00[0x28];                 
};

struct WorkArea_141a16630 {
    uint64_t key;                        
    uint8_t unk08[0x20];                 
    Object_141a16630 first;              
    Object_141a16630 second;             
    uint8_t flag;                        
};

struct Input_141a16630 {
    void* unk00;                         
};

void LuaPlus_LuaObject_ctor_4(void* work, void* arg);
void LuaPlus_LuaObject_ctor_2(void* buffer, void* value);
void LuaPlus_LuaObject_AssignNil(void* buffer, uint64_t key);
void LuaPlus_LuaTableIterator_Next(void* work);
void LuaPlus_LuaObject_dtor(void* object);

uint32_t LuaPlus_LuaObject_GetTableCount(Input_141a16630* arg)
{
    uint32_t count = 0;
    WorkArea_141a16630 work;
    LuaPlus_LuaObject_ctor_4(&work, arg);
    LuaPlus_LuaObject_ctor_2(&work.first, arg->unk00);
    LuaPlus_LuaObject_ctor_2(&work.second, arg->unk00);
    work.flag = 0;
    LuaPlus_LuaObject_AssignNil(&work.first, work.key);
    LuaPlus_LuaTableIterator_Next(&work);
    while (work.flag != 0) {
        ++count;
        LuaPlus_LuaTableIterator_Next(&work);
    }
    LuaPlus_LuaObject_dtor(&work.second);
    LuaPlus_LuaObject_dtor(&work.first);
    LuaPlus_LuaObject_dtor(&work);
    return count;
}
}   // namespace f4m_141a16630

// @f4 0x141a166f0
// hkbInternal::LuaPlus::LuaObject::CreateTable   luaobject.cpp:378
namespace f4m_141a16700 {
struct Container_141a16700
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16700
{
    Container_141a16700* container;  
};

struct Range_141a16700
{
    Container_141a16700* container;  
    uint32_t count;                  
};

void hkbInternal_lua_createtable(Container_141a16700* container, int a, int b);
void LuaPlus_LuaObject_ctor_3(void* target, Range_141a16700* range);
void LuaPlus_LuaObject_SetByType(Holder_141a16700* holder, void* arg, void* arg2);

void* LuaPlus_LuaObject_CreateTable(Holder_141a16700* holder, void* arg, void* arg2)
{
    Container_141a16700* container = holder->container;
    hkbInternal_lua_createtable(container, 0, 0);

    Range_141a16700 range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    LuaPlus_LuaObject_ctor_3(arg, &range);

    holder->container->end -= 0x10;
    LuaPlus_LuaObject_SetByType(holder, arg2, arg);
    return arg;
}
}   // namespace f4m_141a16700

// @f4 0x141a16780
// hkbInternal::LuaPlus::LuaObject::CreateTable   luaobject.cpp:385
namespace f4m_141a16790 {
struct Container_141a16700;
struct Range_141a16700;

struct Container_141a16790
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16790
{
    Container_141a16790* container;  
};

struct Snapshot_141a16790
{
    Container_141a16790* container;  
    uint32_t count;                  
};
void hkbInternal_lua_createtable(Container_141a16700*,int,int);
void LuaPlus_LuaObject_ctor_3(void*,Range_141a16700*);
void LuaPlus_LuaObject_SetByType_2(Holder_141a16790* holder, uint32_t count, void* dest);

void* LuaPlus_LuaObject_CreateTable_2(Holder_141a16790* holder, void* dest, uint32_t count)
{
    Container_141a16790* container = holder->container;
    hkbInternal_lua_createtable((Container_141a16700*)container, 0, 0);

    Snapshot_141a16790 snapshot;
    int64_t diff = (int64_t)container->end - (int64_t)container->begin;
    snapshot.container = container;
    snapshot.count = (uint32_t)(diff >> 4);
    LuaPlus_LuaObject_ctor_3(dest, (Range_141a16700*)&snapshot);

    holder->container->end -= 0x10;
    LuaPlus_LuaObject_SetByType_2(holder, count, dest);
    return dest;
}
}   // namespace f4m_141a16790

// @f4 0x141a16810
// hkbInternal::LuaPlus::LuaObject::CreateTable   luaobject.cpp:392
namespace f4m_141a16820 {
struct Container_141a16700;
struct Range_141a16700;

struct Container_141a16820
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
    uint64_t end;      
    uint64_t begin;    
};

struct Holder_141a16820
{
    Container_141a16820* container;  
};

struct Range_141a16820
{
    Container_141a16820* container;  
    uint32_t count;                  
};
void hkbInternal_lua_createtable(Container_141a16700*,int,int);
void LuaPlus_LuaObject_ctor_3(void*,Range_141a16700*);
void LuaPlus_LuaObject_SetByType_3(Holder_141a16820* holder, void* arg, void* arg2);

void* LuaPlus_LuaObject_CreateTable_3(Holder_141a16820* holder, void* arg, void* arg2)
{
    Container_141a16820* container = holder->container;
    hkbInternal_lua_createtable((Container_141a16700*)container, 0, 0);

    Range_141a16820 range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    LuaPlus_LuaObject_ctor_3(arg, (Range_141a16700*)&range);

    holder->container->end -= 0x10;
    LuaPlus_LuaObject_SetByType_3(holder, arg2, arg);
    return arg;
}
}   // namespace f4m_141a16820

// @f4 0x141a169f0
// hkbInternal::LuaPlus::LuaObject::RegisterHelper   luaobject.cpp:540
namespace f4m_141a16a00 {
struct ScriptStackSlot_141a16a00
{
    void* first;    
    void* second;   
};

struct ScriptBuilder_141a16a00
{
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    ScriptStackSlot_141a16a00* stack;   
};

struct BuildContext_141a16a00
{
    ScriptBuilder_141a16a00* builder;   
    void* unk08;    
    void* unk10;    
};

uint8_t* hkbInternal_lua_newuserdata(ScriptBuilder_141a16a00* builder, uint32_t length);
void hkbInternal_hksi_lua_insert(ScriptBuilder_141a16a00* builder, int count);
void hkbInternal_hks_pushnamedcclosure(ScriptBuilder_141a16a00* builder, void* payload, int count, const char* name, int flags);
void hkbInternal_hksi_lua_setfield(ScriptBuilder_141a16a00* builder, int code, void* scope);

void LuaPlus_LuaObject_RegisterHelper(BuildContext_141a16a00* context, void* scope, void* payload, int count,
                   const void* prefixData, uint32_t prefixLength, const void* suffixData, uint32_t suffixLength)
{
    ScriptBuilder_141a16a00* builder = context->builder;
    ScriptStackSlot_141a16a00* slot = builder->stack;

    slot->first = context->unk08;
    slot->second = context->unk10;
    builder->stack = slot + 1;

    if (suffixLength != 0)
    {
        uint8_t* buffer = hkbInternal_lua_newuserdata(builder, prefixLength + suffixLength);
        uint32_t copied = 0;
        if (prefixLength != 0)
        {
            memcpy(buffer, prefixData, prefixLength);
            copied = prefixLength;
        }
        memcpy(buffer + copied, suffixData, suffixLength);
        ++count;
    }

    if (count > 0)
        hkbInternal_hksi_lua_insert(builder, -count);

    hkbInternal_hks_pushnamedcclosure(builder, payload, count, "function", 0);
    hkbInternal_hksi_lua_setfield(builder, -2, scope);
    builder->stack -= 1;
}
}   // namespace f4m_141a16a00

// @f4 0x141a16af0
// hkbInternal::LuaPlus::LuaObject::AddToLinkedList   luaobject.cpp:24
namespace f4m_141a16b00 {
void LuaPlus_LuaObject_AddToLinkedList(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  *argument1 = argument2;
  value1 = *(int64_t *)(*(int64_t *)(argument2 + 0x10) + 0x588);
  if (value1 == 0) {
    *(int64_t **)(*(int64_t *)(argument2 + 0x10) + 0x588) = argument1;
    argument1[3] = 0;
    argument1[4] = 0;
    return;
  }
  argument1[3] = value1;
  *(int64_t **)(*(int64_t *)(argument2 + 0x10) + 0x588) = argument1;
  *(int64_t **)(argument1[3] + 0x20) = argument1;
  argument1[4] = 0;
  return;
}
}   // namespace f4m_141a16b00

// @f4 0x141a16b40
// hkbInternal::LuaPlus::LuaObject::RemoveFromLinkedList   luaobject.cpp:46
namespace f4m_141a16b50 {
void LuaPlus_LuaObject_RemoveFromLinkedList(int64_t *argument1)
{
  if (*argument1 != 0) {
    if (argument1[4] == 0) {
      *(int64_t *)(*(int64_t *)(*argument1 + 0x10) + 0x588) = argument1[3];
    }
    else {
      *(int64_t *)(argument1[4] + 0x18) = argument1[3];
    }
    if (argument1[3] != 0) {
      *(int64_t *)(argument1[3] + 0x20) = argument1[4];
    }
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_141a16b50

// @f4 0x141a16b90
// hkbInternal::LuaPlus::LuaObject::ChangeState   luaobject.cpp:72
namespace f4m_141a16ba0 {
extern "C" void LuaPlus_LuaObject_RemoveFromLinkedList(void*);
extern "C" void LuaPlus_LuaObject_AddToLinkedList(void*, void*);
void LuaPlus_LuaObject_ChangeState(void* self, void* state) {

    if (state == *(void**)self) return;
    LuaPlus_LuaObject_RemoveFromLinkedList(self);
    LuaPlus_LuaObject_AddToLinkedList(self, state);
}
}   // namespace f4m_141a16ba0

// @f4 0x141a16bd0
// hkbInternal::LuaPlus::ReportError   luaplus.cpp:38
namespace f4m_141a16be0 {
// src: PC_PDB_2019 0x141a16be0
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
const char* hkbInternal_hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned long long* len);
extern void (*hkbInternal_LuaPlus_g_errorFunction)(lua_State* L, const char* msg);
void hkbInternal_LuaPlus_ReportError(lua_State* L)
{
  HksObject* err = L->top - 1;
  const char* msg;
  if (err < L->base)
    msg = 0;
  else
    msg = hkbInternal_hks_obj_tolstring(L, err, 0);
  hkbInternal_LuaPlus_g_errorFunction(L, msg);
}
}   // namespace f4m_141a16be0

// @f4 0x141a16c20
// hkbInternal::hksf_fopen   filewindows.cpp:73
namespace f4m_141a16c30 {
namespace hkbInternal
{
	typedef void* (*HksReallocFunc)(void*, void*, unsigned __int64, unsigned __int64);

	struct HksFile
	{
		FILE* m_file;  // 00
	};

	HksFile* hkbInternal_allocateFile(HksReallocFunc frealloc, void* allocatorUD);  // allocates an HksFile

	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc frealloc, void* allocatorUD);

	// src: PC_PDB_2019 0x141a16c30
	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc frealloc, void* allocatorUD)
	{
		FILE* fp = _fsopen(filename, mode, _SH_DENYNO);
		if (fp) {
			HksFile* file = hkbInternal_allocateFile(frealloc, allocatorUD);
			file->m_file = fp;
			return file;
		}
		return 0;
	}
}
}   // namespace f4m_141a16c30

// @f4 0x141a16c80
// hkbInternal::hksf_fprintf   filewindows.cpp:89
namespace f4m_141a16c90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksFile {
    FILE* stream;
};

}

int hkbInternal_hksf_fprintf(hkbInternal::HksFile* file, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vfprintf(file->stream, format, args);
    va_end(args);
    return result;
}
}   // namespace f4m_141a16c90

// @f4 0x141a16cb0
// hkbInternal::hksf_vfprint   filewindows.cpp:99
namespace f4m_141a16cc0 {
// src: PC_PDB_2019 0x141a16cc0

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it writes to, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Formats one line of script output into the file's stream.
int hksf_vfprint(HksFile* file, const char* format, char* args)
{
    return vfprintf(file->m_file, format, args);
}

}  // namespace hkbInternal
}   // namespace f4m_141a16cc0

// @f4 0x141a16cc0
// hkbInternal::hksf_fflush   filewindows.cpp:195
namespace f4m_141a16cd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
struct HksFile
{
    FILE* stream;
};

int hkbInternal_hksf_fflush(HksFile* file)
{
    if (file != NULL)
        return fflush(file->stream);
    return fflush(NULL);
}
}
}   // namespace f4m_141a16cd0

// @f4 0x141a16ce0
// hkbInternal::hksf_popen   filewindows.cpp:207
namespace f4m_141a16cf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksFile
    {
        void* unknown000;
    };
}

typedef void* (__cdecl* FileCallback)(void*, void*, uint64_t, uint64_t);

hkbInternal::HksFile* hkbInternal_allocateFile(FileCallback callback, void* context);

hkbInternal::HksFile* hkbInternal_hksf_popen(char const* command, char const* mode, FileCallback callback, void* context)
{
    hkbInternal::HksFile* file = hkbInternal_allocateFile(callback, context);
    file->unknown000 = _popen(command, mode);
    return file;
}
}   // namespace f4m_141a16cf0

// @f4 0x141a16d30
// hkbInternal::hksf_pclose   filewindows.cpp:243
namespace f4m_141a16d40 {
namespace hkbInternal {

typedef int (*function)();

// A script file the VM reads: the CRT stream, the allocator the VM installed for it, and the
// allocator's user data.
struct HksFile {
    FILE* m_file;              // +0x00
    function* m_allocator;     // +0x08
    void* m_allocatorUD;       // +0x10
};

// src: PC_PDB_2019 0x141a16d40
int hksf_feof(HksFile* file)
{
    return _pclose(file->m_file);
}

} // namespace hkbInternal
}   // namespace f4m_141a16d40

// @f4 0x141a16d40
// hkbInternal::hksf_wrapFileHandle   filewindows.cpp:221
namespace f4m_141a16d50 {
extern uint64_t hkbInternal_allocateFile(uint64_t, uint64_t);

void hkbInternal_hksf_wrapFileHandle(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_allocateFile((uint64_t)(argument2), (uint64_t)(argument3));
  *value1 = argument1;
  return;
}
}   // namespace f4m_141a16d50

// @f4 0x141a16d70
// hkbInternal::hksf_feof   filewindows.cpp:229
namespace f4m_141a16d80 {
// src: PC_PDB_2019 0x141a16d80

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it reads from, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Reports whether the file's stream has hit its end.
int hksf_fgetc(HksFile* file)
{
    return feof(file->m_file);
}

}  // namespace hkbInternal
}   // namespace f4m_141a16d80

// @f4 0x141a16d80
// hkbInternal::hksf_clearerr   filewindows.cpp:236
namespace f4m_141a16d90 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16d90
void hksf_clearerr(HksFile* file)
{
    clearerr(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16d90

// @f4 0x141a16d90
// hkbInternal::hksf_fgetc   filewindows.cpp:254
namespace f4m_141a16da0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// Reads one character from the file.
// src: REASONED (the body is the CRT fgetc applied to the stream the handle holds)
int hkbInternal_hksf_fgetc(HksFile* file)
{
    return fgetc(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16da0

// @f4 0x141a16da0
// hkbInternal::hksf_fseek   filewindows.cpp:261
namespace f4m_141a16db0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16db0
int hksf_fseek(HksFile* file, long offset, int whence)
{
    return fseek(file->fp, offset, whence);
}

} // namespace hkbInternal
}   // namespace f4m_141a16db0

// @f4 0x141a16db0
// hkbInternal::hksf_ftell   filewindows.cpp:268
namespace f4m_141a16dc0 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The position the stream is at.
// src: REASONED (the body is the CRT ftell applied to the stream the handle holds)
long hkbInternal_hksf_ftell(HksFile* file)
{
    return ftell(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16dc0

// @f4 0x141a16dc0
// hkbInternal::hksf_ungetc   filewindows.cpp:275
namespace f4m_141a16dd0 {
int hkbInternal_hksf_ungetc(int c, FILE** stream)
{
    return ungetc(c, *stream);
}
}   // namespace f4m_141a16dd0

// @f4 0x141a16dd0
// hkbInternal::hksf_fgets   filewindows.cpp:282
namespace f4m_141a16de0 {
// Reads a line into buf from the stream held by the given handle.
char* hkbInternal_hksf_fgets(char* buf, int size, FILE** pfile)
{
    return fgets(buf, size, *pfile);
}
}   // namespace f4m_141a16de0

// @f4 0x141a16de0
// hkbInternal::hksf_readFloat   filewindows.cpp:289
namespace f4m_141a16df0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern char DAT_142c4c190[];

namespace hkbInternal {
struct HksFile {
    FILE* stream;
};
}

int hkbInternal_hksf_readFloat(hkbInternal::HksFile* file, float* d)
{
    return fscanf_s(file->stream, DAT_142c4c190, d);
}
}   // namespace f4m_141a16df0

// @f4 0x141a16e00
// hkbInternal::hksf_ferror   filewindows.cpp:296
namespace f4m_141a16e10 {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The stream's error flag.
// src: REASONED (the body is the CRT ferror applied to the stream the handle holds)
int hkbInternal_hksf_ferror(HksFile* file)
{
    return ferror(file->fp);
}

} // namespace hkbInternal
}   // namespace f4m_141a16e10

// @f4 0x141a16e10
// hkbInternal::hksf_setVbuf   filewindows.cpp:303
namespace f4m_141a16e20 {
// src: PC_PDB_2019 0x141a16e20
// hkbInternal::hksf_setVbuf

namespace hkbInternal {

struct HksFile
{
    FILE* m_file;               // 0x00
    void* m_allocator;          // 0x08
    void* m_allocatorUD;        // 0x10
};

int hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size);

} // namespace hkbInternal

int hkbInternal::hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size)
{
    return setvbuf(file->m_file, buffer, mode, size);
}
}   // namespace f4m_141a16e20

// @f4 0x141a16e20
// hkbInternal::hksf_freopen   filewindows.cpp:310
namespace f4m_141a16e30 {
// src: PC_PDB_2019 0x141a16e30
// hkbInternal::hksf_freopen

extern "C" __declspec(dllimport) int __cdecl freopen_s(void** pFile, const char* filename, const char* mode, void* stream);

namespace hkbInternal {

class HksFile
{
public:
    void* m_file;           // 0x00
    void* m_allocator;      // 0x08
    void* m_allocatorUD;    // 0x10
};

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file);

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file)
{
    freopen_s(&file->m_file, filename, mode, file->m_file);
    return file;
}

} // namespace hkbInternal
}   // namespace f4m_141a16e30

// @f4 0x141a16e90
// hkbInternal::hksf_fclose   filewindows.cpp:106
namespace f4m_141a16ea0 {
int hkbInternal_deleteFile(void* object);

struct FileObject_141a16ea0
{
    FILE* file;
};

int hkbInternal_hksf_fclose(FileObject_141a16ea0* object, uint8_t closeFile)
{
    int result = 0;
    if (closeFile)
        result = fclose(object->file);
    hkbInternal_deleteFile(object);
    return result;
}
}   // namespace f4m_141a16ea0

// @f4 0x141a16ed0
// hkbInternal::hksf_remove   filewindows.cpp:120
namespace f4m_141a16ee0 {
extern void (*imp_remove)(void);

void hkbInternal_hksf_remove(void)
{
    imp_remove();
    return;
}
}   // namespace f4m_141a16ee0

// @f4 0x141a16ee0
// hkbInternal::hksf_rename   filewindows.cpp:129
namespace f4m_141a16ef0 {
extern void (*imp_rename)(void);

void hkbInternal_hksf_rename(void)
{
    imp_rename();
    return;
}
}   // namespace f4m_141a16ef0

// @f4 0x141a16ef0
// hkbInternal::hksf_fileLength   filewindows.cpp:169
namespace f4m_141a16f00 {
extern "C" __declspec(dllimport) long ftell(void* stream);
extern "C" __declspec(dllimport) int fseek(void* stream, long offset, int origin);

int64_t hkbInternal_hksf_fileLength(void** handle)
{
    int64_t position = ftell(*handle);
    fseek(*handle, 0, 2);
    int64_t size = ftell(*handle);
    fseek(*handle, static_cast<long>(position), 0);
    return size;
}
}   // namespace f4m_141a16f00

// @f4 0x141a16f50
// hkbInternal::hksf_fwrite   filewindows.cpp:181
namespace f4m_141a16f60 {
size_t hkbInternal_hksf_fwrite(void* buffer, size_t size, size_t count, FILE** stream)
{
    FILE* file = *stream;
    return fwrite(buffer, size, count, file);
}
}   // namespace f4m_141a16f60

// @f4 0x141a16f60
// hkbInternal::hksf_fread   filewindows.cpp:188
namespace f4m_141a16f70 {
namespace hkbInternal
{
// Open file the Havok file layer reads through.
struct HksFile
{
    FILE* m_file;            // 0x00
    void (*m_allocator)();   // 0x08
    void* m_allocatorUD;     // 0x10
};

unsigned __int64 hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n, HksFile* file);
}

// src: PC_PDB_2019 0x141a16f70
unsigned __int64 hkbInternal::hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n,
                                         hkbInternal::HksFile* file)
{
    return fread(buf, size, n, file->m_file);
}
}   // namespace f4m_141a16f70

// @f4 0x141a16f70
// hkbInternal::hksf_patchFilename   filewindows.cpp:66
namespace f4m_141a16f80 {
namespace hkbInternal {

// The filename patch is a no-op.
// src: PC_PDB_2019 0x141a16f80
int hksf_patchFilename(char* outbuffer, const char* filename)
{
    return 0;
}

}
}   // namespace f4m_141a16f80

// @f4 0x141a16f80
// hkbInternal::replace_with_slash   filewindows.cpp:138
namespace f4m_141a16f90 {
void hkbInternal_replace_with_slash(char *argument1,char argument2,char argument3)
{
  char value1;

  value1 = *argument1;
  while (value1 != '\0') {
    if (*argument1 == argument2) {
      *argument1 = argument3;
    }
    argument1 = argument1 + 1;
    value1 = *argument1;
  }
  return;
}
}   // namespace f4m_141a16f90

// @f4 0x141a16fa0
// hkbInternal::hksf_mkdir   filewindows.cpp:151
namespace f4m_141a16fb0 {
extern void (*imp_mkdir)(void);

void hkbInternal_hksf_mkdir(void)
{
    imp_mkdir();
    return;
}
}   // namespace f4m_141a16fb0

// @f4 0x141a16fb0
// hkbInternal::hksf_rmdir   filewindows.cpp:160
namespace f4m_141a16fc0 {
extern void (*imp_rmdir)(void);

void hkbInternal_hksf_rmdir(void)
{
    imp_rmdir();
    return;
}
}   // namespace f4m_141a16fc0

// @f4 0x141a16fc0
// hkbInternal::hksf_debugprintf   filecommon.cpp:12
namespace f4m_141a16fd0 {
void hkbInternal_hksf_debugvprintf(void* owner, void* args);

void hkbInternal_hksf_debugprintf(void* owner, ...)
{
    void* args = (char*)&owner + 8;
    hkbInternal_hksf_debugvprintf(owner, args);
}
}   // namespace f4m_141a16fd0

// @f4 0x141a16ff0
// hkbInternal::hksf_debugvprintf   filewindows.cpp:331
namespace f4m_141a17000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{

void hkbInternal_hksf_debugvprintf(char const* format, char* args)
{
    char buffer[1000];
    _vsnprintf_s(buffer, 1000, (size_t)-1, format, (va_list)args);
    OutputDebugStringA(buffer);
}

}
}   // namespace f4m_141a17000

// @f4 0x141a17030
// hkbInternal::LuaPlus::LuaStateOutFile::LuaStateOutFile   luastate_dumpobject.cpp:31
namespace f4m_141a17040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142df6570[];

Object* LuaPlus_LuaStateOutFile_ctor(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142df6570;
    return apArg1;
}
}   // namespace f4m_141a17040

// @f4 0x141a17050
// hkbInternal::LuaPlus::LuaStateOutFile::LuaStateOutFile   luastate_dumpobject.cpp:36
namespace f4m_141a17060 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142df6570[];
void LuaPlus_LuaStateOutFile_Open(Object*);

void* LuaPlus_LuaStateOutFile_ctor_2(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142df6570;
    apArg1->m10 = 0;
    LuaPlus_LuaStateOutFile_Open(apArg1);
    return apArg1;
}
}   // namespace f4m_141a17060

// @f4 0x141a17090
// hkbInternal::LuaPlus::LuaStateOutFile::~LuaStateOutFile   luastate_dumpobject.cpp:41
namespace f4m_141a170a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df6570[];
void LuaPlus_LuaStateOutFile_Close(Object*);

void LuaPlus_LuaStateOutFile_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142df6570;
    LuaPlus_LuaStateOutFile_Close(apArg1);
}
}   // namespace f4m_141a170a0

// @f4 0x141a17120
// hkbInternal::LuaPlus::LuaStateOutFile::Close   luastate_dumpobject.cpp:56
namespace f4m_141a17130 {
// addr: 0x141a17130
// src: reasoned from the guarded tail call

namespace hkbInternal
{
    struct HksFile;
    int hksf_fclose(HksFile* file, bool close);
}

struct Object_141a17130
{
    uint64_t unk00;
    hkbInternal::HksFile* file;
    uint8_t enabled;
};

void LuaPlus_LuaStateOutFile_Close(Object_141a17130* self)
{
    if (self->file != 0 && self->enabled != 0)
        hkbInternal::hksf_fclose(self->file, true);
}
}   // namespace f4m_141a17130

// @f4 0x141a171f0
// hkbInternal::LuaPlus::hks_default_luaplus_errorFunc   luaplus.cpp:32
namespace f4m_141a17200 {
namespace hkbInternal {

struct lua_State;

namespace LuaPlus {

// src: PC_PDB_2019 0x141a17200
void hks_default_luaplus_errorFunc(lua_State*, const char* msg)
{
    fprintf(stderr, "LuaFunction Error: %s\n", msg);
    __debugbreak();
}

}
}
}   // namespace f4m_141a17200

// @f4 0x141a17610
// hkbInternal::allocateFile   filewindows.cpp:35
namespace f4m_141a17620 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void* hks_defaultAllocator(void*, void*, unsigned __int64, unsigned __int64);
}

typedef void* (*Allocator)(void*, void*, unsigned __int64, unsigned __int64);

struct AllocatedBlock
{
    uint8_t unknown000[8];
    Allocator allocator;
    void* source;
};

void* hkbInternal_allocateFile(void* allocator, void* source)
{
    Allocator chosen = allocator ? (Allocator)allocator : &hkbInternal::hks_defaultAllocator;
    AllocatedBlock* block;
    if (chosen)
    {
        block = (AllocatedBlock*)chosen(source, nullptr, 0, 0x18);
        if (block)
        {
            block->allocator = chosen;
            block->source = source;
        }
    }
    else
    {
        block = nullptr;
    }
    return block;
}
}   // namespace f4m_141a17620

// @f4 0x141a17670
// hkbInternal::deleteFile   filewindows.cpp:53
namespace f4m_141a17680 {
void hkbInternal_deleteFile(void* object)
{
    struct Caller {
        uint8_t unknown000[8];
        void (*unknown008)(void*, void*, uint32_t, uint32_t);
        void* unknown010;
    };
    Caller* caller = static_cast<Caller*>(object);
    caller->unknown008(caller->unknown010, object, 0x18, 0);
}
}   // namespace f4m_141a17680

// @f4 0x141a176f0
// hkbInternal::hks::dlmalloc::hks_unmap   hks_dlmalloc.cpp:3718
namespace f4m_141a17700 {
// addr: 0x141a17700
// src: reasoned

struct State141a17700 {
    uint8_t unk000[0x390];
    uint64_t unk390;
    uint64_t unk398;
    uint8_t unk3a0[0x10];
    uint64_t unk3b0;
};

typedef uint64_t (*Callback_141a17700)(uint64_t, void*, uint64_t, uint64_t);

int hks_dlmalloc_hks_unmap(State141a17700* state, void* arg, uint64_t amount)
{
    Callback_141a17700 callback = (Callback_141a17700)state->unk390;
    callback(state->unk398, arg, amount, 0);
    state->unk3b0 -= amount;
    return 0;
}
}   // namespace f4m_141a17700

// @f4 0x141a1a310
// hkbInternal::hks::BytecodeReader::getReadMethod   bytecodereader.cpp:895
namespace f4m_141a1a320 {
// Stand-in for the class that owns hks_BytecodeReader_getReadMethod; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* hks_BytecodeReader_getReadMethod();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::hks_BytecodeReader_getReadMethod()
{
    return unk78;
}
}   // namespace f4m_141a1a320

// @f4 0x141a1a690
// hkbInternal::hks::BytecodeReader::signalError   bytecodereader.cpp:900
namespace f4m_141a1a6a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

void hkbInternal_hksi_lua_pushfstring(void*, const char*, void*, void*);

void hks_BytecodeReader_signalError(Object* apArg1, void* apArg2)
{
    hkbInternal_hksi_lua_pushfstring(apArg1->m0, "%s: %s in precompiled chunk", apArg1->m70, apArg2);
}
}   // namespace f4m_141a1a6a0

// @f4 0x141a1add0
// hkbInternal::hks::BytecodeReader::Reader::Reader   bytecodereader.cpp:46
namespace f4m_141a1ade0 {
// addr: 0x141a1ade0
// src: reasoned from class layout in this build

struct Reader_141a1ade0
{
    void* m00;          // 00
    void* m08;          // 08
    void* m10;          // 10
    void* m18;          // 18
    uint64_t m20;       // 20
    void* m28;          // 28
    uint32_t m30;       // 30
    char pad34[4];      // 34
    uint32_t m38;       // 38
    char pad3c[4];      // 3c
    uint64_t m40;       // 40
    uint64_t m48;       // 48
    uint64_t m50;       // 50
};

Reader_141a1ade0* BytecodeReader_Reader_ctor(Reader_141a1ade0* self, void* a2, void* a3, void* a4, void* a5, uint64_t a6)
{
    self->m00 = 0;
    self->m08 = a2;
    self->m10 = a3;
    self->m18 = a4;
    self->m20 = a6;
    self->m28 = a5;
    self->m30 = 0;
    self->m38 = 0;
    self->m40 = 0;
    self->m48 = 0;
    self->m50 = 0;
    return self;
}
}   // namespace f4m_141a1ade0

// @f4 0x141a1ae20
// hkbInternal::hks::BytecodeReader::Reader::~Reader   bytecodereader.cpp:50
namespace f4m_141a1ae30 {
extern void hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void BytecodeReader_Reader_dtor(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    return;
  }
  hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x10)), (uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(*(uint64_t *)(argument1 + 0x48)), (uint64_t)(0xc));
  return;
}
}   // namespace f4m_141a1ae30

// @f4 0x141a1b170
// hkbInternal::hks::BytecodeReader::Reader::getNextReadPos   bytecodereader.cpp:58
namespace f4m_141a1b180 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
};

void BytecodeReader_Reader_getMore(Object*);
void BytecodeReader_Reader_signalError(Object*, const char*);

void* BytecodeReader_Reader_getNextReadPos(Object* apArg1)
{
    if (apArg1->m20 > 0)
    {
        return apArg1->m28;
    }
    BytecodeReader_Reader_getMore(apArg1);
    if (apArg1->m30 == 1)
    {
        BytecodeReader_Reader_signalError(apArg1, "unexpected end");
        return 0;
    }
    return apArg1->m28;
}
}   // namespace f4m_141a1b180

// @f4 0x141a1b1f0
// hkbInternal::hks::BytecodeReader::Reader::getMore   bytecodereader.cpp:134
namespace f4m_141a1b200 {
struct Loader_141a1b200
{
    uint64_t unk00;
    void* context;                  
    void* (*load)(void* context, void* arg, void** out);  
    void* arg;                      
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void BytecodeReader_Reader_getMore(Loader_141a1b200* loader)
{
    void* out;
    void* result = loader->load(loader->context, loader->arg, &out);
    if (result != 0 && out != 0)
    {
        loader->unk20 = (uint64_t)out;
        loader->unk28 = (uint64_t)result;
    }
    else
    {
        loader->unk30 = 1;
    }
}
}   // namespace f4m_141a1b200

// @f4 0x141a1b240
// hkbInternal::hks::BytecodeReader::Reader::signalError   bytecodereader.cpp:153
namespace f4m_141a1b250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hks_BytecodeReader_signalError(void*);

void BytecodeReader_Reader_signalError(Object* apArg1)
{
    hks_BytecodeReader_signalError(apArg1->m0);
}
}   // namespace f4m_141a1b250

// @f4 0x141a1b250
// hkbInternal::hks::LookaheadReader::LookaheadReader   bytecodereader.cpp:910
namespace f4m_141a1b260 {
struct Holder_141a1b260
{
    void* unk00;          
    void* unk08;          
    void* unk10;          
    uint32_t unk18;       
    uint32_t unk1c;       
    void* unk20;          
    uint8_t unk28;        
};

typedef void* (*Callback_141a1b260)(void* a, void* b, void* out);

Holder_141a1b260* hks_LookaheadReader_ctor(Holder_141a1b260* self, void* a, void* b, void* c)
{
    self->unk08 = b;
    self->unk00 = a;
    self->unk10 = c;
    self->unk18 = 1;
    Callback_141a1b260 callback = (Callback_141a1b260)b;
    self->unk20 = callback(a, c, &self->unk28);
    return self;
}
}   // namespace f4m_141a1b260

// @f4 0x141a1b2f0
// hkbInternal::hks::LookaheadReader::hasNextByte   bytecodereader.cpp:934
namespace f4m_141a1b300 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
};


int hks_LookaheadReader_hasNextByte(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if (apArg1->m28 > 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a1b300

// @f4 0x141a1b310
// hkbInternal::hks::LookaheadReader::peekNextByte   bytecodereader.cpp:939
namespace f4m_141a1b320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};


int hks_LookaheadReader_peekNextByte(Object* apArg1)
{
    return apArg1->m20->m0;
}
}   // namespace f4m_141a1b320

// @f4 0x141a1c280
// hkbInternal::hks::HashTable::assertCanUseForReffing   table.cpp:1707
namespace f4m_141a1c290 {
struct Obj_141a1c290
{
    void hks_HashTable_assertCanUseForReffing();
};

void Obj_141a1c290::hks_HashTable_assertCanUseForReffing()
{
}
}   // namespace f4m_141a1c290

// @f4 0x141a1d490
// hkbInternal::hks::BytecodeWriter::BytecodeWriter   bytecodewriter.cpp:140
namespace f4m_141a1d4a0 {
namespace hkbInternal
{
namespace hks
{
struct lua_State;
struct HashTable;
struct HksGlobal_a1d4a0
{
    char pad[0x5a0];
    int swapMode;
};
struct LuaStateData
{
    char pad[0x10];
    HksGlobal_a1d4a0* m_global;
};
}

enum HksBytecodeStrippingLevel
{
    HKS_BYTECODE_STRIPPING_NONE = 0
};

namespace hks
{
extern "C" HashTable* hks_HashTable_Create(lua_State* state, unsigned int a, unsigned int b);

class BytecodeWriter
{
 public:
    BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious);

 private:
    lua_State* m_state;
    int (*m_writer)(lua_State*, void const*, unsigned __int64, void*);
    void* m_writerData;
    int m_stripLevel;
    int m_swapEndian;
    int m_status;
    char pad28[4];
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    char pad34[4];
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d4a0
BytecodeWriter::BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious)
{
    m_state = state;
    m_writer = writer;
    m_stripLevel = strippingLevel;
    m_writerData = writerData;
    m_swapEndian = 0;
    m_status = 0;
    m_seenPrototypes = 0;
    m_gcPrev = gcPrevious;
    m_offset = 0;
    m_prototypesTable = hks_HashTable_Create(state, 0, 0);
    if (reinterpret_cast<LuaStateData*>(m_state)->m_global->swapMode == 1)
        m_swapEndian = 1;
}
}
}
}   // namespace f4m_141a1d4a0

// @f4 0x141a1d500
// hkbInternal::hks::BytecodeWriter::dumpFunction   bytecodewriter.cpp:462
namespace f4m_141a1d510 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

void hks_StructProto_dumpPrototypes(void*, void*, void*, int);
void hkbInternal_hksi_luaL_error(void*, const char*);
void hks_BytecodeWriter_dumpHeader(void*, void*);
void hks_BytecodeWriter_dumpMethod(void*, void*, int);

int hks_BytecodeWriter_dumpFunction(Object* apArg1, Object2* apArg2)
{
    hks_BytecodeWriter_dumpHeader(apArg1, apArg2);
    hks_BytecodeWriter_dumpMethod(apArg1, apArg2, 0);
    if (apArg1->m30 != 0)
    {
        if (apArg2->m10 > 0)
        {
            hkbInternal_hksi_luaL_error(apArg1->m0, "Attempt to dump a function that uses structures, and references upvalues outside its scope is not supported.");
        }
    }
    hks_StructProto_dumpPrototypes(apArg1->m0, apArg1->m28, apArg1, apArg1->m30);
    return apArg1->m20;
}
}   // namespace f4m_141a1d510

// @f4 0x141a1d570
// hkbInternal::hks::BytecodeWriter::getGcTable   bytecodewriter.cpp:493
namespace f4m_141a1d580 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hks_BytecodeWriter_getGcTable(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_141a1d580

// @f4 0x141a1d580
// hkbInternal::hks::BytecodeWriter::getGcPrev   bytecodewriter.cpp:499
namespace f4m_141a1d590 {
struct Obj_141a1d590
{
    char pad[56];
    void* f;
    void* hks_BytecodeWriter_getGcPrev();
};

void* Obj_141a1d590::hks_BytecodeWriter_getGcPrev()
{
    return f;
}
}   // namespace f4m_141a1d590

// @f4 0x141a1d8b0
// hkbInternal::hks::BytecodeWriter::dumpChildren   bytecodewriter.cpp:296
namespace f4m_141a1d8c0 {
struct Object_141a1d8c0 {
    uint8_t unk00[0x38];
    uint32_t count;
    uint32_t unk3c;
    void** items;
};

void hks_BytecodeWriter_dumpInt(void* self, uint32_t count);
void hks_BytecodeWriter_dumpMethod(void* self, void* item, void* arg);

void hks_BytecodeWriter_dumpChildren(void* self, Object_141a1d8c0* entry, void* arg)
{
    hks_BytecodeWriter_dumpInt(self, entry->count);
    for (uint32_t i = 0; i < entry->count; ++i)
        hks_BytecodeWriter_dumpMethod(self, entry->items[i], arg);
}
}   // namespace f4m_141a1d8c0

// @f4 0x141a1db50
// hkbInternal::hks::BytecodeWriter::dumpBlock   bytecodewriter.cpp:372
namespace f4m_141a1db60 {
// addr: 0x141a1db60
// src: reasoned layout

struct State_141a1db60 {
    void* unk00;
    void* callback;
    void* unk10;
    uint8_t pad18[0x08];
    uint32_t status;
    uint8_t pad24[0x1C];
    uint64_t total;
};

void hks_BytecodeWriter_dumpBlock(State_141a1db60* state, void* a2, int64_t a3)
{
    if (state->status == 0)
    {
        int64_t result = ((int64_t (*)(void*, void*, int64_t, void*))state->callback)(state->unk00, a2, a3, state->unk10);
        state->total += a3;
        state->status = (uint32_t)result;
    }
}
}   // namespace f4m_141a1db60

// @f4 0x141a1de70
// hkbInternal::hks::BytecodeWriter::dumpMethod   bytecodewriter.cpp:445
namespace f4m_141a1de80 {
namespace hkbInternal
{
namespace hks
{
struct Method;
struct InternString;
struct DebugInfo;

class BytecodeWriter
{
public:
    void dumpMethod(Method const* fun, InternString const* sourceName);
};
}
}

namespace hkbInternal
{
namespace hks
{
struct Method
{
    uint8_t pad0[0x10];
    uint16_t num_upvals;
    uint16_t m_numRegisters;
    uint8_t num_params;
    uint8_t m_flags;
    uint8_t pad16[6];
    uint8_t pad24[0x28];
    DebugInfo* m_debug;
};

struct InternString;
}
}

void hks_BytecodeWriter_updateReferencedPrototypes(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hks_BytecodeWriter_dumpInt(hkbInternal::hks::BytecodeWriter* writer, uint16_t value);
void hks_BytecodeWriter_dumpChar(hkbInternal::hks::BytecodeWriter* writer, unsigned char value);
void hks_BytecodeWriter_dumpInstructions(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hks_BytecodeWriter_dumpConstants(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hks_BytecodeWriter_dumpDebug(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);
void hks_BytecodeWriter_dumpChildren(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);

// src: PC_PDB_2019 0x141a1de80
void hkbInternal::hks::BytecodeWriter::dumpMethod(hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName)
{
    hks_BytecodeWriter_updateReferencedPrototypes(this, fun);
    hks_BytecodeWriter_dumpInt(this, fun->num_upvals);
    hks_BytecodeWriter_dumpInt(this, fun->num_params);
    hks_BytecodeWriter_dumpChar(this, (unsigned char)(fun->m_flags & 0xe7));
    hks_BytecodeWriter_dumpInt(this, fun->m_numRegisters);
    hks_BytecodeWriter_dumpInstructions(this, fun);
    hks_BytecodeWriter_dumpConstants(this, fun);
    hks_BytecodeWriter_dumpDebug(this, fun, sourceName);
    InternString const* childName = (InternString const*)fun->m_debug;
    if (childName != 0)
        childName = *(InternString const**)((uint8_t*)childName + 0x28);
    hks_BytecodeWriter_dumpChildren(this, fun, childName);
}
}   // namespace f4m_141a1de80

// @f4 0x141a1df20
// hkbInternal::hks::BytecodeWriter::writeAlignmentBytes   bytecodewriter.cpp:185
namespace f4m_141a1df30 {
extern void hks_BytecodeWriter_dumpBlock(uint64_t, uint64_t, uint64_t);

void hks_BytecodeWriter_writeAlignmentBytes(int64_t argument1)
{
  hks_BytecodeWriter_dumpBlock((uint64_t)(argument1), (uint64_t)("_______"), (uint64_t)((*(int64_t *)(argument1 + 0x40) + 3U & 0xfffffffffffffffc) -
                *(int64_t *)(argument1 + 0x40)));
  return;
}
}   // namespace f4m_141a1df30

// @f4 0x141a1e1f0
// hkbInternal::hks::HeapAssertions::HeapAssertions   heapassertions.cpp:17
namespace f4m_141a1e200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hks_HeapAssertions_run(Object*, void*);

void* hks_HeapAssertions_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    hks_HeapAssertions_run(apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_141a1e200

// @f4 0x141a1e5a0
// hkbInternal::hks::HksCharacterBuffer::HksCharacterBuffer   hksbuffer.cpp:21
namespace f4m_141a1e5b0 {
struct Range_141a1e5b0 {
    void* begin;      
    void* current;    
    void* end;        
    void* unk18;      
};

void* hkbInternal_hks_getMemoryNoHeader(void* begin, void* end, uint32_t size);

Range_141a1e5b0* hks_HksCharacterBuffer_ctor(Range_141a1e5b0* self, void* begin, void* end)
{
    self->begin = begin;
    self->unk18 = 0;
    self->end = end;
    self->current = hkbInternal_hks_getMemoryNoHeader(begin, end, 0xd);
    return self;
}
}   // namespace f4m_141a1e5b0

// @f4 0x141a1e5f0
// hkbInternal::hks::HksCharacterBuffer::~HksCharacterBuffer   hksbuffer.cpp:27
namespace f4m_141a1e600 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hks_MemoryManager_release(void*, void*, void*, int);

int hks_HksCharacterBuffer_dtor(Object* apArg1)
{
    hks_MemoryManager_release(apArg1->m0->m10, apArg1->m8, apArg1->m10, 0xd);
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_141a1e600

// @f4 0x141a1e630
// hkbInternal::hks::HksCharacterBuffer::reset   hksbuffer.cpp:34
namespace f4m_141a1e640 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void hks_HksCharacterBuffer_reset(Object* apArg1)
{
    apArg1->m18 = 0;
}
}   // namespace f4m_141a1e640

// @f4 0x141a1e6f0
// hkbInternal::hks::HksCharacterBuffer::pop   hksbuffer.cpp:60
namespace f4m_141a1e700 {
namespace hkbInternal {
namespace hks {

class HksCharacterBuffer {
public:
    void getDataLen() const;
private:
    void* m_state;                      // 0x00
    char* m_buffer;                     // 0x08
    unsigned __int64 m_bufferSize;      // 0x10
    mutable unsigned __int64 m_dataLen; // 0x18
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a1e700
void hkbInternal::hks::HksCharacterBuffer::getDataLen() const
{
    --m_dataLen;
}
}   // namespace f4m_141a1e700

// @f4 0x141a1e700
// hkbInternal::hks::HksCharacterBuffer::getBuffer   hksbuffer.cpp:66
namespace f4m_141a1e710 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hks_HksCharacterBuffer_getBuffer();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hks_HksCharacterBuffer_getBuffer()
{
    return form;
}
}   // namespace f4m_141a1e710

// @f4 0x141a1e710
// hkbInternal::hks::HksCharacterBuffer::getDataLen   hksbuffer.cpp:71
namespace f4m_141a1e720 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hks_HksCharacterBuffer_getDataLen();
};

void* Unk142596440::hks_HksCharacterBuffer_getDataLen() {
    return unk18;
}
}   // namespace f4m_141a1e720

// @f4 0x141a1e720
// hkbInternal::hks::HksCharacterBuffer::setDataLen   hksbuffer.cpp:76
namespace f4m_141a1e730 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void hks_HksCharacterBuffer_setDataLen(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::hks_HksCharacterBuffer_setDataLen(void* object) {
    unk18 = object;
}
}   // namespace f4m_141a1e730

// @f4 0x141a1e730
// hkbInternal::hks::HksCharacterBuffer::replaceChar   hksbuffer.cpp:82
namespace f4m_141a1e740 {
struct ByteBuffer_141a1e740 {
    uint64_t unk00;
    uint8_t* data;
    uint64_t unk10;
    uint64_t size;
};

void hks_HksCharacterBuffer_replaceChar(ByteBuffer_141a1e740* buffer, uint8_t from, uint8_t to)
{
    uint64_t i = 0;
    if (buffer->size > 0) {
        do {
            if (buffer->data[i] == from)
                buffer->data[i] = to;
            ++i;
        } while (i < buffer->size);
    }
}
}   // namespace f4m_141a1e740

// @f4 0x141a1e7b0
// hkbInternal::hks::CompilerReader::getNext   compilerreader.cpp:60
namespace f4m_141a1e7c0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
class CompilerReader {
public:
    enum StreamState { kNone };
    char getNext();
protected:
    void advance();
public:
    lua_State* m_state;          // 00
    void* m_reader;              // 08
    void* m_userData;            // 10
    size_t m_bytesRemaining;     // 18
    const char* m_bufferPos;     // 20
    StreamState m_streamState;   // 28
    char m_currentByte;          // 2c
    char m_lastByte;             // 2d
};
}}

// src: PC_PDB_2019 0x141a1e7c0
char hkbInternal::hks::CompilerReader::getNext() {
    ++m_bufferPos;
    --m_bytesRemaining;
    char c = m_currentByte;
    if (m_bytesRemaining == 0) {
        advance();
    } else {
        m_lastByte = c;
        m_currentByte = *m_bufferPos;
    }
    return c;
}
}   // namespace f4m_141a1e7c0

// @f4 0x141a1e7f0
// hkbInternal::hks::CompilerReader::skipNext   compilerreader.cpp:80
namespace f4m_141a1e800 {
struct Reader_141a1e860;

struct Reader_141a1e800
{
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t remaining;   
    uint64_t cursor;      
    uint32_t unk28;       
    uint8_t current;      
    uint8_t previous;     
};
void hks_CompilerReader_advance(Reader_141a1e860*);

void hks_CompilerReader_skipNext(Reader_141a1e800* reader)
{
    ++reader->cursor;
    if (--reader->remaining == 0)
    {
        hks_CompilerReader_advance(reinterpret_cast<Reader_141a1e860*>(reader));
    }
    else
    {
        reader->previous = reader->current;
        reader->current = *(uint8_t*)reader->cursor;
    }
}
}   // namespace f4m_141a1e800

// @f4 0x141a1e820
// hkbInternal::hks::CompilerReader::peekNext   compilerreader.cpp:96
namespace f4m_141a1e830 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};


int hks_CompilerReader_peekNext(Object* apArg1)
{
    return apArg1->m20->m0;
}
}   // namespace f4m_141a1e830

// @f4 0x141a1e830
// hkbInternal::hks::CompilerReader::hasMore   compilerreader.cpp:102
namespace f4m_141a1e840 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool hks_CompilerReader_hasMore(Object* apArg1)
{
    return (apArg1->m28 == 0);
}
}   // namespace f4m_141a1e840

// @f4 0x141a1e840
// hkbInternal::hks::CompilerReader::peekLast   compilerreader.cpp:107
namespace f4m_141a1e850 {
// src: PC_PDB_2019 0x141a1e850
namespace hkbInternal {
namespace hks {
class CompilerReader {
public:
    char peekLast() const;
};
}
}

char hkbInternal::hks::CompilerReader::peekLast() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x2d);
}
}   // namespace f4m_141a1e850

// @f4 0x141a1e850
// hkbInternal::hks::CompilerReader::advance   compilerreader.cpp:35
namespace f4m_141a1e860 {
struct Reader_141a1e860
{
    void* context;                  
    void* (*read)(void* context, void* arg, void** out);  
    void* unk10;
    void* data;                     
    void* cursor;                   
    uint32_t unk28;
    uint8_t state2c;                
    uint8_t prevState2d;            
};

void hks_CompilerReader_advance(Reader_141a1e860* reader)
{
    void* out;
    void* result = reader->read(reader->context, reader->unk10, &out);

    if (result != 0 && out != 0)
    {
        reader->data = out;
        uint8_t oldState = reader->state2c;
        reader->cursor = result;
        reader->prevState2d = oldState;
        reader->state2c = *(uint8_t*)result;
    }
    else
    {
        uint8_t oldState = reader->state2c;
        reader->unk28 = 1;
        reader->data = 0;
        reader->prevState2d = oldState;
        reader->state2c = 0;
    }
}
}   // namespace f4m_141a1e860

// @f4 0x141a1ecf0
// hkbInternal::hks::CompilerLexer::getSourceName   compilerlexer.cpp:1010
namespace f4m_141a1ed00 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void* hks_CompilerLexer_getSourceName(Object* apArg1)
{
    return apArg1->m80;
}
}   // namespace f4m_141a1ed00

// @f4 0x141a1ed00
// hkbInternal::hks::CompilerLexer::getLineNumber   compilerlexer.cpp:1015
namespace f4m_141a1ed10 {
// src: PC_PDB_2019 0x141a1ed10  unsigned int hkbInternal::hks::CompilerLexer::getLineNumber() const
struct hks_CompilerLexer_getLineNumber
{
    uint8_t pad0[0x58];   // 0x00
    int value;                // 0x58
    int get() const;
};

int hks_CompilerLexer_getLineNumber::get() const
{
    return value;
}
}   // namespace f4m_141a1ed10

// @f4 0x141a1ed10
// hkbInternal::hks::CompilerLexer::getCurrentTokBuffer   compilerlexer.cpp:1020
namespace f4m_141a1ed20 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* hks_CompilerLexer_getCurrentTokBuffer(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_141a1ed20

// @f4 0x141a1ed20
// hkbInternal::hks::CompilerLexer::signalError   compilerlexer.cpp:332
namespace f4m_141a1ed30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    Object2* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hks_CompilerLexer_signalError(Object* apArg1)
{
    apArg1->m88->vf1();
}
}   // namespace f4m_141a1ed30

// @f4 0x141a1ee20
// hkbInternal::hks::CompilerLexer::setTextMode   compilerlexer.cpp:1025
namespace f4m_141a1ee30 {
namespace hkbInternal {
struct lua_State;
namespace hks {

struct CompilerStateInterface;

struct CompilerTokens {
};

struct HksCharacterBuffer {
    unsigned __int64 m0;
    unsigned __int64 m1;
    unsigned __int64 m2;
    unsigned __int64 m3;
};

struct CompilerReader {
    unsigned __int64 m0;
    unsigned __int64 m1;
    unsigned __int64 m2;
    unsigned __int64 m3;
    unsigned __int64 m4;
    unsigned __int64 m5;
};

struct CompilerToken {
    unsigned __int64 m0;
    unsigned __int64 m1;
};

class CompilerLexer : public CompilerTokens {
public:
    enum TextModes {
        TEXT_MODE_NORMAL = 0,
        TEXT_MODE_LUA = 1
    };

    void setTextMode(TextModes textMode);

private:
    lua_State* m_state;                       // 0
    HksCharacterBuffer m_currentBuffer;       // 8
    CompilerReader m_reader;                  // 40
    unsigned int m_lineNumber;                // 88
    unsigned int m_lastLineNumber;            // 92
    CompilerToken m_curToken;                 // 96
    CompilerToken m_nextToken;                // 112
    const char* m_sourceName;                 // 128
    CompilerStateInterface* m_compilerState;  // 136
    char m_localeDecPoint;                    // 144
    TextModes m_textMode;                     // 148
};

// src: PC_PDB_2019 0x141a1ee30
void CompilerLexer::setTextMode(TextModes textMode) {
    m_textMode = textMode;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1ee30

// @f4 0x141a1fd40
// hkbInternal::hks::CompilerLexer::isNewline   compilerlexer.cpp:425
namespace f4m_141a1fd50 {
int hks_CompilerLexer_isNewline(unsigned char apArg1)
{
    if (apArg1 != 0xd)
    {
        if (apArg1 != 0xa)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141a1fd50

// @f4 0x141a1fd60
// hkbInternal::hks::CompilerLexer::bufferLiteralType   compilerlexer.cpp:353
namespace f4m_141a1fd70 {
extern int (*imp_tolower)(int);

struct Object2_141a1fd70 {
    uint64_t unk00;                    
};

struct Object_141a1fd70 {
    uint64_t unk00;                    
    Object2_141a1fd70 text;        
};

const char* hks_HksCharacterBuffer_getBuffer(const Object2_141a1fd70* text);
uint64_t hks_HksCharacterBuffer_getDataLen(const Object2_141a1fd70* text);

int hks_CompilerLexer_bufferLiteralType(const Object_141a1fd70* object)
{
    const Object2_141a1fd70* text = &object->text;
    const char* data = hks_HksCharacterBuffer_getBuffer(text);
    uint64_t length = hks_HksCharacterBuffer_getDataLen(text);

    if (length >= 6) {
        if (data[0] == '0') {
            if (imp_tolower(data[1] != 'x') == 0) {
                if (imp_tolower(data[length - 3]) == 'h') {
                    if (imp_tolower(data[length - 2]) == 'i')
                        return 0x400020;
                    return imp_tolower(data[length - 2]) == 'l' ? 0x400021 : 0x40001f;
                }
            }
        }
    }
    return 0x40001f;
}
}   // namespace f4m_141a1fd70

// @f4 0x141a1ff50
// hkbInternal::hks::Parser::Parser   compilerparser.cpp:41
namespace f4m_141a1ff60 {
int64_t hks_Parser_ctor(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  *(uint64_t *)(argument1 + 8) = argument2;
  *(uint64_t *)(argument1 + 0x18) = argument3;
  *(uint64_t *)(argument1 + 0x10) = argument5;
  *(uint64_t *)(argument1 + 0x20) = argument4;
  *(uint32_t *)(argument1 + 0x28) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  return argument1;
}
}   // namespace f4m_141a1ff60

// @f4 0x141a1ff80
// hkbInternal::hks::Parser::~Parser   compilerparser.cpp:45
namespace f4m_141a1ff90 {
struct Obj_141a1ff90
{
    void hks_Parser_dtor();
};

void Obj_141a1ff90::hks_Parser_dtor()
{
}
}   // namespace f4m_141a1ff90

// @f4 0x141a20020
// hkbInternal::hks::Parser::signalError   compilerparser.cpp:49
namespace f4m_141a20030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hks_Parser_signalError(Object* apArg1)
{
    apArg1->m10->vf1();
}
}   // namespace f4m_141a20030

// @f4 0x141a200b0
// hkbInternal::hks::Parser::parseConditional   compilerparser.cpp:119
namespace f4m_141a200c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
};

void hks_Parser_parseExpression(void*);

void hks_Parser_parseConditional(Object* apArg1)
{
    apArg1->m20->vf133();
    hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf134();
}
}   // namespace f4m_141a200c0

// @f4 0x141a200f0
// hkbInternal::hks::Parser::parseBlock   compilerparser.cpp:127
namespace f4m_141a20100 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int);
    virtual void vf4();
};

void hks_Parser_parseChunk(void*);

void hks_Parser_parseBlock(Object* apArg1)
{
    apArg1->m20->vf3(0);
    hks_Parser_parseChunk(apArg1);
    apArg1->m20->vf4();
}
}   // namespace f4m_141a20100

// @f4 0x141a20130
// hkbInternal::hks::Parser::parseIfTestThen   compilerparser.cpp:136
namespace f4m_141a20140 {
struct Node_141a20140
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Context_141a20140
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Node_141a20140* node;
};

void hks_CompilerLexer_readToken(void* self);
void hks_Parser_parseConditional(void* self);
void hks_Parser_checkExpectedToken(void* self, int flags);
void hks_Parser_parseBlock(void* self);

void hks_Parser_parseIfTestThen(Context_141a20140* self)
{
    self->node->unk28();
    hks_CompilerLexer_readToken(self->unk18);
    hks_Parser_parseConditional(self);
    hks_Parser_checkExpectedToken(self, 0x400012);
    self->node->unk30();
    hks_Parser_parseBlock(self);
    self->node->unk38();
}
}   // namespace f4m_141a20140

// @f4 0x141a20190
// hkbInternal::hks::Parser::parseIf   compilerparser.cpp:149
namespace f4m_141a201a0 {
namespace hkbInternal { namespace hks {

struct CompilerToken { uint32_t type; };

class CompilerLexer
{
public:
    void readToken();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
};

class CompilerStateInterface;
class lua_State;

class Parser
{
public:
protected:
    void parseIf(unsigned int firstLine);
    void parseBlock();
    void parseIfTestThen();
    void checkExectedClosing(int a, int b, unsigned int line);
    void* m_pad; lua_State* m_state_;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
};

} }

hkbInternal::hks::CompilerToken* hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

// src: PC_PDB_2019 0x141a201a0
void hkbInternal::hks::Parser::parseIf(unsigned int firstLine)
{
    m_acceptor->v8();
    parseIfTestThen();
    while (hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400005)
    {
        m_acceptor->v9();
        parseIfTestThen();
    }
    if (hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400004)
    {
        m_acceptor->v10();
        m_lexer->readToken();
        parseBlock();
        m_acceptor->v11();
    }
    else
    {
        m_acceptor->v12();
    }
    checkExectedClosing(0x40000a, 0x400006, firstLine);
}
}   // namespace f4m_141a201a0

// @f4 0x141a20250
// hkbInternal::hks::Parser::parseWhile   compilerparser.cpp:175
namespace f4m_141a20260 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(int);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};

void hks_CompilerLexer_readToken(void*);
void hks_Parser_parseConditional(void*);
void hks_Parser_parseBlock(void*);
void hks_Parser_checkExpectedToken(void*, int);
void hks_Parser_checkExectedClosing(void*, int, int, int);

void hks_Parser_parseWhile(Object* apArg1, int apArg2)
{
    apArg1->m20->vf13(apArg2);
    hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf15();
    hks_Parser_parseConditional(apArg1);
    apArg1->m20->vf16();
    apArg1->m20->vf17();
    hks_Parser_checkExpectedToken(apArg1, 0x400003);
    hks_Parser_parseBlock(apArg1);
    apArg1->m20->vf18();
    hks_Parser_checkExectedClosing(apArg1, 0x400015, 0x400015 - 0xf, apArg2);
    apArg1->m20->vf14();
}
}   // namespace f4m_141a20260

// @f4 0x141a202f0
// hkbInternal::hks::Parser::parseForBody   compilerparser.cpp:191
namespace f4m_141a20300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};

void hks_Parser_parseBlock(void*);
void hks_Parser_checkExpectedToken(void*, int);

void hks_Parser_parseForBody(Object* apArg1)
{
    apArg1->m20->vf21();
    hks_Parser_checkExpectedToken(apArg1, 0x400003);
    apArg1->m20->vf22();
    hks_Parser_parseBlock(apArg1);
    apArg1->m20->vf23();
}
}   // namespace f4m_141a20300

// @f4 0x141a20750
// hkbInternal::hks::Parser::parseRepeat   compilerparser.cpp:347
namespace f4m_141a20760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41(int);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
};

void hks_CompilerLexer_readToken(void*);
void hks_Parser_parseChunk(void*);
void hks_Parser_parseConditional(void*);
void hks_Parser_checkExectedClosing(void*, int, int, int);

void hks_Parser_parseRepeat(Object* apArg1, int apArg2)
{
    apArg1->m20->vf41(apArg2);
    hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf43();
    hks_Parser_parseChunk(apArg1);
    apArg1->m20->vf44();
    hks_Parser_checkExectedClosing(apArg1, 0x400010, 0x400010 + 4, apArg2);
    apArg1->m20->vf45();
    hks_Parser_parseConditional(apArg1);
    apArg1->m20->vf46();
    apArg1->m20->vf42();
}
}   // namespace f4m_141a20760

// @f4 0x141a20b50
// hkbInternal::hks::Parser::parseFunction   compilerparser.cpp:488
namespace f4m_141a20b60 {
struct Vtbl_141a20b60
{
    uint8_t unk00[0x178];
    void (*slot178)(void* self);
    void (*slot180)(void* self, int value);
    uint8_t unk188[0x140];
    void (*slot2c8)(void* self);
};

struct Sub_141a20b60
{
    Vtbl_141a20b60* vtbl;
};

struct Object_141a20b60
{
    uint8_t unk00[0x18];
    void* unk18;
    Sub_141a20b60* unk20;
};

void hks_CompilerLexer_readToken(void* obj);
int hks_Parser_parseFunctionName(Object_141a20b60* self);
void hks_Parser_parseFunctionBody(Object_141a20b60* self, int a, int b);

void hks_Parser_parseFunction(Object_141a20b60* self, int value)
{
    Sub_141a20b60* sub = self->unk20;
    sub->vtbl->slot178(sub);

    hks_CompilerLexer_readToken(self->unk18);
    int result = hks_Parser_parseFunctionName(self);

    Sub_141a20b60* sub2 = self->unk20;
    sub2->vtbl->slot2c8(sub2);

    hks_Parser_parseFunctionBody(self, result, value);

    Sub_141a20b60* sub3 = self->unk20;
    sub3->vtbl->slot180(sub3, value);
}
}   // namespace f4m_141a20b60

// @f4 0x141a20bd0
// hkbInternal::hks::Parser::parseLocalFunction   compilerparser.cpp:502
namespace f4m_141a20be0 {
namespace hkbInternal
{
namespace hks
{

struct CompilerLexer;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t unknown00[0x18];
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    uint8_t unknown28[0x10];

    void parseLocalFunction();
    void checkCurrentToken(int token);
    void parseFunctionBody(int flags, unsigned int line);
};

}
}

namespace hkbInternal
{
namespace hks
{

struct CompilerParseAcceptorVTable
{
    uint8_t pad00[0x1e0];
    void (*unk1e0)(CompilerParseAcceptor* acceptor);
    void (*unk1e8)(CompilerParseAcceptor* acceptor, void* value);
    void (*unk1f0)(CompilerParseAcceptor* acceptor);
};

struct CompilerParseAcceptor
{
    CompilerParseAcceptorVTable* vtable;
};

struct CompilerToken
{
    uint8_t pad00[8];
    void* value;
};

void hks_CompilerLexer_readToken(CompilerLexer* lexer);
unsigned int hks_CompilerLexer_getLineNumber(const CompilerLexer* lexer);
CompilerToken* hks_CompilerLexer_getCurrentToken(CompilerLexer* lexer);
void hks_Parser_checkCurrentToken(Parser* parser, int token);
void hks_Parser_parseFunctionBody(Parser* parser, int flags, unsigned int line);

// src: PC_PDB_2019 0x141a20be0
void Parser::parseLocalFunction()
{
    hks_CompilerLexer_readToken(m_lexer);
    hks_Parser_checkCurrentToken(this, 0x400022);

    CompilerParseAcceptor* acceptor = m_acceptor;
    CompilerParseAcceptorVTable* vtable = acceptor->vtable;
    vtable->unk1e0(acceptor);

    CompilerParseAcceptor* acceptor2 = m_acceptor;
    CompilerParseAcceptorVTable* vtable2 = acceptor2->vtable;
    CompilerToken* token = hks_CompilerLexer_getCurrentToken(m_lexer);
    vtable2->unk1e8(acceptor2, token->value);

    hks_CompilerLexer_readToken(m_lexer);
    unsigned int line = hks_CompilerLexer_getLineNumber(m_lexer);
    hks_Parser_parseFunctionBody(this, 0, line);

    CompilerParseAcceptor* acceptor3 = m_acceptor;
    CompilerParseAcceptorVTable* vtable3 = acceptor3->vtable;
    vtable3->unk1f0(acceptor3);
}

}
}
}   // namespace f4m_141a20be0

// @f4 0x141a20e30
// hkbInternal::hks::Parser::parseBreak   compilerparser.cpp:584
namespace f4m_141a20e40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void hks_Parser_parseBreak(Object* apArg1)
{
    apArg1->m20->vf72();
}
}   // namespace f4m_141a20e40

// @f4 0x141a20e50
// hkbInternal::hks::Parser::parseStructConstructor   compilerparser.cpp:724
namespace f4m_141a20e60 {
struct Self_141a21180;

struct Vtbl_141a20e60
{
    uint8_t unk00[0x480];
    void (*unk480)(void* self, void* arg);
    void (*unk488)(void* self);
};

struct Object_141a20e60
{
    Vtbl_141a20e60* vtbl;
};

struct Owner_141a20e60
{
    uint8_t unk00[0x18];
    void* unk18;
    Object_141a20e60* unk20;
};

void hks_CompilerLexer_readToken(void* p);
void hks_Parser_checkCurrentToken(Self_141a21180*,int);
void* hks_CompilerLexer_getCurrentToken(void* p);
void hks_Parser_parseConstructor(Owner_141a20e60* self);

void hks_Parser_parseStructConstructor(Owner_141a20e60* self)
{
    hks_CompilerLexer_readToken(self->unk18);
    hks_Parser_checkCurrentToken((Self_141a21180*)self, 0x400022);

    Object_141a20e60* obj = self->unk20;
    Vtbl_141a20e60* vtbl = obj->vtbl;
    void* arg = *(void**)((uint8_t*)hks_CompilerLexer_getCurrentToken(self->unk18) + 8);
    vtbl->unk480(obj, arg);

    hks_CompilerLexer_readToken(self->unk18);
    hks_Parser_parseConstructor(self);

    Object_141a20e60* obj2 = self->unk20;
    Vtbl_141a20e60* vtbl2 = obj2->vtbl;
    vtbl2->unk488(obj2);
}
}   // namespace f4m_141a20e60

// @f4 0x141a210b0
// hkbInternal::hks::Parser::parsePrefixExpression   compilerparser.cpp:643
namespace f4m_141a210c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75(void*);
};

void hks_CompilerLexer_readToken(void*);
Object2* hks_CompilerLexer_getCurrentToken(void*);
int hks_CompilerLexer_getLineNumber(void*, Object2*);
void hks_Parser_signalError(void*, const char*);
void hks_Parser_parseExpression(void*);
void hks_Parser_checkExectedClosing(void*, int, int, int);

void hks_Parser_parsePrefixExpression(Object* apArg1)
{
    Object2* result = (Object2*)hks_CompilerLexer_getCurrentToken(apArg1->m18);
    if (result->m0 != 0x28)
    {
        if (result->m0 != 0x400022)
        {
            hks_Parser_signalError(apArg1, "unexpected symbol");
            return;
        }
        apArg1->m20->vf75(result->m8);
        hks_CompilerLexer_readToken(apArg1->m18);
        return;
    }
    int result3 = hks_CompilerLexer_getLineNumber(apArg1->m18, result);
    hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf73();
    hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf74();
    hks_Parser_checkExectedClosing(apArg1, 0x28, 0x28 + 1, result3);
}
}   // namespace f4m_141a210c0

// @f4 0x141a21170
// hkbInternal::hks::Parser::parseField   compilerparser.cpp:673
namespace f4m_141a21180 {
struct Vtbl_141a21180
{
    uint8_t unk00[0x260];
    void (*unk260)(void* self);
    void (*unk268)(void* self, void* arg);
};

struct Self_141a21180
{
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

void hks_CompilerLexer_readToken(void* p);
void* hks_CompilerLexer_getCurrentToken(void* p);
void hks_Parser_checkCurrentToken(Self_141a21180* self, int flags);

void hks_Parser_parseField(Self_141a21180* self)
{
    void* handle = self->unk20;
    (*(Vtbl_141a21180**)handle)->unk260(handle);

    hks_CompilerLexer_readToken(self->unk18);

    hks_Parser_checkCurrentToken(self, 0x400022);

    void* handle2 = self->unk20;
    Vtbl_141a21180* vtbl = *(Vtbl_141a21180**)handle2;
    void* result = hks_CompilerLexer_getCurrentToken(self->unk18);
    vtbl->unk268(handle2, *(void**)((uint8_t*)result + 8));

    hks_CompilerLexer_readToken(self->unk18);
}
}   // namespace f4m_141a21180

// @f4 0x141a211e0
// hkbInternal::hks::Parser::parseIndex   compilerparser.cpp:684
namespace f4m_141a211f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
    Object2* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
};

extern "C" int hks_CompilerLexer_getLineNumber(void*);
extern "C" void hks_CompilerLexer_readToken(void*);
extern "C" void hks_Parser_parseExpression(void*);
extern "C" void hks_Parser_checkExectedClosing(void*, int, int, int);

void hks_Parser_parseIndex(Object* apArg1)
{
    Object* __restrict parser = apArg1;
    unsigned int lineNumber = hks_CompilerLexer_getLineNumber((&parser->m18)[0]);
    hks_CompilerLexer_readToken(parser->m18);
    parser->m20->vf78();
    hks_Parser_parseExpression(parser);
    parser->m20->vf79();
    hks_Parser_checkExectedClosing(parser, 0x5b, 0x5d, lineNumber);
}
}   // namespace f4m_141a211f0

// @f4 0x141a21680
// hkbInternal::hks::Parser::parseListField   compilerparser.cpp:696
namespace f4m_141a21690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
};

void hks_Parser_parseExpression(void*);

void hks_Parser_parseListField(Object* apArg1)
{
    apArg1->m20->vf93();
    hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf94();
}
}   // namespace f4m_141a21690

// @f4 0x141a219c0
// hkbInternal::hks::Parser::resolveUnOperator   compilerparser.cpp:1023
namespace f4m_141a219d0 {
int hks_Parser_resolveUnOperator(void* unused, const int* value)
{
    int code = *value;
    switch (code)
    {
    case 0x23:
        return 2;
    case 0x2d:
        return 0;
    case 0x40000e:
        return 1;
    default:
        return 3;
    }
}
}   // namespace f4m_141a219d0

// @f4 0x141a21c70
// hkbInternal::hks::Parser::parseExpression   compilerparser.cpp:1096
namespace f4m_141a21c80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
};

void hks_Parser_parseSubexpression(void*, int);

void hks_Parser_parseExpression(Object* apArg1)
{
    apArg1->m20->vf99();
    hks_Parser_parseSubexpression(apArg1, 0);
    apArg1->m20->vf100();
}
}   // namespace f4m_141a21c80

// @f4 0x141a21cb0
// hkbInternal::hks::Parser::parseSingleExpression   compilerparser.cpp:1104
namespace f4m_141a21cc0 {
// addr: 0x141a21cc0
// src: reasoned name

struct Task_141a21cc0 {
    char pad00[0x20];
    void* object;
};

struct Vtable_141a21cc0 {
    char pad00[0x368];
    void (*fn368)(void* self);
    void (*fn370)(void* self);
};

extern void hks_Parser_parseExpression(void* self);

void hks_Parser_parseSingleExpression(Task_141a21cc0* task)
{
    void* object = task->object;
    Vtable_141a21cc0* vt = *(Vtable_141a21cc0**)object;
    vt->fn368(object);
    hks_Parser_parseExpression(task);
    object = task->object;
    vt = *(Vtable_141a21cc0**)object;
    vt->fn370(object);
}
}   // namespace f4m_141a21cc0

// @f4 0x141a21ff0
// hkbInternal::hks::Parser::checkExpectedToken   compilerparser.cpp:73
namespace f4m_141a22000 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hks_CompilerLexer_readToken(void*);
void hks_Parser_checkCurrentToken(void*);

void hks_Parser_checkExpectedToken(Object* apArg1)
{
    hks_Parser_checkCurrentToken(apArg1);
    hks_CompilerLexer_readToken(apArg1->m18);
}
}   // namespace f4m_141a22000

// @f4 0x141a22020
// hkbInternal::hks::Parser::checkCurrentToken   compilerparser.cpp:79
namespace f4m_141a22030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

Object2* hks_CompilerLexer_getCurrentToken(void*, int);
void hks_Parser_signalTokenExpectedError(void*, int);

void hks_Parser_checkCurrentToken(Object* apArg1, int apArg2)
{
    if ((hks_CompilerLexer_getCurrentToken(apArg1->m18, apArg2))->m0 != apArg2)
    {
        hks_Parser_signalTokenExpectedError(apArg1, apArg2);
    }
}
}   // namespace f4m_141a22030

// @f4 0x141a22150
// hkbInternal::hks::Parser::skipOptionalToken   compilerparser.cpp:65
namespace f4m_141a22160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

void hks_CompilerLexer_readToken(void*);
Object2* hks_CompilerLexer_getCurrentToken(void*, int);

void hks_Parser_skipOptionalToken(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    if ((hks_CompilerLexer_getCurrentToken(apArg1->m18, apArg2))->m0 == apArg2)
    {
        hks_CompilerLexer_readToken(value);
    }
}
}   // namespace f4m_141a22160

// @f4 0x141a22190
// hkbInternal::hks::Parser::enterLevel   compilerparser.cpp:1255
namespace f4m_141a221a0 {
void hks_Parser_signalError(void* context, const char* message);

struct SyntaxLevel_141a221a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t level;
};

void hks_Parser_enterLevel(SyntaxLevel_141a221a0* context)
{
    if (context->level > 0x7f)
        hks_Parser_signalError(context, "chunk has too many syntax levels");
    context->level++;
}
}   // namespace f4m_141a221a0

// @f4 0x141a221d0
// hkbInternal::hks::Parser::leaveLevel   compilerparser.cpp:1264
namespace f4m_141a221e0 {
// src: PC_PDB_2019 0x141a221e0  void hkbInternal::hks::Parser::leaveLevel()
struct hks_Parser_leaveLevel
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hks_Parser_leaveLevel::dec()
{
    --value;
}
}   // namespace f4m_141a221e0

// @f4 0x141a226b0
// hkbInternal::hks::CodeGenerator::onEnterBlock   compilersdcodegenerator.cpp:3146
namespace f4m_141a226c0 {
void hks_CodeGenerator_enterBlock();

void hks_CodeGenerator_onEnterBlock(void)
{
    hks_CodeGenerator_enterBlock();
    return;
}
}   // namespace f4m_141a226c0

// @f4 0x141a226c0
// hkbInternal::hks::CodeGenerator::onLeaveBlock   compilersdcodegenerator.cpp:3151
namespace f4m_141a226d0 {
void hks_CodeGenerator_leaveBlock();

void hks_CodeGenerator_onLeaveBlock(void)
{
    hks_CodeGenerator_leaveBlock();
    return;
}
}   // namespace f4m_141a226d0

// @f4 0x141a226d0
// hkbInternal::hks::CodeGenerator::onIfBranch   compilersdcodegenerator.cpp:1589
namespace f4m_141a226e0 {
struct Obj_141a226e0
{
    void hks_CodeGenerator_onIfBranch();
};

void Obj_141a226e0::hks_CodeGenerator_onIfBranch()
{
}
}   // namespace f4m_141a226e0

// @f4 0x141a22720
// hkbInternal::hks::CodeGenerator::onIfThenEnd   compilersdcodegenerator.cpp:1600
namespace f4m_141a22730 {
struct Obj_141a22730
{
    void hks_CodeGenerator_onIfThenEnd();
};

void Obj_141a22730::hks_CodeGenerator_onIfThenEnd()
{
}
}   // namespace f4m_141a22730

// @f4 0x141a22900
// hkbInternal::hks::CodeGenerator::onWhileStart   compilersdcodegenerator.cpp:1549
namespace f4m_141a22910 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

Object* hks_CodeGenerator_getTopFun();
Object2* hks_HksDynamicVector_increment_2(void*);

Object2* hks_CodeGenerator_onWhileStart()
{
    Object* result = hks_CodeGenerator_getTopFun();
    Object2* result2 = hks_HksDynamicVector_increment_2(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 1;
        result2->m14 = 0xffffffff;
    }
    return result2;
}
}   // namespace f4m_141a22910

// @f4 0x141a229f0
// hkbInternal::hks::CodeGenerator::onWhileConditionEnd   compilersdcodegenerator.cpp:1560
namespace f4m_141a22a00 {
void hks_CodeGenerator_enterBlock(void*, int);

void hks_CodeGenerator_onWhileConditionEnd(void* apArg1)
{
    hks_CodeGenerator_enterBlock(apArg1, 1);
}
}   // namespace f4m_141a22a00

// @f4 0x141a22a00
// hkbInternal::hks::CodeGenerator::onWhileBodyStart   compilersdcodegenerator.cpp:1565
namespace f4m_141a22a10 {
struct Obj_141a22a10
{
    void hks_CodeGenerator_onWhileBodyStart();
};

void Obj_141a22a10::hks_CodeGenerator_onWhileBodyStart()
{
}
}   // namespace f4m_141a22a10

// @f4 0x141a22a70
// hkbInternal::hks::CodeGenerator::onForStart   compilersdcodegenerator.cpp:1377
namespace f4m_141a22a80 {
void hks_CodeGenerator_enterBlock(void*, int);

void hks_CodeGenerator_onForStart(void* apArg1)
{
    hks_CodeGenerator_enterBlock(apArg1, 1);
}
}   // namespace f4m_141a22a80

// @f4 0x141a22a80
// hkbInternal::hks::CodeGenerator::onForEnd   compilersdcodegenerator.cpp:1382
namespace f4m_141a22a90 {
void hks_CodeGenerator_leaveBlock();

void hks_CodeGenerator_onForEnd(void)
{
    hks_CodeGenerator_leaveBlock();
    return;
}
}   // namespace f4m_141a22a90

// @f4 0x141a22a90
// hkbInternal::hks::CodeGenerator::onForBody   compilersdcodegenerator.cpp:1495
namespace f4m_141a22aa0 {
void hks_CodeGenerator_updateBlockVars(void*, int);

void hks_CodeGenerator_onForBody(void* apArg1)
{
    hks_CodeGenerator_updateBlockVars(apArg1, 3);
}
}   // namespace f4m_141a22aa0

// @f4 0x141a22d70
// hkbInternal::hks::CodeGenerator::onForNumericEnd   compilersdcodegenerator.cpp:1490
namespace f4m_141a22d80 {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hks_CodeGenerator_getTopFun();
void hks_HksDynamicVector_decrement(void*);

void hks_CodeGenerator_onForNumericEnd()
{
    hks_HksDynamicVector_decrement(&hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace f4m_141a22d80

// @f4 0x141a22d90
// hkbInternal::hks::CodeGenerator::onForNumericIterator   compilersdcodegenerator.cpp:1448
namespace f4m_141a22da0 {
void hks_CodeGenerator_createLocalVariable(void* owner, void* arg2, int arg3, int arg4, void* arg5);

void hks_CodeGenerator_onForNumericIterator(void* owner, void* arg2)
{
    hks_CodeGenerator_createLocalVariable(owner, arg2, 3, -1, 0);
}
}   // namespace f4m_141a22da0

// @f4 0x141a22dc0
// hkbInternal::hks::CodeGenerator::onForNumericInitValueStart   compilersdcodegenerator.cpp:1453
namespace f4m_141a22dd0 {
struct Obj_141a22dd0
{
    void hks_CodeGenerator_onForNumericInitValueStart();
};

void Obj_141a22dd0::hks_CodeGenerator_onForNumericInitValueStart()
{
}
}   // namespace f4m_141a22dd0

// @f4 0x141a22dd0
// hkbInternal::hks::CodeGenerator::onForNumericInitValueEnd   compilersdcodegenerator.cpp:1458
namespace f4m_141a22de0 {
struct Obj_141a22de0
{
    void hks_CodeGenerator_onForNumericInitValueEnd();
};

void Obj_141a22de0::hks_CodeGenerator_onForNumericInitValueEnd()
{
}
}   // namespace f4m_141a22de0

// @f4 0x141a22de0
// hkbInternal::hks::CodeGenerator::onForNumericLimitValueStart   compilersdcodegenerator.cpp:1463
namespace f4m_141a22df0 {
struct Obj_141a22df0
{
    void hks_CodeGenerator_onForNumericLimitValueStart();
};

void Obj_141a22df0::hks_CodeGenerator_onForNumericLimitValueStart()
{
}
}   // namespace f4m_141a22df0

// @f4 0x141a22df0
// hkbInternal::hks::CodeGenerator::onForNumericLimitValueEnd   compilersdcodegenerator.cpp:1468
namespace f4m_141a22e00 {
struct Obj_141a22e00
{
    void hks_CodeGenerator_onForNumericLimitValueEnd();
};

void Obj_141a22e00::hks_CodeGenerator_onForNumericLimitValueEnd()
{
}
}   // namespace f4m_141a22e00

// @f4 0x141a22e00
// hkbInternal::hks::CodeGenerator::onForNumericStepValueStart   compilersdcodegenerator.cpp:1473
namespace f4m_141a22e10 {
struct Obj_141a22e10
{
    void hks_CodeGenerator_onForNumericStepValueStart();
};

void Obj_141a22e10::hks_CodeGenerator_onForNumericStepValueStart()
{
}
}   // namespace f4m_141a22e10

// @f4 0x141a22f20
// hkbInternal::hks::CodeGenerator::onForListEnd   compilersdcodegenerator.cpp:1431
namespace f4m_141a22f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hks_CodeGenerator_getTopFun();
void hks_HksDynamicVector_decrement(void*);

void hks_CodeGenerator_onForListEnd()
{
    hks_HksDynamicVector_decrement(&hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace f4m_141a22f30

// @f4 0x141a22ff0
// hkbInternal::hks::CodeGenerator::onForListIteratorsEnd   compilersdcodegenerator.cpp:1410
namespace f4m_141a23000 {
struct Obj_141a23000
{
    void hks_CodeGenerator_onForListIteratorsEnd();
};

void Obj_141a23000::hks_CodeGenerator_onForListIteratorsEnd()
{
}
}   // namespace f4m_141a23000

// @f4 0x141a23290
// hkbInternal::hks::CodeGenerator::onRepeatBodyStart   compilersdcodegenerator.cpp:1331
namespace f4m_141a232a0 {
struct Obj_141a232a0
{
    void hks_CodeGenerator_onRepeatBodyStart();
};

void Obj_141a232a0::hks_CodeGenerator_onRepeatBodyStart()
{
}
}   // namespace f4m_141a232a0

// @f4 0x141a232a0
// hkbInternal::hks::CodeGenerator::onRepeatBodyEnd   compilersdcodegenerator.cpp:1336
namespace f4m_141a232b0 {
// src: PC_PDB_2019 0x141a232b0
class hkBaseObject { public: virtual void hks_CodeGenerator_onRepeatBodyEnd(); };
void hkBaseObject::hks_CodeGenerator_onRepeatBodyEnd() {}
}   // namespace f4m_141a232b0

// @f4 0x141a232b0
// hkbInternal::hks::CodeGenerator::onRepeatConditionalStart   compilersdcodegenerator.cpp:1341
namespace f4m_141a232c0 {
struct Obj_141a232c0
{
    void hks_CodeGenerator_onRepeatConditionalStart();
};

void Obj_141a232c0::hks_CodeGenerator_onRepeatConditionalStart()
{
}
}   // namespace f4m_141a232c0

// @f4 0x141a232c0
// hkbInternal::hks::CodeGenerator::onRepeatConditionalEnd   compilersdcodegenerator.cpp:1346
namespace f4m_141a232d0 {
// src: PC_PDB_2019 0x141a232d0
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onRepeatConditionalEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onRepeatConditionalEnd()
{
}
}   // namespace f4m_141a232d0

// @f4 0x141a232d0
// hkbInternal::hks::CodeGenerator::onFunctionStart   compilersdcodegenerator.cpp:1279
namespace f4m_141a232e0 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onFunctionStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a232e0

// @f4 0x141a23430
// hkbInternal::hks::CodeGenerator::onFunctionNameParsed   compilersdcodegenerator.cpp:1285
namespace f4m_141a23440 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onFunctionNameParsed(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a23440

// @f4 0x141a234b0
// hkbInternal::hks::CodeGenerator::onFunctionArglistStart   compilersdcodegenerator.cpp:881
namespace f4m_141a234c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
    uint8_t padf59[0x7];
    int mf60; // +0xf60
};

Object* hks_CodeGenerator_getTopFun(void*);

void hks_CodeGenerator_onFunctionArglistStart(void* apArg1)
{
    hks_CodeGenerator_getTopFun(apArg1)->mf58 = 0;
    hks_CodeGenerator_getTopFun(apArg1)->mf60 = 0;
}
}   // namespace f4m_141a234c0

// @f4 0x141a23570
// hkbInternal::hks::CodeGenerator::onFunctionParam   compilersdcodegenerator.cpp:887
namespace f4m_141a23580 {
struct Target_141a297f0;

struct Context_141a23580;

struct State_141a23580
{
    uint8_t unk00[0xf60];
    uint32_t counter;                  
};
Target_141a297f0* hks_CodeGenerator_getTopFun(Target_141a297f0*);
void hks_CodeGenerator_createLocalVariable(void*, void*, int, int, void*);

void hks_CodeGenerator_onFunctionParam(Context_141a23580* context, void* arg)
{
    State_141a23580* state = reinterpret_cast<State_141a23580*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(context)));
    uint32_t counter = state->counter;
    hks_CodeGenerator_createLocalVariable(context, arg, counter, -1, 0);
    state = reinterpret_cast<State_141a23580*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(context)));
    ++state->counter;
}
}   // namespace f4m_141a23580

// @f4 0x141a235d0
// hkbInternal::hks::CodeGenerator::onFunctionParamVararg   compilersdcodegenerator.cpp:893
namespace f4m_141a235e0 {
struct Target_141a297f0;

struct StateBlock
{
    uint8_t unk00[0xf58];
    uint8_t unkF58;      
    uint8_t unkF59[7];
    uint32_t unkF60;     
};

struct Owner
{
    uint8_t unk00[0x10];
};

extern uint8_t DAT_142df81cc;
Target_141a297f0* hks_CodeGenerator_getTopFun(Target_141a297f0*);
void hks_CodeGenerator_createLocalVariable_2(Owner* owner, uint8_t* data, uint32_t count, int index, uint64_t extra);

void hks_CodeGenerator_onFunctionParamVararg(Owner* owner)
{
    StateBlock* state = reinterpret_cast<StateBlock*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(owner)));
    uint32_t count = state->unkF60;

    hks_CodeGenerator_createLocalVariable_2(owner, &DAT_142df81cc, count, -1, 0);

    state = reinterpret_cast<StateBlock*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(owner)));
    ++state->unkF60;

    state = reinterpret_cast<StateBlock*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(owner)));
    state->unkF58 = 7;
}
}   // namespace f4m_141a235e0

// @f4 0x141a237a0
// hkbInternal::hks::CodeGenerator::onFunctionBodyEnd   compilersdcodegenerator.cpp:1056
namespace f4m_141a237b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object3
{
    uint8_t pad0[0xf64];
    int mf64; // +0xf64
};

Object3* hks_CodeGenerator_getTopFun(void*);

Object3* hks_CodeGenerator_onFunctionBodyEnd(Object* apArg1)
{
    int result = apArg1->m20->vf3();
    Object3* result2 = hks_CodeGenerator_getTopFun(apArg1);
    result2->mf64 = result;
    return result2;
}
}   // namespace f4m_141a237b0

// @f4 0x141a237e0
// hkbInternal::hks::CodeGenerator::onLocalFunctionStart   compilersdcodegenerator.cpp:1253
namespace f4m_141a237f0 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onLocalFunctionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onLocalFunctionStart()
{
}
}   // namespace f4m_141a237f0

// @f4 0x141a23a00
// hkbInternal::hks::CodeGenerator::onLocalDefStart   compilersdcodegenerator.cpp:1185
namespace f4m_141a23a10 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern uint64_t hks_CodeGenerator_getTopFun(uint64_t);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onLocalDefStart(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  value2 = hks_CodeGenerator_getTopFun((uint64_t)(argument1));
  *(uint32_t *)(value2 + 0x17b0) = 0;
  return;
}
}   // namespace f4m_141a23a10

// @f4 0x141a23d20
// hkbInternal::hks::CodeGenerator::onLocalDefAssignmentEnd   compilersdcodegenerator.cpp:1230
namespace f4m_141a23d30 {
namespace hkbInternal { namespace hks {
class CodeGenerator { public: unsigned int unmodeledState[8057]; unsigned int numExpressions; virtual void onLocalDefAssignmentEnd(unsigned int numExpressions); };
// src: PC_PDB_2019 0x141a23d30
void CodeGenerator::onLocalDefAssignmentEnd(unsigned int count) { numExpressions = count; }
} }
}   // namespace f4m_141a23d30

// @f4 0x141a23d30
// hkbInternal::hks::CodeGenerator::onLocalDefNoAssignment   compilersdcodegenerator.cpp:1235
namespace f4m_141a23d40 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x7dec];
    int m7dec; // +0x7dec
};

Object* hks_CodeGenerator_getTopExp(void*);

void hks_CodeGenerator_onLocalDefNoAssignment(Object2* apArg1)
{
    hks_CodeGenerator_getTopExp(apArg1)->m0 = 0;
    apArg1->m7dec = 0;
}
}   // namespace f4m_141a23d40

// @f4 0x141a23d60
// hkbInternal::hks::CodeGenerator::onReturnEmpty   compilersdcodegenerator.cpp:1137
namespace f4m_141a23d70 {
void hks_CodeGenerator_appendReturn(void*, int, int);

void hks_CodeGenerator_onReturnEmpty(void* apArg1)
{
    hks_CodeGenerator_appendReturn(apArg1, 0, 0);
}
}   // namespace f4m_141a23d70

// @f4 0x141a24000
// hkbInternal::hks::CodeGenerator::onPrefixSubExpressionStart   compilersdcodegenerator.cpp:439
namespace f4m_141a24010 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onPrefixSubExpressionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onPrefixSubExpressionStart()
{
}
}   // namespace f4m_141a24010

// @f4 0x141a24010
// hkbInternal::hks::CodeGenerator::onPrefixSubExpressionEnd   compilersdcodegenerator.cpp:444
namespace f4m_141a24020 {
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_transformToRegister(uint64_t, uint64_t);

void hks_CodeGenerator_onPrefixSubExpressionEnd(uint64_t argument1)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_transformToRegister((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24020

// @f4 0x141a24080
// hkbInternal::hks::CodeGenerator::onFieldSeparator   compilersdcodegenerator.cpp:449
namespace f4m_141a24090 {
extern uint64_t hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_fixExpressionToAnyRegister(uint64_t, uint64_t);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onFieldSeparator(uint64_t argument1)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_fixExpressionToAnyRegister((uint64_t)(argument1), (uint64_t)(value1));
  value1 = hks_CodeGenerator_getExpStack((uint64_t)(argument1));
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24090

// @f4 0x141a24130
// hkbInternal::hks::CodeGenerator::onIndexStart   compilersdcodegenerator.cpp:703
namespace f4m_141a24140 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onIndexStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onIndexStart()
{
}
}   // namespace f4m_141a24140

// @f4 0x141a24140
// hkbInternal::hks::CodeGenerator::onIndexEnd   compilersdcodegenerator.cpp:708
namespace f4m_141a24150 {
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_resolveExpressionToValue(uint64_t, uint64_t);

void hks_CodeGenerator_onIndexEnd(uint64_t argument1)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_resolveExpressionToValue((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24150

// @f4 0x141a24170
// hkbInternal::hks::CodeGenerator::onFunctionArgumentsStart   compilersdcodegenerator.cpp:876
namespace f4m_141a24180 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onFunctionArgumentsStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24180

// @f4 0x141a242b0
// hkbInternal::hks::CodeGenerator::onFunctionArgumentsEmpty   compilersdcodegenerator.cpp:1093
namespace f4m_141a242c0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hks_CodeGenerator_getTopExp();

void hks_CodeGenerator_onFunctionArgumentsEmpty()
{
    hks_CodeGenerator_getTopExp()->m0 = 0;
}
}   // namespace f4m_141a242c0

// @f4 0x141a242d0
// hkbInternal::hks::CodeGenerator::onFunctionArgumentsTable   compilersdcodegenerator.cpp:918
namespace f4m_141a242e0 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onFunctionArgumentsTable();
};
}
}

void hkbInternal::hks::CodeGenerator::onFunctionArgumentsTable()
{
}
}   // namespace f4m_141a242e0

// @f4 0x141a242e0
// hkbInternal::hks::CodeGenerator::onFunctionArgumentsLiteral   compilersdcodegenerator.cpp:923
namespace f4m_141a242f0 {
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_initConstantStringExpression(uint64_t, uint64_t, uint64_t);

void hks_CodeGenerator_onFunctionArgumentsLiteral(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_initConstantStringExpression((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141a242f0

// @f4 0x141a24620
// hkbInternal::hks::CodeGenerator::onFunctionCall   compilersdcodegenerator.cpp:1109
namespace f4m_141a24630 {
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_fixExpressionToNextRegister(uint64_t, uint64_t);

void hks_CodeGenerator_onFunctionCall(uint64_t argument1)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_fixExpressionToNextRegister((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24630

// @f4 0x141a24e40
// hkbInternal::hks::CodeGenerator::onExpressionStart   compilersdcodegenerator.cpp:205
namespace f4m_141a24e50 {
// src: PC_PDB_2019 0x141a24e50
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onExpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onExpressionEnd()
{
}
}   // namespace f4m_141a24e50

// @f4 0x141a24e50
// hkbInternal::hks::CodeGenerator::onExpressionEnd   compilersdcodegenerator.cpp:210
namespace f4m_141a24e60 {
// src: PC_PDB_2019 0x141a24e60
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void hks_CodeGenerator_onExpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::hks_CodeGenerator_onExpressionEnd()
{
}
}   // namespace f4m_141a24e60

// @f4 0x141a252b0
// hkbInternal::hks::CodeGenerator::onSingleExpressionStart   compilersdcodegenerator.cpp:536
namespace f4m_141a252c0 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onSingleExpressionStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a252c0

// @f4 0x141a25310
// hkbInternal::hks::CodeGenerator::onSubexpressionStart   compilersdcodegenerator.cpp:215
namespace f4m_141a25320 {
// src: PC_PDB_2019 0x141a25320
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onUnaryOperatorStart(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::onUnaryOperatorStart(unsigned int)
{
}
}   // namespace f4m_141a25320

// @f4 0x141a25320
// hkbInternal::hks::CodeGenerator::onUnaryOperatorStart   compilersdcodegenerator.cpp:220
namespace f4m_141a25330 {
// src: PC_PDB_2019 0x141a25330
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void hks_CodeGenerator_onUnaryOperatorStart(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::hks_CodeGenerator_onUnaryOperatorStart(unsigned int)
{
}
}   // namespace f4m_141a25330

// @f4 0x141a25330
// hkbInternal::hks::CodeGenerator::onUnaryOperatorEnd   compilersdcodegenerator.cpp:226
namespace f4m_141a25340 {
void hks_CodeGenerator_emitPrefixCode();

void hks_CodeGenerator_onUnaryOperatorEnd(void)
{
    hks_CodeGenerator_emitPrefixCode();
    return;
}
}   // namespace f4m_141a25340

// @f4 0x141a25340
// hkbInternal::hks::CodeGenerator::onInfixOperatorStart   compilersdcodegenerator.cpp:231
namespace f4m_141a25350 {
extern uint64_t hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_emitInfixCode(uint64_t, uint64_t, uint64_t);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onInfixOperatorStart(uint64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_emitInfixCode((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  value1 = hks_CodeGenerator_getExpStack((uint64_t)(argument1));
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25350

// @f4 0x141a253f0
// hkbInternal::hks::CodeGenerator::onSubexpressionEnd   compilersdcodegenerator.cpp:244
namespace f4m_141a25400 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onSubexpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onSubexpressionEnd()
{
}
}   // namespace f4m_141a25400

// @f4 0x141a25400
// hkbInternal::hks::CodeGenerator::onExpressionIndexStart   compilersdcodegenerator.cpp:713
namespace f4m_141a25410 {
extern uint64_t hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hks_CodeGenerator_getTopExp(void);
extern void hks_CodeGenerator_fixExpressionToAnyRegister(uint64_t, uint64_t);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onExpressionIndexStart(uint64_t argument1)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getTopExp();
  hks_CodeGenerator_fixExpressionToAnyRegister((uint64_t)(argument1), (uint64_t)(value1));
  value1 = hks_CodeGenerator_getExpStack((uint64_t)(argument1));
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25410

// @f4 0x141a25490
// hkbInternal::hks::CodeGenerator::onPrimaryExpressionStart   compilersdcodegenerator.cpp:424
namespace f4m_141a254a0 {
struct Obj_141a254a0
{
    void hks_CodeGenerator_onPrimaryExpressionStart();
};

void Obj_141a254a0::hks_CodeGenerator_onPrimaryExpressionStart()
{
}
}   // namespace f4m_141a254a0

// @f4 0x141a254a0
// hkbInternal::hks::CodeGenerator::onPrimaryExpressionEnd   compilersdcodegenerator.cpp:429
namespace f4m_141a254b0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onPrimaryExpressionEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a254b0
void hkbInternal::hks::CodeGenerator::onPrimaryExpressionEnd()
{
}
}   // namespace f4m_141a254b0

// @f4 0x141a25730
// hkbInternal::hks::CodeGenerator::onAssignmentNextStart   compilersdcodegenerator.cpp:311
namespace f4m_141a25740 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onAssignmentNextStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25740

// @f4 0x141a25a00
// hkbInternal::hks::CodeGenerator::onStatementStart   compilersdcodegenerator.cpp:192
namespace f4m_141a25a10 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onStatementStart();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a25a10
void hkbInternal::hks::CodeGenerator::onStatementStart()
{
}
}   // namespace f4m_141a25a10

// @f4 0x141a25a10
// hkbInternal::hks::CodeGenerator::onStatementEnd   compilersdcodegenerator.cpp:197
namespace f4m_141a25a20 {
struct Object;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0x240];
    int me88; // +0xe88
};

Object* hks_CodeGenerator_getTopFun(void*);

Object* hks_CodeGenerator_onStatementEnd(void* apArg1)
{
    Object* result = hks_CodeGenerator_getTopFun(apArg1);
    Object* result2 = hks_CodeGenerator_getTopFun(apArg1);
    result2->mc44 = result->me88;
    return result2;
}
}   // namespace f4m_141a25a20

// @f4 0x141a25a50
// hkbInternal::hks::CodeGenerator::onSimpleStatementStart   compilersdcodegenerator.cpp:249
namespace f4m_141a25a60 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onSimpleStatementStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25a60

// @f4 0x141a25a70
// hkbInternal::hks::CodeGenerator::onSimpleStatementEnd   compilersdcodegenerator.cpp:257
namespace f4m_141a25a80 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_decrement_2(uint64_t);

void hks_CodeGenerator_onSimpleStatementEnd(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_decrement_2((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25a80

// @f4 0x141a25af0
// hkbInternal::hks::CodeGenerator::onConditionalStart   compilersdcodegenerator.cpp:406
namespace f4m_141a25b00 {
extern uint64_t hks_CodeGenerator_getExpStack(void);
extern void hks_HksDynamicVector_increment_3(uint64_t);

void hks_CodeGenerator_onConditionalStart(void)
{
  uint64_t value1;

  value1 = hks_CodeGenerator_getExpStack();
  hks_HksDynamicVector_increment_3((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25b00

// @f4 0x141a25c90
// hkbInternal::hks::CodeGenerator::onFunctionParamTyped   compilersdcodegenerator_struct.cpp:785
namespace f4m_141a25ca0 {
extern uint64_t hks_CodeGenerator_getTopFun(uint64_t);
extern void hks_CodeGenerator_resolveTypeDecoration(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hks_CodeGenerator_createLocalVariable(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

void hks_CodeGenerator_onFunctionParamTyped(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  uint32_t buffer20 [2];
  uint64_t buffer18 [2];

  buffer20[0] = 0xffffffff;
  buffer18[0] = 0;
  hks_CodeGenerator_resolveTypeDecoration((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(buffer20), (uint64_t)(buffer18));
  value1 = hks_CodeGenerator_getTopFun((uint64_t)(argument1));
  hks_CodeGenerator_createLocalVariable((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(*(uint32_t *)(value1 + 0xf60)), (uint32_t)(buffer20[0]), (uint64_t)(buffer18[0]));
  value1 = hks_CodeGenerator_getTopFun((uint64_t)(argument1));
  *(int *)(value1 + 0xf60) = *(int *)(value1 + 0xf60) + 1;
  return;
}
}   // namespace f4m_141a25ca0

// @f4 0x141a25e60
// hkbInternal::hks::CodeGenerator::onDefstructBacktable   compilersdcodegenerator_struct.cpp:51
namespace f4m_141a25e70 {
extern void hks_StructProto_enableBacking(void* arg);
void hks_CodeGenerator_signalError(void*,void*);

struct Parser_141a25e70
{
    uint8_t unk00[0x28];
    int hasProxyTable;                  
    uint8_t unk2C[0x7DF8 - 0x2C];
    uint8_t proxyTableBlock[0x7E04 - 0x7DF8];
    int proxyTableDefined;              
};

void hks_CodeGenerator_onDefstructBacktable(Parser_141a25e70* parser)
{
    if (parser->hasProxyTable == 0)
        return;

    if (parser->proxyTableDefined == 0)
    {
        hks_StructProto_enableBacking(parser->proxyTableBlock);
    }
    else
    {
        hks_CodeGenerator_signalError(parser, (void*)("Duplicate 'proxytable' slot definition."));
    }
}
}   // namespace f4m_141a25e70

// @f4 0x141a260c0
// hkbInternal::hks::CodeGenerator::onDefstructEnd   compilersdcodegenerator_struct.cpp:167
namespace f4m_141a260d0 {
extern uint64_t hks_StructProto_isEqual(uint64_t, uint64_t);
extern uint64_t hks_StructUtil_findProto(uint64_t, uint64_t);
extern void hks_StructUtil_newStructProto(uint64_t, uint64_t);
extern uint64_t hks_StructUtil_canAddAnotherProto(uint64_t);
extern void hks_CodeGenerator_signalError(uint64_t, uint64_t);
extern void hks_CodeGenerator_signalError_3(uint64_t, uint64_t, uint64_t);

void hks_CodeGenerator_onDefstructEnd(int64_t argument1)
{
  int value1;
  int64_t value2;

  if (*(int *)(argument1 + 0x28) != 0) {
    if (((*(int64_t *)(argument1 + 0x7df8) == 3) && (*(int *)(argument1 + 0x7e00) == 0)) &&
       (*(int *)(argument1 + 0x7e04) == 0)) {
      hks_CodeGenerator_signalError((uint64_t)(argument1), (uint64_t)("Empty structure definitions are not allowed."));
    }
    value2 = hks_StructUtil_findProto((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(*(uint64_t *)(argument1 + 0x7e10)));
    if (value2 != 0) {
      value1 = (int)hks_StructProto_isEqual((uint64_t)(value2), (uint64_t)(argument1 + 0x7df8));
      if (value1 != 0) {
        return;
      }
      hks_CodeGenerator_signalError_3((uint64_t)(argument1), (uint64_t)("Structure \'%s\' already has a different definition."), (uint64_t)(*(uint64_t *)(argument1 + 0x7e10)));
    }
    value1 = (int)hks_StructUtil_canAddAnotherProto((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
    if (value1 == 0) {
      hks_CodeGenerator_signalError((uint64_t)(argument1), (uint64_t)("Cannot define another structure in this VM: too many structure prototypes."));
    }
    hks_StructUtil_newStructProto((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument1 + 0x7df8));
  }
  return;
}
}   // namespace f4m_141a260d0

// @f4 0x141a26180
// hkbInternal::hks::CodeGenerator::onMkStructStart   compilersdcodegenerator_struct.cpp:204
namespace f4m_141a26190 {
extern char DAT_142df8680[];

void* hks_StructUtil_findProto(void* object);
void hks_CodeGenerator_signalError_3(void* self, const char* name, void* arg);

struct LoaderObject_141a26190
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;            
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;         
    char unk2c[0x92ec];
    void* unk9318;          
};

void hks_CodeGenerator_onMkStructStart(LoaderObject_141a26190* self, void* arg)
{
    if (self->unk28 == 0)
        return;

    void* result = hks_StructUtil_findProto(self->unk10);
    if (result == 0)
        hks_CodeGenerator_signalError_3(self, DAT_142df8680, arg);

    self->unk9318 = result;
}
}   // namespace f4m_141a26190

// @f4 0x141a261e0
// hkbInternal::hks::CodeGenerator::onMkStructEnd   compilersdcodegenerator_struct.cpp:219
namespace f4m_141a261f0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onMkStructEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a261f0
void hkbInternal::hks::CodeGenerator::onMkStructEnd()
{
}
}   // namespace f4m_141a261f0

// @f4 0x141a26c40
// hkbInternal::hks::CodeGenerator::getExpStack   compilersdcodegenerator.cpp:3091
namespace f4m_141a26c50 {
extern uint64_t hks_CodeGenerator_getTopFun(void);

int64_t hks_CodeGenerator_getExpStack(void)
{
  int64_t value1;

  value1 = hks_CodeGenerator_getTopFun();
  return value1 + 0x1340;
}
}   // namespace f4m_141a26c50

// @f4 0x141a27060
// hkbInternal::hks::CodeGenerator::appendCodeLiteral   compilersdcodegenerator.cpp:3192
namespace f4m_141a27070 {
struct Inner_141a27070 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();   
};

struct Outer_141a27070 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_141a27070* inner;   
};

void hks_CodeGenerator_appendCode(Outer_141a27070* self, int index, int value);

void hks_CodeGenerator_appendCodeLiteral(Outer_141a27070* self, int index)
{
    int value = self->inner->unk28();
    hks_CodeGenerator_appendCode(self, index, value);
}
}   // namespace f4m_141a27070

// @f4 0x141a271e0
// hkbInternal::hks::CodeGenerator::appendReturn   compilersdcodegenerator.cpp:3171
namespace f4m_141a271f0 {
void hks_CodeGenerator_appendCodeABC(void* arg0, int arg1, int arg2, int arg3, int arg4);

void hks_CodeGenerator_appendReturn(void* arg0, int arg1, int arg2)
{
    hks_CodeGenerator_appendCodeABC(arg0, 9, arg1, arg2 + 1, 0);
}
}   // namespace f4m_141a271f0

// @f4 0x141a272a0
// hkbInternal::hks::CodeGenerator::checkCondition   compilersdcodegenerator.cpp:3083
namespace f4m_141a272b0 {
void hks_CodeGenerator_signalError(void* self, void* arg);

void hks_CodeGenerator_checkCondition(void* self, int mode, void* arg)
{
    if (mode == 0)
        hks_CodeGenerator_signalError(self, arg);
}
}   // namespace f4m_141a272b0

// @f4 0x141a277c0
// hkbInternal::hks::CodeGenerator::checkConstructorListAssign   compilersdcodegenerator_struct.cpp:724
namespace f4m_141a277d0 {
extern void hks_CodeGenerator_signalError_3(uint64_t, uint64_t, uint64_t);

void hks_CodeGenerator_checkConstructorListAssign(int64_t argument1,int64_t argument2)
{
  if (((*(int *)(argument1 + 0x28) == 0) || (argument2 == 0)) || (*(int *)(argument2 + 0xc) != 0)) {
    return;
  }
  hks_CodeGenerator_signalError_3((uint64_t)(argument1), (uint64_t)("Attempt to assign to number indexes on instances of structure \'%s\' is not allowed."), (uint64_t)(*(uint64_t *)(argument2 + 0x18)));
  return;
}
}   // namespace f4m_141a277d0

// @f4 0x141a27c10
// hkbInternal::hks::CodeGenerator::emitTypeCheck   compilersdcodegenerator_struct.cpp:740
namespace f4m_141a27c20 {
struct Object;
struct Object2;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned short m14;
};

void hks_CodeGenerator_appendCodeABx(void*, int, void*, int);

void hks_CodeGenerator_emitTypeCheck(void* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg2->m0 != 0xc)
    {
        if (((unsigned int)(apArg2->m0 + 1)) <= 1)
        {
            return;
        }
        hks_CodeGenerator_appendCodeABx(apArg1, 0x52, apArg3, apArg2->m0);
        return;
    }
    hks_CodeGenerator_appendCodeABx(apArg1, 0x53, apArg3, apArg2->m8->m14);
}
}   // namespace f4m_141a27c20

// @f4 0x141a27c50
// hkbInternal::hks::CodeGenerator::resolveTypeDecoration   compilersdcodegenerator_struct.cpp:752
namespace f4m_141a27c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* hks_StructUtil_findProto(void*, void*);
int hks_StructUtil_resolveType(void*, void*, void*, void*);
void* hks_CodeGenerator_signalError(void*, const char*);
int hks_CodeGenerator_signalError_3(void*, const char*, void*);

void hks_CodeGenerator_resolveTypeDecoration(Object3* apArg1, void* apArg2, Object2* apArg3, Object* apArg4)
{
    int result = hks_StructUtil_resolveType(apArg2, apArg2, apArg3, apArg4);
    apArg4->m0 = 0;
    if (result != -2)
    {
        if (result != -1)
        {
            if (result != 0xc)
            {
                apArg3->m0 = result;
                return;
            }
            hks_CodeGenerator_signalError(apArg1, "Type declaration 'struct' is not allowed.");
            return;
        }
        void* result3 = hks_StructUtil_findProto(apArg1->m10, apArg2);
        if (result3 != 0)
        {
            apArg3->m0 = 0xc;
            apArg4->m0 = result3;
            return;
        }
        hks_CodeGenerator_signalError_3(apArg1, "Type declaration '%s' does not match any built-in type or structure.", apArg2);
    }
    else
    {
        apArg3->m0 = 0xffffffff;
    }
}
}   // namespace f4m_141a27c60

// @f4 0x141a28110
// hkbInternal::hks::CodeGenerator::resolveConstantBool   compilersdcodegenerator.cpp:3376
namespace f4m_141a28120 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

void hks_CodeGenerator_resolveConstant_2(void*, void*);

void hks_CodeGenerator_resolveConstantBool(void* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 1;
    hks_CodeGenerator_resolveConstant_2(apArg1, &tmp);
}
}   // namespace f4m_141a28120

// @f4 0x141a28170
// hkbInternal::hks::CodeGenerator::resolveConstant   compilersdcodegenerator.cpp:3392
namespace f4m_141a28180 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void hks_CodeGenerator_resolveConstant_2(void*, void*);

void hks_CodeGenerator_resolveConstant_3(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 4;
    hks_CodeGenerator_resolveConstant_2(apArg1, &tmp);
}
}   // namespace f4m_141a28180

// @f4 0x141a28570
// hkbInternal::hks::CodeGenerator::fixExpressionToNextRegister   compilersdcodegenerator.cpp:3013
namespace f4m_141a28580 {
unsigned int hks_CodeGenerator_growStack(void*, int);
void hks_CodeGenerator_transformToRegister(void*, void*);
void hks_CodeGenerator_freeExpressionTemporary(void*, void*);
void hks_CodeGenerator_transformJumpyToRegister(void*, void*, unsigned int);

void hks_CodeGenerator_fixExpressionToNextRegister(void* apArg1, void* apArg2)
{
    hks_CodeGenerator_transformToRegister(apArg1, apArg2);
    hks_CodeGenerator_freeExpressionTemporary(apArg1, apArg2);
    unsigned int result = hks_CodeGenerator_growStack(apArg1, 1);
    unsigned int index = result - 1;
    hks_CodeGenerator_transformJumpyToRegister(apArg1, apArg2, index);
}
}   // namespace f4m_141a28580

// @f4 0x141a28690
// hkbInternal::hks::CodeGenerator::hasMultipleReturn   compilersdcodegenerator.cpp:2716
namespace f4m_141a286a0 {
// src: PC_PDB_2019 0x141a286a0

namespace hkbInternal
{
namespace hks
{
class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int m_type;
    };

protected:
    // True for the two expression types that can carry more than one return value.
    int hasMultipleReturn(const ExpDescription& desc) const;
};
}
}

int hkbInternal::hks::CodeGenerator::hasMultipleReturn(const ExpDescription& desc) const
{
    return desc.m_type == 14 || desc.m_type == 15;
}
}   // namespace f4m_141a286a0

// @f4 0x141a28750
// hkbInternal::hks::CodeGenerator::checkLimit   compilersdcodegenerator.cpp:3319
namespace f4m_141a28760 {
void hks_CodeGenerator_signalLimitExceeded(void* self, uint32_t index, void* value);

void hks_CodeGenerator_checkLimit(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index > count)
        hks_CodeGenerator_signalLimitExceeded(self, count, value);
}
}   // namespace f4m_141a28760

// @f4 0x141a28870
// hkbInternal::hks::CodeGenerator::resolveExpressionToValue   compilersdcodegenerator.cpp:2678
namespace f4m_141a28880 {
int hks_CodeGenerator_hasJumps(void* self, void* arg);
void hks_CodeGenerator_fixExpressionToAnyRegister(void* self, void* arg);
void hks_CodeGenerator_transformToRegister(void* self, void* arg);

void hks_CodeGenerator_resolveExpressionToValue(void* self, void* arg)
{
    if (hks_CodeGenerator_hasJumps(self, arg))
    {
        hks_CodeGenerator_fixExpressionToAnyRegister(self, arg);
        return;
    }
    hks_CodeGenerator_transformToRegister(self, arg);
}
}   // namespace f4m_141a28880

// @f4 0x141a28cd0
// hkbInternal::hks::CodeGenerator::growStack   compilersdcodegenerator.cpp:3005
namespace f4m_141a28ce0 {
extern "C" unsigned int hks_CodeGenerator_checkStackGrownBy(void*, unsigned int);
extern "C" void* hks_CodeGenerator_getTopFun(void*);
unsigned int hks_CodeGenerator_growStack(void* self, unsigned int count) {

    unsigned int grown = hks_CodeGenerator_checkStackGrownBy(self, count);
    void* fun = hks_CodeGenerator_getTopFun(self);
    *(unsigned int*)((char*)fun + 0xc44) = grown;
    return grown;
}
}   // namespace f4m_141a28ce0

// @f4 0x141a29790
// hkbInternal::hks::CodeGenerator::transformToAnyRegister   compilersdcodegenerator.cpp:2813
namespace f4m_141a297a0 {
extern uint64_t hks_CodeGenerator_getTopFun(uint64_t);
extern void hks_CodeGenerator_growStack(uint64_t, uint64_t);
extern void hks_CodeGenerator_transformToRegister_2(uint64_t, uint64_t, uint32_t);

void hks_CodeGenerator_transformToAnyRegister(uint64_t argument1,int *argument2)
{
  int64_t value1;

  if (*argument2 != 0xd) {
    hks_CodeGenerator_growStack((uint64_t)(argument1), (uint64_t)(1));
    value1 = hks_CodeGenerator_getTopFun((uint64_t)(argument1));
    hks_CodeGenerator_transformToRegister_2((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(*(int *)(value1 + 0xc44) + -1));
  }
  return;
}
}   // namespace f4m_141a297a0

// @f4 0x141a297e0
// hkbInternal::hks::CodeGenerator::freeTempRegister   compilersdcodegenerator.cpp:2768
namespace f4m_141a297f0 {
struct Target_141a297f0
{
    uint8_t unk00[0xc44];
    int32_t counter;
    uint8_t unk1[0x240];
    uint32_t limit;
};

Target_141a297f0* hks_CodeGenerator_getTopFun(Target_141a297f0* target);

void hks_CodeGenerator_freeTempRegister(Target_141a297f0* target, uint32_t index)
{
    if (index & 0x100)
        return;
    Target_141a297f0* state = hks_CodeGenerator_getTopFun(target);
    if (index < state->limit)
        return;
    state = hks_CodeGenerator_getTopFun(target);
    --state->counter;
}
}   // namespace f4m_141a297f0

// @f4 0x141a298e0
// hkbInternal::hks::CodeGenerator::checkStackGrownBy   compilersdcodegenerator.cpp:2990
namespace f4m_141a298f0 {
struct FunctionGenerationState;

FunctionGenerationState* hks_CodeGenerator_getTopFun(void* self);
void hks_CodeGenerator_signalError(void* self, const char* message);
extern const char DAT_142df8360[];

namespace hkbInternal {
namespace hks {

struct CodeGenerator
{
    unsigned int checkStackGrownBy(unsigned int amount);
};

}

}

// src: PC_PDB_2019 0x141a298f0
unsigned int hkbInternal::hks::CodeGenerator::checkStackGrownBy(unsigned int amount)
{
    unsigned int grown = amount + *(unsigned int*)((char*)hks_CodeGenerator_getTopFun(this) + 0xc44);
    if (grown > *(unsigned int*)((char*)hks_CodeGenerator_getTopFun(this) + 0xc48))
    {
        if (grown >= 0xc8)
            hks_CodeGenerator_signalError(this, DAT_142df8360);
        *(unsigned int*)((char*)hks_CodeGenerator_getTopFun(this) + 0xc48) = grown;
    }
    return grown;
}
}   // namespace f4m_141a298f0

// @f4 0x141a29a30
// hkbInternal::hks::CodeGenerator::emitInfixCode   compilersdcodegenerator.cpp:1959
namespace f4m_141a29a40 {
// src: PC_PDB_2019 0x141a29a40
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp: prepares the left operand of a binary operator before the
// right one is parsed (the Lua compiler's luaK_infix).

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksObjectType)
    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TBOOLEAN = 1,
        TLIGHTUSERDATA = 2,
        TNUMBER = 3
    };

namespace hks
{
    // src: PC_PDB_2019 (hkbInternal::hks::BinOperatorEnum), operator order of the Lua parser
    enum BinOperator
    {
        OPR_ADD,
        OPR_SUB,
        OPR_MUL,
        OPR_DIV,
        OPR_MOD,
        OPR_POW,
        OPR_CONCAT,
        OPR_NE,
        OPR_EQ,
        OPR_LT,
        OPR_LE,
        OPR_GT,
        OPR_GE,
        OPR_AND,
        OPR_OR
    };

    class CodeGenerator
    {
    public:
        class ExpDescription
        {
        public:
            int m_kind;                     // 0x00
            union
            {
                double m_numberValue;
                unsigned char m_bytes[0x30];
            } m_data;                       // 0x08
            int m_trueExitsJumpList;        // 0x38
            int m_falseExitsJumpList;       // 0x3c
            unsigned char m_structLookupChain[0x20]; // 0x40
            HksObjectType m_inferredType;   // 0x60
        };

        void emitInfixCode(unsigned int op, ExpDescription& exp);

    protected:
        void fixExpressionToNextRegister(ExpDescription& exp);
        unsigned int transformExpressionToRK(ExpDescription& exp);
        int isNumeralExpression(const ExpDescription& exp) const;
        void emitGoIfTrue(ExpDescription& exp);
        void emitGoIfFalse(ExpDescription& exp);
    };

    void CodeGenerator::emitInfixCode(unsigned int op, ExpDescription& exp)
    {
        switch (op)
        {
        case OPR_AND:
            emitGoIfTrue(exp);
            break;
        case OPR_OR:
            emitGoIfFalse(exp);
            break;
        case OPR_CONCAT:
            fixExpressionToNextRegister(exp);
            break;
        case OPR_ADD:
        case OPR_SUB:
        case OPR_MUL:
        case OPR_DIV:
        case OPR_MOD:
        case OPR_POW:
            if (!isNumeralExpression(exp))
            {
                transformExpressionToRK(exp);
                if (exp.m_inferredType != TNUMBER)
                {
                    exp.m_inferredType = TNONE;
                }
            }
            break;
        default:
            transformExpressionToRK(exp);
            exp.m_inferredType = TNONE;
            break;
        }
    }
}
}
}   // namespace f4m_141a29a40

// @f4 0x141a29db0
// hkbInternal::hks::CodeGenerator::isNumeralExpression   compilersdcodegenerator.cpp:2109
namespace f4m_141a29dc0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x34];
    int m38; // +0x38
    int m3c; // +0x3c
};


int hks_CodeGenerator_isNumeralExpression(void* apArg1, Object* apArg2)
{
    if (apArg2->m0 == 5)
    {
        if (apArg2->m38 == -1)
        {
            if (apArg2->m3c == -1)
            {
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141a29dc0

// @f4 0x141a29f90
// hkbInternal::hks::CodeGenerator::emitBooleanJmp   compilersdcodegenerator.cpp:2185
namespace f4m_141a29fa0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void hks_CodeGenerator_appendCodeABC(void*, void*, void*, void*, int);
void hks_CodeGenerator_appendCodeJump(void*);

struct CodeGenerator
{
    void emitBooleanJmp(void* op, void* a, void* b, int c);
};

// src: PC_PDB_2019 0x141a29fa0
void CodeGenerator::emitBooleanJmp(void* op, void* a, void* b, int c)
{
    hks_CodeGenerator_appendCodeABC(this, op, a, b, c);
    hks_CodeGenerator_appendCodeJump(this);
}
}   // namespace f4m_141a29fa0

// @f4 0x141a29fc0
// hkbInternal::hks::CodeGenerator::appendCodeJump   compilersdcodegenerator.cpp:2192
namespace f4m_141a29fd0 {
struct Target_141a297f0;

struct State_141a29fd0
{
    uint8_t unk00[0xc40]; 
    uint32_t unkc40;      
};
Target_141a297f0* hks_CodeGenerator_getTopFun(Target_141a297f0*);
uint32_t hks_CodeGenerator_appendCodeAsBx(void* object, uint32_t count, uint32_t flags, int index);
void hks_CodeGenerator_concatJumpLists(void* object, uint32_t* result, uint32_t previous);

uint32_t hks_CodeGenerator_appendCodeJump(void* object)
{
    uint32_t previous = reinterpret_cast<State_141a29fd0*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(object)))->unkc40;
    reinterpret_cast<State_141a29fd0*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(object)))->unkc40 = 0xffffffffu;
    uint32_t result = hks_CodeGenerator_appendCodeAsBx(object, 28, 0, -1);
    hks_CodeGenerator_concatJumpLists(object, &result, previous);
    return result;
}
}   // namespace f4m_141a29fd0

// @f4 0x141a2b740
// hkbInternal::hks::CodeGenerator::hasJumps   compilersdcodegenerator.cpp:3728
namespace f4m_141a2b750 {
// src: PC_PDB_2019 0x141a2b750
// hkbInternal::hks::CodeGenerator::hasJumps
// Reports whether the two exit jump lists of an expression differ, which means the
// expression contains jumps.

namespace hkbInternal
{
namespace hks
{
    class CodeGenerator
    {
    public:
        class ExpDescription
        {
        public:
            int m_kind;                  // 0x00
            unsigned __int64 m_data[6];  // 0x08
            int m_trueExitsJumpList;     // 0x38
            int m_falseExitsJumpList;    // 0x3c
        };

    protected:
        int hasJumps(ExpDescription const& exp) const;
    };
}
}

int hkbInternal::hks::CodeGenerator::hasJumps(hkbInternal::hks::CodeGenerator::ExpDescription const& exp) const
{
    return exp.m_trueExitsJumpList != exp.m_falseExitsJumpList;
}
}   // namespace f4m_141a2b750

// @f4 0x141a2b760
// hkbInternal::hks::CodeGenerator::patchJumpList   compilersdcodegenerator.cpp:3793
namespace f4m_141a2b770 {
struct Target_141a297f0;

struct Object_141a2b770
{
    uint8_t unk000[0x7e8];
    int field7E8;
};
Target_141a297f0* hks_CodeGenerator_getTopFun(Target_141a297f0*);
void hks_CodeGenerator_patchJumpsToHere(void*, uint32_t);
void hks_CodeGenerator_patchJumpListAux(Object_141a2b770* self, int value, int value2, int value3, int value4);

void hks_CodeGenerator_patchJumpList(Object_141a2b770* self, int value, int compare)
{
    Object_141a2b770* obj = reinterpret_cast<Object_141a2b770*>(hks_CodeGenerator_getTopFun(reinterpret_cast<Target_141a297f0*>(self)));
    if (compare == obj->field7E8) {
        hks_CodeGenerator_patchJumpsToHere(self, value);
    } else {
        hks_CodeGenerator_patchJumpListAux(self, value, compare, 0xff, compare);
    }
}
}   // namespace f4m_141a2b770

// @f4 0x141a2b7d0
// hkbInternal::hks::CodeGenerator::patchJumpsToHere   compilersdcodegenerator.cpp:3759
namespace f4m_141a2b7e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc40];
    unsigned char mc40; // +0xc40
};

Object* hks_CodeGenerator_getTopFun(void*);
void hks_CodeGenerator_concatJumpLists(void*, void*, int);
void hks_CodeGenerator_emitCurrentLabel(void*, int);

void hks_CodeGenerator_patchJumpsToHere(void* apArg1, int apArg2)
{
    hks_CodeGenerator_emitCurrentLabel(apArg1, apArg2);
    hks_CodeGenerator_concatJumpLists(apArg1, &hks_CodeGenerator_getTopFun(apArg1)->mc40, apArg2);
}
}   // namespace f4m_141a2b7e0

// @f4 0x141a2b870
// hkbInternal::hks::CodeGenerator::emitLabelledLoadbool   compilersdcodegenerator.cpp:3751
namespace f4m_141a2b880 {
namespace hkbInternal { namespace hks {
enum Opcode { OPCODE_LOADBOOL = 13 };
class CodeGenerator {
protected:
    int emitCurrentLabel();
    unsigned appendCodeABC(Opcode op, int a, int b, int c);
public:
    unsigned emitLabelledLoadbool(unsigned reg, int val, int jumpList);
};
}}

// src: PC_PDB_2019 0x141a2b880
unsigned hkbInternal::hks::CodeGenerator::emitLabelledLoadbool(unsigned reg, int val, int jumpList) {
    emitCurrentLabel();
    return appendCodeABC(OPCODE_LOADBOOL, reg, val != 0, jumpList);
}
}   // namespace f4m_141a2b880

// @f4 0x141a2b9e0
// hkbInternal::hks::CodeGenerator::int2fb   compilersdcodegenerator.cpp:3889
namespace f4m_141a2b9f0 {
uint32_t hks_CodeGenerator_int2fb(void* unused, uint32_t value)
{
    uint32_t result = 0;
    uint32_t v = value;

    if (v >= 0x10)
    {
        do
        {
            v = (v + 1) >> 1;
            ++result;
        } while (v >= 0x10);
    }

    if (v < 8)
        return v;

    return (result << 3) + 8 | (v - 8);
}
}   // namespace f4m_141a2b9f0

// @f4 0x141a2ba20
// hkbInternal::hks::CodeGenerator::signalError   compilersdcodegenerator.cpp:3900
namespace f4m_141a2ba30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hks_CodeGenerator_signalError(Object* apArg1)
{
    apArg1->m20->vf1();
}
}   // namespace f4m_141a2ba30

// @f4 0x141a2be80
// hkbInternal::hks::SimpleCompilerState::getCurrentLine   compilerstateinterface.cpp:67
namespace f4m_141a2be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hks_CompilerLexer_getLineNumber(void*);

void hks_SimpleCompilerState_getCurrentLine(Object* apArg1)
{
    hks_CompilerLexer_getLineNumber(apArg1->m10);
}
}   // namespace f4m_141a2be90

// @f4 0x141a2bf00
// hkbInternal::hks::SimpleCompilerState::getLastLine   compilerstateinterface.cpp:81
namespace f4m_141a2bf10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
};


int hks_SimpleCompilerState_getLastLine(Object* apArg1)
{
    return apArg1->m10->m5c;
}
}   // namespace f4m_141a2bf10

// @f4 0x141a2c2a0
// hkbInternal::hks::Preprocessor::~Preprocessor   preprocessor.cpp:74
namespace f4m_141a2c2b0 {
struct Preprocessor_141a2c2b0
{
    void* vtable;                 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;               
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* buffer;                 
    uint64_t bufferCount;         
    uint64_t unk58;
    uint64_t unk60;
};

extern void* DAT_142df7738;
extern void* DAT_142df7628;
extern void* DAT_142df6cc8;

void hks_MemoryManager_release(void* allocator, void* buffer, uint64_t byteCount, int tag);
void hks_HksDynamicDestructVector_dtor_3(void* object);

void hks_Preprocessor_dtor(Preprocessor_141a2c2b0* self)
{
    void* buffer = self->buffer;
    self->vtable = &DAT_142df7738;
    if (buffer != 0)
    {
        void* allocator = *(void**)((uint8_t*)self->unk08 + 0x10);
        hks_MemoryManager_release(allocator, buffer, self->bufferCount << 3, 0x23);
        self->buffer = 0;
    }
    hks_HksDynamicDestructVector_dtor_3((uint8_t*)self + 0x60);
    self->vtable20 = &DAT_142df7628;
    self->vtable = &DAT_142df6cc8;
}
}   // namespace f4m_141a2c2b0

// @f4 0x141a2c310
// hkbInternal::hks::Preprocessor::getCompiledFunction   preprocessor.cpp:520
namespace f4m_141a2c320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
};


void hks_Preprocessor_getCompiledFunction(Object* apArg1)
{
    apArg1->m18->vf146();
}
}   // namespace f4m_141a2c320

// @f4 0x141a2c330
// hkbInternal::hks::Preprocessor::setStateInterface   preprocessor.cpp:206
namespace f4m_141a2c340 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface
{
};

class Context
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498(CompilerStateInterface* state);
};

class Preprocessor
{
public:
    uint8_t unknown000[0x10];
    CompilerStateInterface* state;
    Context* context;
};

}
}

hkbInternal::hks::CompilerStateInterface* hks_Preprocessor_setStateInterface(
    hkbInternal::hks::Preprocessor* object,
    hkbInternal::hks::CompilerStateInterface* state)
{
    hkbInternal::hks::CompilerStateInterface* previous = object->state;
    object->state = state;
    object->context->unknown498(state);
    return previous;
}
}   // namespace f4m_141a2c340

// @f4 0x141a2c360
// hkbInternal::hks::Preprocessor::Action::init   preprocessor.cpp:83
namespace f4m_141a2c370 {
typedef uint64_t (*Callback1R)(uint64_t);

void Preprocessor_Action_init(uint32_t *argument1,uint32_t argument2,int64_t *argument3)
{
  uint32_t value1;
  uint64_t *value2;

  *argument1 = argument2;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value1;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value1;
  value2 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value2;
  *(uint64_t *)(argument1 + 6) = value2[1];
  return;
}
}   // namespace f4m_141a2c370

// @f4 0x141a2dda0
// hkbInternal::hks_next_placeholder   vm-core.cpp:164
namespace f4m_141a2ddb0 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int hkbInternal_hks_next_placeholder_2()
{
    return 0;
}
}   // namespace f4m_141a2ddb0

// @f4 0x141a32490
// hkbInternal::hks::Serializer::readCharacter   serializer.cpp:584
namespace f4m_141a324a0 {
namespace hkbInternal { namespace hks { class Serializer { public: const char* nextCharacter(); }; }}

const char* hks_Serializer_readCharacter(void*, hkbInternal::hks::Serializer* input, size_t* length)
{
    *length = 1;
    return input->nextCharacter();
}
}   // namespace f4m_141a324a0

// @f4 0x141a324f0
// hkbInternal::hks::Serializer::renewReadBuffer   serializer.cpp:603
namespace f4m_141a32500 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t);

void hks_Serializer_renewReadBuffer(uint64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback3R)(argument1[1]))((uint64_t)(*argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1 + 7));
  argument1[8] = 0;
  argument1[6] = value1;
  if (value1 == 0) {
    hkbInternal_hksi_luaL_error((uint64_t)(*argument1), (uint64_t)("Error reading from buffer"));
    return;
  }
  return;
}
}   // namespace f4m_141a32500

// @f4 0x141a32540
// hkbInternal::hks::Serializer::write   serializer.cpp:615
namespace f4m_141a32550 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t);

void hks_Serializer_write(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  int value1;

  value1 = (int32_t)(((Callback4R)(argument1[2]))((uint64_t)(*argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1[4])));
  if (value1 == 0) {
    return;
  }
  hkbInternal_hksi_luaL_error((uint64_t)(*argument1), (uint64_t)("Error writing to file"));
  return;
}
}   // namespace f4m_141a32550

// @f4 0x141a32780
// hkbInternal::hks::Serializer::unpersistNil   serializer.cpp:145
namespace f4m_141a32790 {
void hks_Serializer_unpersistNil(int64_t *argument1)
{
  int64_t value1;
  uint32_t *value2;

  value1 = *argument1;
  value2 = *(uint32_t **)(value1 + 0x48);
  *value2 = 0;
  *(uint32_t **)(value1 + 0x48) = value2 + 4;
  return;
}
}   // namespace f4m_141a32790

// @f4 0x141a347e0
// hkbInternal::hks::Visitor::visit   heapvisitor.cpp:27
namespace f4m_141a347f0 {
void hks_Visitor_visit_item();

void hks_Visitor_visit(void)
{
    hks_Visitor_visit_item();
    return;
}
}   // namespace f4m_141a347f0

// @f4 0x141a34910
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:43
namespace f4m_141a34920 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};


void hks_Visitor_visit_children_2(Object2* apArg1, Object* apArg2)
{
    void* value2 = apArg2->m20;
    if (apArg2->m20 == &apArg2->m10)
    {
        void* value = apArg2->m20;
        apArg1->vf62(apArg2->m20);
        apArg1->vf101(value);
        apArg1->vf23(value);
        apArg1->vf140(value);
        value2 = value;
    }
}
}   // namespace f4m_141a34920

// @f4 0x141a34980
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:58
namespace f4m_141a34990 {
namespace hkbInternal {
namespace hks {

class InternString;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(InternString* obj);
};

}
}

// The base visitor does not descend into interned strings.
// src: PC_PDB_2019 0x141a34990
void hkbInternal::hks::Visitor::visit_children(InternString* obj)
{
}
}   // namespace f4m_141a34990

// @f4 0x141a34e80
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:175
namespace f4m_141a34e90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hks_Visitor_visit_item_5(void*, void*);

void hks_Visitor_visit_children_5(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_5(apArg1, apArg2->m8);
}
}   // namespace f4m_141a34e90

// @f4 0x141a34f90
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:188
namespace f4m_141a34fa0 {
struct ItemList_141a34fa0 {
    uint8_t* data;
    uint64_t count;
};

struct Processor_141a34fa0 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8(void* item);
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0(void* item);
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328(void* item);
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460(void* item);
};

void hks_Visitor_visit_children_7(Processor_141a34fa0* processor, ItemList_141a34fa0* list)
{
    for (uint64_t i = 0; i < list->count; ++i)
    {
        void* item = list->data + i * 0x10;
        processor->unk1f0(item);
        processor->unk328(item);
        processor->unk0b8(item);
        processor->unk460(item);
    }
}
}   // namespace f4m_141a34fa0

// @f4 0x141a35390
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:231
namespace f4m_141a353a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void hks_Visitor_visit_item(void*, void*);
void hks_Visitor_visit_item_9(void*, void*);

void hks_Visitor_visit_children_8(Object2* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item(apArg1, apArg2->m0);
    apArg1->vf62(&apArg2->m8);
    apArg1->vf101(&apArg2->m8);
    apArg1->vf23(&apArg2->m8);
    apArg1->vf140(&apArg2->m8);
    hks_Visitor_visit_item_9(apArg1, apArg2->m18);
    hks_Visitor_visit_item_9(apArg1, apArg2->m20);
}
}   // namespace f4m_141a353a0

// @f4 0x141a35420
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:241
namespace f4m_141a35430 {
namespace hkbInternal {
namespace hks {

class MemoryManager;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(MemoryManager& obj);
};

}
}

// The base visitor does not descend into the memory manager.
// src: PC_PDB_2019 0x141a35430
void hkbInternal::hks::Visitor::visit_children(MemoryManager& obj)
{
}
}   // namespace f4m_141a35430

// @f4 0x141a35800
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:313
namespace f4m_141a35810 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject)
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

}
}

// The base visitor does not descend into arrays.
// src: PC_PDB_2019 0x141a35810
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::Method::Array<hkbInternal::HksObject>& obj)
{
}
}   // namespace f4m_141a35810

// @f4 0x141a35810
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:320
namespace f4m_141a35820 {
namespace hkbInternal {

struct hksInstruction;

namespace hks {

struct Method {
    template <class T>
    struct Array;
};

struct Visitor {
    virtual void visit_children(Method::Array<const hkbInternal::hksInstruction>& obj);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35820
void hkbInternal::hks::Visitor::visit_children(
    hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction>&)
{
}
}   // namespace f4m_141a35820

// @f4 0x141a35820
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:326
namespace f4m_141a35830 {
// src: PC_PDB_2019 0x141a35830
// hkbInternal::hks::Visitor::visit_children, virtual function slot 19.
// The default implementation visits nothing.

namespace hkbInternal {

struct HksObject;

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

void Visitor::visit_children(Method::Array<hkbInternal::HksObject>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a35830

// @f4 0x141a359a0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:354
namespace f4m_141a359b0 {
namespace hkbInternal {
namespace hks {

struct CallStack {
    struct ActivationRecord {
        // src: PC_PDB_2019 0x141a359b0
    };
};

class Visitor {
public:
    virtual void visit_children(CallStack::ActivationRecord&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a359b0
void hkbInternal::hks::Visitor::visit_children(CallStack::ActivationRecord&) {}
}   // namespace f4m_141a359b0

// @f4 0x141a35a40
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:369
namespace f4m_141a35a50 {
void hks_Visitor_visit_item_10(void* self);
void hks_Visitor_visit_item_11(void* self);
void hks_Visitor_visit_item_12(void* self);
void hks_Visitor_visit_item_13(void* self);
void hks_Visitor_visit_item_14(void* self);

void hks_Visitor_visit_children_15(void* self, int* mode)
{
    switch (*mode)
    {
    case 5:  hks_Visitor_visit_item_13(self); break;
    case 7:  hks_Visitor_visit_item_14(self); break;
    case 8:  hks_Visitor_visit_item_12(self); break;
    case 9:  hks_Visitor_visit_item_11(self); break;
    case 10: hks_Visitor_visit_item_10(self); break;
    }
}
}   // namespace f4m_141a35a50

// @f4 0x141a35a80
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:382
namespace f4m_141a35a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void hks_Visitor_visit_item(void*, void*);
void hks_Visitor_visit_item_4(void*, void*);

void hks_Visitor_visit_children_16(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item(apArg1, apArg2->m8);
    hks_Visitor_visit_item_4(apArg1, apArg2->m18);
}
}   // namespace f4m_141a35a90

// @f4 0x141a35ac0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:388
namespace f4m_141a35ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hks_Visitor_visit_item_5(void*, void*);

void hks_Visitor_visit_children_17(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_5(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35ad0

// @f4 0x141a35ad0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:393
namespace f4m_141a35ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hks_Visitor_visit_item_15(void*, void*);

void hks_Visitor_visit_children_18(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_15(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35ae0

// @f4 0x141a35ae0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:398
namespace f4m_141a35af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hks_Visitor_visit_item_16(void*, void*);

void hks_Visitor_visit_children_19(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_16(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35af0

// @f4 0x141a35af0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:403
namespace f4m_141a35b00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hks_Visitor_visit_item_7(void*, void*);

void hks_Visitor_visit_children_20(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_7(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35b00

// @f4 0x141a35bf0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:416
namespace f4m_141a35c00 {
// src: PC_PDB_2019 0x141a35c00
// hkbInternal::hks::Visitor::visit_children, virtual function slot 7.
// The default implementation visits nothing.

namespace hkbInternal {

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<unsigned int>& obj);
};

void Visitor::visit_children(Method::Array<unsigned int>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a35c00

// @f4 0x141a35cf0
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:454
namespace f4m_141a35d00 {
struct ItemList_141a35d00 {
    uint32_t count;
    uint32_t unk04;
    void* items;
};

struct Processor_141a35d00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158(void* item);
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290(void* item);
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8(void* item);
};

void hks_Visitor_visit_children_23(Processor_141a35d00* processor, ItemList_141a35d00* list)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        void* item = (uint8_t*)list->items + ((uint64_t)i << 4);
        processor->unk158(item);
        processor->unk290(item);
        processor->unk20(item);
        processor->unk3c8(item);
    }
}
}   // namespace f4m_141a35d00

// @f4 0x141a35d80
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:463
namespace f4m_141a35d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hks_Visitor_visit_item_3(void*, void*);

void hks_Visitor_visit_children_24(void* apArg1, Object* apArg2)
{
    hks_Visitor_visit_item_3(apArg1, apArg2->m0);
}
}   // namespace f4m_141a35d90

// @f4 0x141a36670
// hkbInternal::hks::HeapVisualizer::print_object_start   heapvisualizer.cpp:36
namespace f4m_141a36680 {
void hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hks_HeapVisualizer_print_object_start(void* apArg1, void* apArg2, void* apArg3)
{
    hks_HeapVisualizer_write(apArg1, "\011<object address=\"%p\" type=\"%s\" >\012", apArg2, apArg3);
}
}   // namespace f4m_141a36680

// @f4 0x141a36690
// hkbInternal::hks::HeapVisualizer::print_field_link   heapvisualizer.cpp:41
namespace f4m_141a366a0 {
extern const char DAT_142dfa3e0[];
extern const char DAT_142dfa3e8[];

void hks_HeapVisualizer_write(void* context, const char* format, int value, void* arg, const char* boolText);

void hks_HeapVisualizer_print_field_link(void* context, int value, void* arg, bool flag)
{
    const char* boolText = flag ? "true" : "false";
    hks_HeapVisualizer_write(context, DAT_142dfa3e0, value, arg, boolText);
}
}   // namespace f4m_141a366a0

// @f4 0x141a366d0
// hkbInternal::hks::HeapVisualizer::print_link   heapvisualizer.cpp:47
namespace f4m_141a366e0 {
void hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hks_HeapVisualizer_print_link(void* apArg1, void* apArg2, void* apArg3)
{
    hks_HeapVisualizer_write(apArg1, "\011\011<link destination=\"%p\" label=\"%s\" />\012", apArg2, apArg3);
}
}   // namespace f4m_141a366e0

// @f4 0x141a36a60
// hkbInternal::hks::prepareLError   vm-aux.cpp:491
namespace f4m_141a36a70 {
void hkbInternal_hks_hksi_prepareLError();

void hkbInternal_hks_prepareLError(void)
{
    hkbInternal_hks_hksi_prepareLError();
    return;
}
}   // namespace f4m_141a36a70

// @f4 0x141a36f00
// hkbInternal::hks::base_dofile   lib-base.cpp:282
namespace f4m_141a36f10 {
struct State_141a3d050;

struct Container_141a36f10 {
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};
void* hkbInternal_luaL_checklstring(State_141a3d050*,uint32_t,uint32_t);
int hkbInternal_luaL_loadfile(Container_141a36f10* self, void* data);
void hkbInternal_lua_error(Container_141a36f10* self);
void hkbInternal_lua_call(Container_141a36f10* self, int index, int count);

int64_t hkbInternal_hks_base_dofile(Container_141a36f10* self)
{
    void* data = 0;
    int64_t count = (self->begin - self->end) >> 4;
    if ((int)count > 0)
    {
        data = hkbInternal_luaL_checklstring((State_141a3d050*)self, 1, 0);
        uint8_t* p = self->begin;
        uint8_t* end = self->end;
        while (p < end)
        {
            *(int*)p = 0;
            p += 0x10;
        }
        self->begin = end;
    }

    if (hkbInternal_luaL_loadfile(self, data))
        hkbInternal_lua_error(self);

    hkbInternal_lua_call(self, 0, -1);

    return (self->begin - self->end) >> 4;
}
}   // namespace f4m_141a36f10

// @f4 0x141a36fa0
// hkbInternal::hks::base_loadfile   lib-base.cpp:301
namespace f4m_141a36fb0 {
namespace hkbInternal
{
    struct lua_State;

    const char* luaL_optlstring(lua_State* s, int arg, const char* def, size_t* len);
    int luaL_error(lua_State* s, const char* message, ...);

    int hkbInternal_luaL_loadfile(lua_State* s, const char* text);
}

namespace hkbInternal
{
    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_chunkId;
            uint64_t m_chunkSize;
        };

        struct CallStack
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };

        struct HksObject
        {
            uint32_t type;
            uint32_t meta;
            uint64_t value;
        };

        struct ApiStack
        {
            HksObject* top;
        };
    }

    struct lua_State
    {
        hks::ChunkHeader base;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    namespace hks
    {
        int base_loadfile(lua_State* s);
    }
}

// src: PC_PDB_2019 0x141a36fb0
int hkbInternal::hks::base_loadfile(hkbInternal::lua_State* s)
{
    const char* text = hkbInternal::luaL_optlstring(s, 1, 0, 0);
    if (text == 0)
        return hkbInternal::luaL_error(s, "Filename not provided to loadfile(). The Havok Script VM does not support getting the name from STDIN.");

    if (hkbInternal::hkbInternal_luaL_loadfile(s, text) != 0)
    {
        hkbInternal::hks::HksObject* top = s->m_apistack.top;
        hkbInternal::hks::HksObject* next = top + 1;
        top->type = 0;
        s->m_apistack.top = next;

        std::swap(next[-1], next[-2]);

        s->m_apistack.top = next;
        return 2;
    }
    return 1;
}
}   // namespace f4m_141a36fb0

// @f4 0x141a37030
// hkbInternal::hks::base_loadstring   lib-base.cpp:690
namespace f4m_141a37040 {
namespace hkbInternal {

struct lua_State {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    struct Slot* top;
};

struct Slot {
    unsigned int type;
    unsigned int pad4;
    uint64_t value;
};

const char* luaL_checklstring(lua_State* L, int n, uint64_t* len);
const char* luaL_optlstring(lua_State* L, int n, const char* def, uint64_t* len);
int luaL_loadbuffer(lua_State* L, const char* buf, uint64_t size, const char* name);

namespace hks {

// src: PC_PDB_2019 0x141a37040
int base_loadstring(lua_State* L)
{
    uint64_t len = 0;
    const char* text = luaL_checklstring(L, 1, &len);
    const char* name = luaL_optlstring(L, 2, text, 0);
    if (luaL_loadbuffer(L, text, len, name) != 0)
    {
        Slot* p = L->top;
        p->type = 0;
        Slot* hi = p + 1;
        L->top = hi;
        uint64_t* w = (uint64_t*)hi;
        uint64_t a = w[-4];
        uint64_t d = w[-1];
        uint64_t c = w[-2];
        w[-2] = a;
        uint64_t b = w[-3];
        w[-1] = b;
        w[-4] = c;
        w[-3] = d;
        L->top = hi;
        return 2;
    }
    return 1;
}

}
}
}   // namespace f4m_141a37040

// @f4 0x141a370e0
// hkbInternal::hks::base_print   lib-base.cpp:402
namespace f4m_141a370f0 {
namespace hkbInternal {
typedef struct {
    unsigned __int64 value;
    unsigned __int64 type;
} HksObject;
typedef struct {
    char pad0[0x48];
    unsigned char* top;
    unsigned char* base;
    char pad1[0x18];
    HksObject globals;
} lua_State;

void hksi_lua_pushlstring(lua_State*, char const*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
void hksi_lua_pushvalue(lua_State*, int);
char const* hks_obj_tolstring(lua_State*, HksObject*, unsigned __int64*);
int luaL_argerror(lua_State*, int, char const*);
extern "C" void hkbInternal_lua_call(lua_State*, int, int);
extern "C" {
extern char DAT_142df3f10[];
extern char DAT_142c57b00[];
extern char DAT_142ca0304[];
extern char DAT_142c55330[];
extern char DAT_142dfb358[];
extern void (*const imp_printf)(char const*, ...);
}

namespace hks {
// src: PC_PDB_2019 0x141a370f0
int base_print(lua_State* s) {
    int index = 1;
    int count = (int)((s->top - s->base) >> 4);
    if (count >= index) {
        do {
            HksObject key = s->globals;
            hksi_lua_pushlstring(s, DAT_142df3f10, 8);
            HksObject current = *(HksObject*)(s->top - 0x10);
            HksObject value = hks_obj_getfield(s, key, current);
            unsigned char* top = s->top;
            *(HksObject*)(top - 0x10) = value;
            s->top = top;
            hksi_lua_pushvalue(s, index);
            hkbInternal_lua_call(s, 1, 1);
            unsigned char* item = s->top - 0x10;
            if (item < s->base)
                goto argerror;
            char const* text = hks_obj_tolstring(s, (HksObject*)item, 0);
            if (!text)
                goto argerror;
            imp_printf(DAT_142c57b00, text);
            if (index < count)
                imp_printf(DAT_142ca0304);
            ++index;
        } while (index <= count);
    }
    imp_printf(DAT_142c55330);
    return 0;
argerror:
    return luaL_argerror(s, index, DAT_142dfb358);
}
}
}
}   // namespace f4m_141a370f0

// @f4 0x141a37210
// hkbInternal::hks::base_newproxy   lib-base.cpp:64
namespace f4m_141a37220 {
// Havok Script (hks) base library: newproxy, after Lua 5.1's lbaselib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TUSERDATA = 7
    };

    void* lua_newuserdata(lua_State* L, size_t sz);
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hks_obj_getmetatable(lua_State* L, const HksObject* o, HksObject* res);
    int hks_obj_setmetatable(lua_State* L, const HksObject* o, const HksObject* mt);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TBOOLEAN)
            return 0;
        return 1;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }

    __forceinline int hksi_lua_isuserdata(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return t == LUA_TUSERDATA || t == LUA_TLIGHTUSERDATA;
    }

    __forceinline int hksi_lua_getmetatable(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        HksObject* top = L->m_top;
        if (!hks_obj_getmetatable(L, o, top))
            return 0;
        L->m_top = top + 1;
        return 1;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= top)
            return;
        hks_obj_setmetatable(L, o, top - 1);
        L->m_top -= 1;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }
}

// src: PC_PDB_2019 0x141a37220
int hkbInternal_hks_base_newproxy(hkbInternal::lua_State* L)   // newproxy
{
    using namespace hkbInternal;
    if (hksi_lua_gettop(L) > 0)
    {
        hksi_lua_settop(L, 1);
        lua_newuserdata(L, 1);   // create proxy
        if (hksi_lua_isboolean(L, 1))
        {
            if (!hksi_lua_toboolean(L, 1))
                goto done;   // no metatable
            lua_createtable(L, 5, 5);   // a new metatable
            hksi_lua_setmetatable(L, 2);
        }
        else if (hksi_lua_isuserdata(L, 1) && hksi_lua_getmetatable(L, 1))
            hksi_lua_setmetatable(L, 2);
done:
        hksi_lua_remove(L, 1);
        return 1;
    }
    lua_newuserdata(L, 1);   // create proxy
    return 1;
}
}   // namespace f4m_141a37220

// @f4 0x141a37370
// hkbInternal::hks::base_setfenv   lib-base.cpp:95
namespace f4m_141a37380 {
// src: PC_PDB_2019 0x141a37380 hkbInternal::hks::base_setfenv
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
struct lua_Debug { char data[0x250]; }; // src: reasoned (frame size)
void luaL_checkany(lua_State* s, int narg);
void hkbInternal_luaL_checktype(lua_State* s, int narg, int t);          // luaL_checktype
float hks_obj_tonumber(lua_State* s, const HksObject* o);
int luaL_checkinteger(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);
int hkbInternal_lua_getstack(lua_State* s, int level, lua_Debug* ar);  // lua_getstack (folded symbol)
int hkbInternal_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar); // lua_getinfo (folded symbol)
int luaL_error(lua_State* s, const char* fmt, ...);
int hks_obj_setfenv(lua_State* s, const HksObject* o, const HksObject* env);
namespace hks {
#pragma float_control(except, off)
#pragma float_control(precise, off)
static inline int lua_type1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? (int)(o->t & 0xf) : -1;
}
static inline float lua_tonumber1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? hks_obj_tonumber(s, o) : 0.0f;
}
int hkbInternal_hks_base_setfenv(lua_State* s)
{
  luaL_checkany(s, 1);
  hkbInternal_luaL_checktype(s, 2, 5);
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  if (lua_type1(s) == 3) {
    float f = lua_tonumber1(s);
    if (f == 0.0f) {
      HksObject* top = s->m_top;
      top->v = (unsigned long long)s;
      top->t = 8;
      s->m_top = top + 1;
      HksObject* p = s->m_top;
      *(p - 3) = *(p - 1);
      s->m_top = p - 1;
      if (s->m_top - 2 >= s->m_base) hks_obj_setfenv(s, s->m_top - 2, s->m_top - 1);
      s->m_top--;
      return 0;
    }
    int level = luaL_checkinteger(s, 1);
    luaL_argcheck(s, level >= 0, 1, "level must be non-negative");
    lua_Debug ar;
    if (hkbInternal_lua_getstack(s, level, &ar) == 0)
      return luaL_error(s, "Invalid level %d", level);
    hkbInternal_lua_getinfo(s, "f", &ar);
    HksObject* t = s->m_top - 1;
    *s->m_base = *t;
    s->m_top = t;
  }
  if (s->m_base < s->m_top) hks_obj_setfenv(s, s->m_base, s->m_top - 1);
  s->m_top--;
  return 1;
}
}
}
}   // namespace f4m_141a37380

// @f4 0x141a37520
// hkbInternal::hks::base_getfenv   lib-base.cpp:128
namespace f4m_141a37530 {
extern char DAT_142dfb1e4;
extern char DAT_142dfb200;

struct HksObject_141a37530 {
    uint32_t unk00;      
    uint32_t unk04;      
    void* unk08;         
};

struct LuaState_141a37530 {
    void* unk00;         
    void* unk08;         
    void* unk10;         
    void* unk18;         
    void* unk20;         
    void* unk28;         
    void* unk30;         
    void* unk38;         
    void* unk40;         
    HksObject_141a37530* top;    
    HksObject_141a37530* base;   
};

struct Debug_141a37530 {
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
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint64_t unke0;   
    uint64_t unke8;   
    uint64_t unkf0;   
    uint64_t unkf8;   
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
};

int hkbInternal_hks_obj_isnumber(LuaState_141a37530* state, const HksObject_141a37530* object);
float hkbInternal_hks_obj_tonumber(LuaState_141a37530* state, const HksObject_141a37530* object);
void hkbInternal_luaL_argcheck(LuaState_141a37530* state, int condition, int argument, const char* message);
int hkbInternal_lua_getstack(LuaState_141a37530* state, int level, Debug_141a37530* debug);
int hkbInternal_luaL_error(LuaState_141a37530* state, const char* format, ...);
int hkbInternal_lua_getinfo(LuaState_141a37530* state, const char* what, Debug_141a37530* debug);
void hkbInternal_hks_obj_getfenv(LuaState_141a37530* state, const HksObject_141a37530* source, HksObject_141a37530* target);

// src: PC_PDB_2019 0x141a37530
namespace hkbInternal { namespace hks {
int base_getfenv(LuaState_141a37530* state);
}}

int hkbInternal::hks::base_getfenv(LuaState_141a37530* state)
{
    Debug_141a37530 debug;
    int level = 0;

    int count = static_cast<int>(state->top - state->base);
    if (count > 0)
    {
        if (state->base >= state->top)
            goto noNumber;
        if (!hkbInternal_hks_obj_isnumber(state, state->base))
            goto noNumber;

        if (state->base >= state->top)
            level = 0;
        else
            level = static_cast<int>(hkbInternal_hks_obj_tonumber(state, state->base));

        HksObject_141a37530* start = state->top;
        HksObject_141a37530* finish = state->base;
        while (start < finish)
        {
            start->unk00 = 0;
            ++start;
        }
        state->top = finish;

        if (level == 0)
        {
            finish->unk08 = state;
            finish->unk00 = 8;
            state->top = finish + 1;
            goto pushResult;
        }

        hkbInternal_luaL_argcheck(state, level >= 0, 1, "level must be non-negative");
        if (!hkbInternal_lua_getstack(state, level, &debug))
            return hkbInternal_luaL_error(state, "invalid level %d", level);
        hkbInternal_lua_getinfo(state, &DAT_142dfb1e4, &debug);

        HksObject_141a37530* last = state->top - 1;
        if (last < state->base)
            goto pushResult;
        if ((last->unk00 & 0xf) != 0)
            goto pushResult;
        return hkbInternal_luaL_error(state, &DAT_142dfb200, level);

    noNumber:
        {
            HksObject_141a37530* base = state->base;
            HksObject_141a37530* top = state->top;
            if (top > base && (base->unk00 & 0xf) == 9)
                goto pushResult;
            HksObject_141a37530* scan = top;
            while (scan < base)
            {
                scan->unk00 = 0;
                ++scan;
            }
            HksObject_141a37530* slot = base;
            slot->unk08 = state;
            slot->unk00 = 8;
            state->top = slot + 1;
            goto pushResult;
        }
    }
    else
    {
        if (!hkbInternal_lua_getstack(state, 1, &debug))
            return hkbInternal_luaL_error(state, "Invalid level");
        hkbInternal_lua_getinfo(state, &DAT_142dfb1e4, &debug);
    }

pushResult:
    {
        HksObject_141a37530* base = state->base;
        HksObject_141a37530* top = state->top;
        if (base >= top)
        {
            HksObject_141a37530* slot = top;
            slot->unk00 = 0;
            state->top = slot + 1;
        }
        else
        {
            hkbInternal_hks_obj_getfenv(state, base, top);
            state->top = top + 1;
        }
    }
    return 1;
}
}   // namespace f4m_141a37530

// @f4 0x141a37810
// hkbInternal::hks::base_setmetatable   lib-base.cpp:198
namespace f4m_141a37820 {
namespace hkbInternal {

struct HksObject { uint32_t type; uint32_t pad; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);
void luaL_argcheck(lua_State* L, int cond, int arg, const char* msg);
int luaL_error(lua_State* L, const char* fmt, ...);
int luaL_getmetafield(lua_State* L, int obj, const char* name);
void hksL_checktable(lua_State* L, int idx);

extern const char DAT_142dfb258[];
extern const char DAT_142dfb248[];
extern const char DAT_142dfb278[];

namespace hks {

static inline bool istable(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && ((o->type & 0xf) == 5 || (o->type & 0xf) == 0xc);
}
static inline bool isstruct(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0xc;
}
static inline bool isnil(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0;
}

// src: PC_PDB_2019 0x141a37820
int base_setmetatable(lua_State* L)
{
    hksL_checktable(L, 1);
    luaL_argcheck(L, istable(L, 2) || isstruct(L, 2) || isnil(L, 2), 2, DAT_142dfb258);
    if (luaL_getmetafield(L, 1, DAT_142dfb248))
        return luaL_error(L, DAT_142dfb278);
    HksObject* newtop = L->stack + 2;
    HksObject* t = L->top;
    while (t < newtop)
    {
        t->type = 0;
        t++;
    }
    L->top = newtop;
    if (L->stack < newtop)
    {
        hks_obj_setmetatable(L, L->stack, newtop - 1);
        L->top--;
    }
    return 1;
}

}
}
}   // namespace f4m_141a37820

// @f4 0x141a37900
// hkbInternal::hks::base_collectgarbage   lib-base.cpp:220
namespace f4m_141a37910 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: base_collectgarbage
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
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
		hkbInternal::HksObject* __restrict alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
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
		unsigned int m_mask;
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

namespace hkbInternal {
	int luaL_checkoption(hkbInternal::lua_State * s, int narg, char const * def, char const * const * const lst);
	int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
	int lua_gc(hkbInternal::lua_State * s, int what, int data);
}
extern char const * const s_gcnames[];
extern const int s_gctypes[];
// ref: Lua 5.1.5 lbaselib.c luaB_collectgarbage (MIT), the base of Havok Script
namespace hkbInternal { namespace hks {
int base_collectgarbage(hkbInternal::lua_State* s)
{
	int o = hkbInternal::luaL_checkoption(s, 1, "collect", s_gcnames);
	int ex = hkbInternal::luaL_optinteger(s, 2, -1);
	int res = hkbInternal::lua_gc(s, s_gctypes[o], ex);
	switch (s_gctypes[o])
	{
	case 3:
	{
		HksObject* t = s->m_apistack.top;
		float v = (float)res + (float)hkbInternal::lua_gc(s, 4, 0) * 0.0009765625f;
		t = s->m_apistack.top;
		t->t = 3;
		t->v.number = v;
		s->m_apistack.top = t + 1;
		return 1;
	}
	case 0x5:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 1;
		t->v.boolean = res != 0;
		s->m_apistack.top = t + 1;
		return 1;
	}
	default:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 3;
		t->v.number = (float)res;
		s->m_apistack.top = t + 1;
		return 1;
	}
	}
}
}}
}   // namespace f4m_141a37910

// @f4 0x141a37a10
// hkbInternal::hks::base_error   lib-base.cpp:243
namespace f4m_141a37a20 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};

struct lua_State {
    char m_header[0x48];
    ApiStack m_apistack;
};

}  // namespace hkbInternal

using namespace hkbInternal;

extern "C" { extern const char DAT_142c55320[]; }
int hkbInternal_luaL_optinteger(lua_State* s, int aiArg, int aiDefault);
void hkbInternal_luaL_where(lua_State* s, int aiLevel);
HksObject hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* apStr, unsigned long long auiLen, unsigned int auiHash);
void hkbInternal_hks_traceback(lua_State* s, lua_State* s2, int aiLevel, int aiMax);
void hkbInternal_lua_concat(lua_State* s, int aiNum);
int hkbInternal_lua_error(lua_State* s);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a37a20
int base_error(lua_State* s);

} }

// src: PC_PDB_2019 0x141a37a20
int hkbInternal::hks::base_error(lua_State* s)
{
    int level = hkbInternal_luaL_optinteger(s, 2, 1);
    HksObject* newTop = s->m_apistack.m_bottom + 1;
    for (HksObject* p = s->m_apistack.m_top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.m_top = newTop;
    if (level > 0 && s->m_apistack.m_bottom < newTop && (s->m_apistack.m_bottom->t & 0xf) - 3 <= 1) {
        hkbInternal_luaL_where(s, level);
        HksObject* top = s->m_apistack.m_top;
        HksObject moved = top[-1];
        long long count = (int)(top - s->m_apistack.m_bottom);
        HksObject* p = top;
        if (count > 1) {
            long long i = count - 1;
            do { p[-1] = p[-2]; --p; } while (--i);
        }
        (top - count)[0] = moved;
        s->m_apistack.m_top = top;
        HksObject str = hkbInternal_hks_obj_newlstringhashed(s, &DAT_142c55320[0x10], 1, 0x6b36abba);
        HksObject* pushTop = s->m_apistack.m_top;
        *pushTop = str;
        s->m_apistack.m_top = pushTop + 1;
        hkbInternal_hks_traceback(s, s, level - 1, 10);
        hkbInternal_lua_concat(s, 4);
    }
    return hkbInternal_lua_error(s);
}
}   // namespace f4m_141a37a20

// @f4 0x141a37b70
// hkbInternal::hks::base_pcall   lib-base.cpp:260
namespace f4m_141a37b80 {
namespace hkbInternal
{
	struct HksObject
	{
		int t;
		int pad04;
		union
		{
			void* v;
			int b;
		};
	};

	struct lua_State
	{
		unsigned char pad00[0x48];
		HksObject* m_top;
		HksObject* m_base;
	};

	void luaL_checkany(lua_State* s, int narg);

	// hksi_lua_pcall (the map names this address lua_pushvfstring; identical code was folded there).
	int hkbInternal_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

	__forceinline int lua_gettop(lua_State* s)
	{
		return static_cast<int>(s->m_top - s->m_base);
	}

	__forceinline void lua_pushboolean(lua_State* s, int b)
	{
		HksObject* top = s->m_top;
		top->t = 1;
		top->b = (b != 0);
		s->m_top = top + 1;
	}

	// The inline form of lua_insert(s, 1).
	__forceinline void InsertAtBottom(lua_State* s)
	{
		HksObject* top = s->m_top;
		HksObject* p = top - 1;
		HksObject value = *p;
		__int64 n = lua_gettop(s);
		for (__int64 i = n; i > 1; --i)
		{
			HksObject* q = p - 1;
			*p = *q;
			p = q;
		}
		top[-n] = value;
		s->m_top = top;
	}

	namespace hks
	{
		int base_pcall(lua_State* s);
	}
}

// src: PC_PDB_2019 0x141a37b80
int hkbInternal::hks::base_pcall(lua_State* s)
{
	const int nargs = lua_gettop(s) - 1;
	luaL_checkany(s, 1);
	const int status = hkbInternal_lua_pcall(s, nargs, -1, 0);
	int ok = (status == 0);
	lua_pushboolean(s, ok);
	InsertAtBottom(s);
	return lua_gettop(s);
}
}   // namespace f4m_141a37b80

// @f4 0x141a37c40
// hkbInternal::hks::base_xpcall   lib-base.cpp:270
namespace f4m_141a37c50 {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
    int boolean;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { kNilType = 0, kBooleanType = 1 };

void luaL_checkany(lua_State* s, int index);
int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

namespace hks
{
// src: PC_PDB_2019 0x141a37c50
int base_xpcall(lua_State* s)
{
    luaL_checkany(s, 2);
    HksObject* end = s->m_apistack.base + 2;
    for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
        slot->t = kNilType;
    s->m_apistack.top = end;

    int count = static_cast<int>(end - s->m_apistack.base);
    HksObject handler = end[-1];
    for (int i = 1; i < count; ++i)
        end[-i] = end[-i - 1];
    end[-count] = handler;
    s->m_apistack.top = end;

    int success = lua_pcall(s, 0, -1, 1) == 0;
    HksObject* top = s->m_apistack.top;
    top->t = kBooleanType;
    top->v.boolean = success != 0;
    s->m_apistack.top = ++top;
    *s->m_apistack.base = top[-1];
    s->m_apistack.top = --top;
    return static_cast<int>(top - s->m_apistack.base);
}
}
}
}   // namespace f4m_141a37c50

// @f4 0x141a37e60
// hkbInternal::hks::base_load   lib-base.cpp:364
namespace f4m_141a37e70 {
struct Slot_141a37e70
{
    uint32_t kind;
    uint32_t unk04;
    uint64_t payload;
};

struct Parser_141a37e70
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
    Slot_141a37e70* cursor;
    Slot_141a37e70* input;
};

struct Pair_141a37e70
{
    uint32_t first;
    uint32_t second;
};

extern "C" char DAT_142dfb350[];
extern "C" char DAT_142c4bb83[];

extern "C" void* hkbInternal_luaL_optlstring(Parser_141a37e70* state, uint32_t mode, const char* name, uint32_t flags);
extern "C" void hkbInternal_luaL_checktype(Parser_141a37e70* state, uint32_t first, uint32_t second);
extern "C" void hkbInternal_hksi_lua_pushlstring(Parser_141a37e70* state, const char* text, uint32_t flags);
extern "C" uint32_t hkbInternal_luaL_ref(Parser_141a37e70* state, int32_t index);
extern "C" void hkbInternal_hks_base_load_reader();
extern "C" uint32_t hkbInternal_lua_load(Parser_141a37e70* state, void (*callback)(), Pair_141a37e70* pair, void* context);
extern "C" void hkbInternal_luaL_unref(Parser_141a37e70* state, int32_t index, uint32_t value);

// src: PC_PDB_2019 0x141a37e70
uint32_t hkbInternal_hks_base_load(Parser_141a37e70* state)
{
    void* context = hkbInternal_luaL_optlstring(state, 2, DAT_142dfb350, 0);
    hkbInternal_luaL_checktype(state, 1, 6);
    hkbInternal_hksi_lua_pushlstring(state, DAT_142c4bb83, 0);

    Pair_141a37e70 pair;
    pair.first = hkbInternal_luaL_ref(state, -10000);
    Slot_141a37e70* source = state->input;
    Slot_141a37e70* dest = state->cursor;
    *dest = *source;
    state->cursor = dest + 1;
    pair.second = hkbInternal_luaL_ref(state, -10000);

    uint32_t result = hkbInternal_lua_load(state, hkbInternal_hks_base_load_reader, &pair, context);
    hkbInternal_luaL_unref(state, -10000, pair.first);
    hkbInternal_luaL_unref(state, -10000, pair.second);

    if (result == 0)
        return result + 1;

    Slot_141a37e70* top = state->cursor;
    top->kind = 0;
    state->cursor = top + 1;
    Slot_141a37e70* p = top + 1;
    uint64_t a0 = *(uint64_t*)&p[-2].kind;
    uint64_t a1 = p[-2].payload;
    uint64_t b1 = p[-1].payload;
    uint64_t b0 = *(uint64_t*)&p[-1].kind;
    *(uint64_t*)&p[-1].kind = a0;
    *(uint64_t*)&p[-1].payload = a1;
    *(uint64_t*)&p[-2].kind = b0;
    *(uint64_t*)&p[-2].payload = b1;
    state->cursor = p;
    return 2;
}
}   // namespace f4m_141a37e70

// @f4 0x141a37f90
// hkbInternal::hks::base_next   lib-base.cpp:439
namespace f4m_141a37fa0 {
void hkbInternal_hksL_checktable(void*, int);
void hkbInternal_vm_intern_next(void*);

void hkbInternal_hks_base_next(void* apArg1)
{
    hkbInternal_hksL_checktable(apArg1, 1);
    hkbInternal_vm_intern_next(apArg1);
}
}   // namespace f4m_141a37fa0

// @f4 0x141a37fc0
// hkbInternal::hks::base_pairs   lib-base.cpp:445
namespace f4m_141a37fd0 {
// Havok Script base library: the pairs() helper for tables.
// src: PDB 1.10.155 (hkbInternal::hks::base_pairs)
//
// The shared headers do not define the Havok Script state yet, so this unit
// carries the small part of it the function touches (accepted, flagged).

namespace hkbInternal
{
    // A tagged Lua value. This build keeps the tag word first.
    struct TValue
    {
        int tt;
        int padding;
        void* value;
    };

    // A C closure; its upvalue array begins at offset 0x30.
    struct CClosure
    {
        unsigned char prefix[0x30];
        TValue upvalue[1];
    };

    struct lua_State
    {
        unsigned char prefix[0x48];
        TValue* top;   // 0x48
        TValue* base;  // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_REGISTRYINDEX = -10000,
        LUA_GLOBALSINDEX = -10002
    };

    // Validates that the argument at the given index is a table.
    void hksL_checktable(lua_State* L, int index);

    inline CClosure* clvalue(const TValue* object)
    {
        return static_cast<CClosure*>(object->value);
    }

    inline TValue* index2adr(lua_State* L, int idx)
    {
        if (idx > 0)
            return L->base + (idx - 1);
        if (idx > LUA_REGISTRYINDEX)
            return L->top + idx;
        idx = LUA_GLOBALSINDEX - idx;
        return &clvalue(L->base - 1)->upvalue[idx - 1];
    }

    inline void lua_pushvalue(lua_State* L, int idx)
    {
        TValue* source = index2adr(L, idx);
        TValue* top = L->top;
        *top = *source;
        L->top = top + 1;
    }

    inline void lua_pushnil(lua_State* L)
    {
        TValue* top = L->top;
        top->tt = LUA_TNIL;
        L->top = top + 1;
    }
}

int hkbInternal_hks_base_pairs(hkbInternal::lua_State* L)
{
    hkbInternal::hksL_checktable(L, 1);
    hkbInternal::lua_pushvalue(L, hkbInternal::LUA_GLOBALSINDEX - 1);
    hkbInternal::lua_pushvalue(L, 1);
    hkbInternal::lua_pushnil(L);
    return 3;
}
}   // namespace f4m_141a37fd0

// @f4 0x141a380a0
// hkbInternal::hks::base_ipairs   lib-base.cpp:468
namespace f4m_141a380b0 {
// src: PC_PDB_2019 0x141a380b0

namespace hkbInternal
{
    union HksValue
    {
        void*        p;
        double       n;
        int          i;
        unsigned int u;
    };

    struct HksObject
    {
        unsigned int t;     // +0x00
        HksValue     v;     // +0x08
    };

    struct ApiStack
    {
        HksObject* top;         // +0x00
        HksObject* base;        // +0x08
        HksObject* alloc_top;   // +0x10
        HksObject* bottom;      // +0x18
    };

    struct lua_State
    {
        char      m_unknown[0x48];
        ApiStack  m_apistack;   // +0x48
    };

    // 0x141a109f0
    void hksL_checktable(lua_State* s, int n);

    namespace hks
    {
        // Pushes the ipairs iterator, the table and 0, and reports three results.
        int base_ipairs(lua_State* s)      // 0x141a380b0
        {
            hkbInternal::hksL_checktable(s, 1);

            ApiStack&  st = s->m_apistack;
            const HksObject* fn = (const HksObject*)((const char*)st.base[-1].v.p + 0x30);

            HksObject* p = st.top;
            *p = *fn;
            st.top = p + 1;

            HksObject* t = st.top;
            t[0] = *st.base;
            t[1].v.i = 0;
            t[1].t = 3;
            st.top = t + 2;
            return 3;
        }
    }
}
}   // namespace f4m_141a380b0

// @f4 0x141a38110
// hkbInternal::hks::base_type   lib-base.cpp:478
namespace f4m_141a38120 {
// src: PC_PDB_2019 0x141a38120
namespace hkbInternal {
struct HksObject { unsigned long long a; unsigned long long b; };
struct HksGlobal { char pad[0x208]; HksObject m_names[64]; };
struct lua_State {
  char pad0[0x10]; HksGlobal* m_global; char pad1[0x30]; HksObject* m_top; HksObject* m_base;
};
int luaL_argerror(lua_State* s, int narg, const char* msg);
namespace hks {
int hkbInternal_hks_base_type(lua_State* s)
{
  int type = *(unsigned int*)s->m_base & 0xf;
  if (type == -1)
    luaL_argerror(s, 1, "value expected");
  const HksObject* name = &s->m_global->m_names[type + 0x1b];
  HksObject* top = s->m_top;
  top->a = name->a;
  top->b = name->b;
  s->m_top = top + 1;
  return 1;
}
}
}
}   // namespace f4m_141a38120

// @f4 0x141a38180
// hkbInternal::hks::base_istable   lib-base.cpp:505
namespace f4m_141a38190 {
extern "C" void hkbInternal_luaL_checkany(void* s, int kind);

struct HksToken_141a38190
{
    int type;
    uint8_t pad08[4];
    int flags;
    uint8_t pad10[4];
};

struct HksStack_141a38190
{
    uint8_t pad00[0x48];
    HksToken_141a38190* top;
    HksToken_141a38190* end;
};

// src: PC_PDB_2019 0x141a38190
int base_istable(HksStack_141a38190* s)
{
    hkbInternal_luaL_checkany(s, 1);

    HksToken_141a38190* current = s->end;
    HksToken_141a38190* base = s->top;

    int tokenType;
    if (current >= base) {
        tokenType = -1;
    } else {
        int kind = current->type & 0xf;
        int adjusted = kind - 9;
        tokenType = (unsigned int)adjusted > 1 ? kind : 6;
    }

    HksToken_141a38190* destination = base - 1;
    s->top = destination;

    if (tokenType == 5 || tokenType == 0xc) {
        destination->flags = 1;
        destination->type = 1;
        s->top = destination + 1;
        return 1;
    }

    destination->flags = 0;
    destination->type = 1;
    s->top = destination + 1;
    return 1;
}
}   // namespace f4m_141a38190

// @f4 0x141a38210
// hkbInternal::hks::base_unpack   lib-base.cpp:525
namespace f4m_141a38220 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
	int type;
	char pad[0xc];
};

namespace hks {
struct CallStack {
	void growApiStack(hkbInternal::lua_State*, int);
};
}

struct lua_State {
	char pad0[0x18];
	hks::CallStack callStack;
	char pad1[0x2f];
	HksObject* top;
	const HksObject* base;
	HksObject* limit;
};

void hksL_checktable(lua_State*, int);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
int luaL_error(lua_State*, const char*, ...);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);

inline int objlen_at_base(lua_State* s)
{
	if (s->base >= s->top)
		return 0;
	return (int)hks_obj_objlen(s, s->base);
}

namespace hks {

// src: PC_PDB_2019 0x141a38220
int base_unpack(hkbInternal::lua_State* s)
{
	hksL_checktable(s, 1);
	int i = luaL_optinteger(s, 2, 1);
	int j = luaL_optinteger(s, 3, objlen_at_base(s));
	if (i > j)
		return 0;
	int n = j - i + 1;
	if (n > 0) {
		if (s->top + n > s->limit)
			s->callStack.growApiStack(s, n);
		while (i <= j) {
			HksObject* top = s->top;
			hks_obj_rawgeti(s, s->base, i, top);
			s->top = top + 1;
			++i;
		}
		return n;
	}
	return luaL_error(s, "too many results to unpack");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a38220

// @f4 0x141a38320
// hkbInternal::hks::base_assert   lib-base.cpp:552
namespace f4m_141a38330 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

int hkbInternal_hks_debugbreakpoint(void*, void*);
void* hkbInternal_luaL_checkany(void*, int);
__int64 hkbInternal_luaL_error(void*, void*);
void* hkbInternal_luaL_optlstring(void*, int, const char*, int);

__int64 hkbInternal_hks_base_assert(Object* apArg1)
{
    int value2;
    void* result;
    void* result2;
    int result3;
    result = hkbInternal_luaL_checkany(apArg1, 1);
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        if ((apArg1->m50->m0 & 0xf) != 0)
        {
            if (!((apArg1->m50->m0 & 0xf) == 1 && apArg1->m50->m8 == 0))
            {
                value2 = 1;
                goto L_3b;
            }
        }
    }
    value2 = 0;
    L_3b: ;
    result2 = hkbInternal_luaL_optlstring(apArg1, 0 + 2, "assertion failed", 0);
    if (value2 == 0)
    {
        result3 = hkbInternal_hks_debugbreakpoint(apArg1, result2);
        if (result3 == 0)
        {
            return hkbInternal_luaL_error(apArg1, result2);
        }
    }
    return ((uint8_t*)apArg1->m48 - (uint8_t*)apArg1->m50) >> 4;
}
}   // namespace f4m_141a38330

// @f4 0x141a383d0
// hkbInternal::hks::base_tonumber   lib-base.cpp:570
namespace f4m_141a383e0 {
// src: PC_PDB_2019 0x141a383e0
// hkbInternal::hks::base_tonumber (lib-base.cpp), ref: Lua 5.1.5 lbaselib.c luaB_tonumber (MIT), the base of Havok Script
namespace hkbInternal {
    struct HksObject { unsigned int t; unsigned int pad; union { float number; void* ptr; } v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_checkany(hkbInternal::lua_State * s, int narg);
    int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
    float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
    int hks_obj_isnumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * x);
    char const * luaL_checklstring(hkbInternal::lua_State * s, int narg, unsigned __int64 * l);
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);
}
namespace hkbInternal { namespace hks {
inline int hkl_type(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return -1;
    return o->t & 0xf;
}
inline float hkl_tonumber(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}
int base_tonumber(lua_State* s)
{
    luaL_checkany(s, 1);
    int base = luaL_optinteger(s, 2, 10);
    HksObject* newTop = s->m_apistack.base + 1;
    for (HksObject* t = s->m_apistack.top; t < newTop; ++t)
        t->t = 0;
    s->m_apistack.top = newTop;
    if (base == 10)
    {
        if (hkl_type(s) == 3)
            return 1;
        float n = hkl_tonumber(s);
        if (n == 0.0f)
        {
            if (!(s->m_apistack.base < s->m_apistack.top && hks_obj_isnumber(s, s->m_apistack.base)))
                goto pushnil;
        }
        {
            HksObject* top = s->m_apistack.top;
            top->v.number = n;
            top->t = 3;
            s->m_apistack.top = top + 1;
            return 1;
        }
    }
    else
    {
        const char* s1 = luaL_checklstring(s, 1, 0);
        luaL_argcheck(s, (unsigned)(base - 2) <= 34u, 2, "base out of range");
        char* s2;
        unsigned long n = strtoul(s1, &s2, base);
        if (s1 != s2)
        {
            while (isspace(*s2))
                s2++;
            if (*s2 == 0)
            {
                HksObject* top = s->m_apistack.top;
                top->t = 3;
                top->v.number = (float)n;
                s->m_apistack.top = top + 1;
                return 1;
            }
        }
    }
pushnil:
    HksObject* nilTop = s->m_apistack.top;
    nilTop->t = 0;
    s->m_apistack.top = nilTop + 1;
    return 1;
}
}}
}   // namespace f4m_141a383e0

// @f4 0x141a38570
// hkbInternal::hks::base_tostring   lib-base.cpp:617
namespace f4m_141a38580 {
extern uint64_t hkbInternal_luaL_callmeta(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_luaL_checkany(uint64_t, uint64_t);
extern void hkbInternal_hksL_tostring(uint64_t, uint64_t);

uint64_t hkbInternal_hks_base_tostring(int64_t argument1)
{
  int value1;
  uint32_t *value2;
  uint32_t *value3;

  hkbInternal_luaL_checkany((uint64_t)(argument1), (uint64_t)(1));
  value3 = (uint32_t *)(*(int64_t *)(argument1 + 0x50) + 0x10);
  for (value2 = *(uint32_t **)(argument1 + 0x48); value2 < value3; value2 = value2 + 4) {
    *value2 = 0;
  }
  *(uint32_t **)(argument1 + 0x48) = value3;
  value1 = (int)hkbInternal_luaL_callmeta((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("__tostring"));
  if (value1 == 0) {
    hkbInternal_hksL_tostring((uint64_t)(argument1), (uint64_t)(1));
  }
  return 1;
}
}   // namespace f4m_141a38580

// @f4 0x141a386a0
// hkbInternal::hks::base_rawget   lib-base.cpp:642
namespace f4m_141a386b0 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

// src: PC_PDB_2019 0x141a386b0
int base_rawget(lua_State* s)
{
    hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    HksObject* newTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.top = newTop;
    hks_obj_rawget(s, s->m_apistack.base, newTop - 1, newTop - 1);
    return 1;
}

}
}
}   // namespace f4m_141a386b0

// @f4 0x141a38710
// hkbInternal::hks::base_rawset   lib-base.cpp:651
namespace f4m_141a38720 {
struct Node_141a38720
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
    uint8_t* unk48;
    uint8_t* unk50;
};

void hkbInternal_hksL_checktable(Node_141a38720* node, int value);
void hkbInternal_luaL_checkany(Node_141a38720* node, int value);
void hkbInternal_hks_obj_rawset(Node_141a38720* node, uint8_t* a, uint8_t* b, uint8_t* c);

int hkbInternal_hks_base_rawset(Node_141a38720* node)
{
    hkbInternal_hksL_checktable(node, 1);
    hkbInternal_luaL_checkany(node, 2);
    hkbInternal_luaL_checkany(node, 3);

    uint8_t* end = node->unk50 + 0x30;
    uint8_t* cur = node->unk48;
    if (cur < end) {
        do {
            *(uint32_t*)cur = 0;
            cur += 0x10;
        } while (cur < end);
    }

    uint8_t* c = end - 0x10;
    uint8_t* b = end - 0x20;
    node->unk48 = end;
    uint8_t* a = end - 0x30;
    hkbInternal_hks_obj_rawset(node, a, b, c);
    node->unk48 -= 0x20;
    return 0;
}
}   // namespace f4m_141a38720

// @f4 0x141a38790
// hkbInternal::hks::base_select   lib-base.cpp:661
namespace f4m_141a387a0 {
extern const char DAT_142dfb3e8[];

extern "C" void hkbInternal_luaL_checkany(void* s, int n);
extern "C" int hkbInternal_hks_obj_isnumber(void* s, const void* obj);
extern "C" float hkbInternal_hks_obj_tonumber(void* s, const void* obj);
extern "C" int hkbInternal_luaL_error(void* s, const char* message);

namespace hkbInternal {
namespace hks {

struct HksStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    float number;
    uint8_t pad0c[4];
};

struct HksState
{
    uint8_t pad00[0x48];
    HksStackValue* top;
    HksStackValue* base;
};

// src: PC_PDB_2019 0x141a387a0
int base_select(void* s)
{
    HksState* state = (HksState*)s;
    int count = (int)(((uint8_t*)state->top - (uint8_t*)state->base) >> 4);

    hkbInternal_luaL_checkany(s, 1);

    if (state->base < state->top && hkbInternal_hks_obj_isnumber(s, state->base) != 0)
    {
        float value;
        if (state->base >= state->top)
            value = 0.0f;
        else
            value = hkbInternal_hks_obj_tonumber(s, state->base);

        int index = (int)value;
        if (index < 0)
            index += count;

        if (index <= 0)
            return hkbInternal_luaL_error(s, DAT_142dfb3e8);

        int remaining = count - index;
        return remaining > 0 ? remaining : 0;
    }

    HksStackValue* slot = state->top;
    int typeValue = count - 1;
    slot->type = 3;
    slot->number = (float)typeValue;
    state->top = slot + 1;
    return 1;
}

}
}
}   // namespace f4m_141a387a0

// @f4 0x141a38860
// hkbInternal::hks::registerGlobalFunctionWithClosure   lib-base.cpp:738
namespace f4m_141a38870 {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
struct HksObject;
struct lua_State;
}
namespace hkbInternal { void hks_obj_settable(hkbInternal::lua_State *, hkbInternal::HksObject const *, hkbInternal::HksObject const *, hkbInternal::HksObject const *); }
namespace hkbInternal { void hksi_lua_pushlstring(hkbInternal::lua_State *, char const *, unsigned __int64); }
void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5);

void hkbInternal_hks_pushcclosure(uint8_t *, vfunc_t *, int, char *, int, int);

void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5)
{
    uint32_t *v1;
    uint64_t _Var2;

    if (a3 == (char *)0x0) {
        v1 = *(uint32_t **)(a1 + 0x48);
        *v1 = 0;
        *(uint32_t **)(a1 + 0x48) = v1 + 4;
    }
    else {
        _Var2 = strlen(a3);
        hkbInternal::hksi_lua_pushlstring((hkbInternal::lua_State *)(a1), (char const *)(a3), _Var2);
    }
    hkbInternal_hks_pushcclosure(a1,a4,0,a5,1,0);
    hkbInternal_hks_pushcclosure(a1,a2,1,a3,1,0);
    hkbInternal::hks_obj_settable((hkbInternal::lua_State *)(a1), (hkbInternal::HksObject const *)((uint8_t *)(a1 + 0x70)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x20)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x10)));
    *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + -0x20;
    return;
}
}   // namespace f4m_141a38870

// @f4 0x141a38940
// hkbInternal::hks::coroutine_create   lib-coroutine.cpp:21
namespace f4m_141a38950 {
// hkbInternal::hks::coroutine_create (lib-coroutine.cpp), ref: Lua 5.1.5 lbaselib.c luaB_cocreate (MIT), the base of Havok Script
namespace hkbInternal {
    struct lua_State;
    struct HksObject { unsigned int t; unsigned int pad; unsigned __int64 v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, const char * extramsg);
    lua_State* lua_newthread(lua_State * s);
}
namespace hkbInternal { namespace hks {

inline bool hkl_isfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) - 9u > 1u) return false;
    return true;
}

inline bool hkl_iscfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) == 10) return true;
    return false;
}

int coroutine_create(lua_State* s)
{
    luaL_argcheck(s,
        hkl_isfunction(s, 1) && !hkl_iscfunction(s, 1),
        1, "Lua function expected");
    lua_State* nl = lua_newthread(s);
    HksObject* t = s->m_apistack.top;
    *t = *s->m_apistack.base;
    HksObject* n = t + 1;
    s->m_apistack.top = n;
    if (s != nl) {
        *nl->m_apistack.top++ = *(n - 1);
        --s->m_apistack.top;
    }
    return 1;
}
}}
}   // namespace f4m_141a38950

// @f4 0x141a38bd0
// hkbInternal::hks::coroutine_resume   lib-coroutine.cpp:77
namespace f4m_141a38be0 {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { TBOOLEAN = 1, TTHREAD = 8 };

void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);   // src: PC_PDB_2019 0x141a0f440
// src: PC_PDB_2019 0x141a519b0 (body equal to the game out-of-line copy)
inline void hksi_lua_insert(lua_State* s, int idx)
{
    HksObject* top = s->m_apistack.top;
    const int n = idx > 0 ? static_cast<int>(top - s->m_apistack.base) - idx + 1 : -idx;
    const HksObject tmp = top[-1];
    for (int i = 1; i < n; ++i)
        top[-i] = top[-i - 1];
    *(top - n) = tmp;
    s->m_apistack.top = top;
}

namespace hks
{
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);       // src: PC_PDB_2019 0x141a38a00

// src: PC_PDB_2019 0x141a38be0
int coroutine_resume(lua_State* s)
{
    HksObject* base = s->m_apistack.base;
    lua_State* co;
    if (base < s->m_apistack.top && (base->t & 0xf) == TTHREAD)
        co = static_cast<lua_State*>(base->v.ptr);
    else
        co = 0;
    luaL_argcheck(s, co != 0, 1, "a thread expected");
    const int r = coroutine_resume_helper(s, co, static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1);
    if (r < 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TBOOLEAN;
        top->v.b = 0;
        s->m_apistack.top = top + 1;
        hksi_lua_insert(s, -2);
        return 2;
    }
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.b = 1;
    s->m_apistack.top = top + 1;
    hksi_lua_insert(s, -1 - r);
    return r + 1;
}
}
}
}   // namespace f4m_141a38be0

// @f4 0x141a38cc0
// hkbInternal::hks::coroutine_running   lib-coroutine.cpp:97
namespace f4m_141a38cd0 {
struct Node200
{
    char pad[0x200];
    void* owner;
};

struct StackEntry
{
    int state;
    char pad[4];
    void* owner;
};

struct StackOwner
{
    char pad0[0x10];
    Node200* node;
    char pad1[0x30];
    StackEntry* current;
};

int hkbInternal_hks_coroutine_running(StackOwner* self)
{
    StackEntry* entry = self->current;
    entry->owner = self;
    entry->state = 8;
    Node200* node = self->node;
    int eq = 0;
    eq = (node->owner == self);
    StackEntry* next = entry + 1;
    self->current = next;
    if (eq)
    {
        entry = next - 1;
        entry->state = 0;
        self->current = entry + 1;
    }
    return 1;
}
}   // namespace f4m_141a38cd0

// @f4 0x141a38d10
// hkbInternal::hks::threadGetStatus   lib-coroutine.cpp:108
namespace f4m_141a38d20 {
struct ThreadState_141a38d20
{
    uint8_t unk00[0x48];
    uint64_t unk48;      
    uint64_t unk50;      
    uint8_t unk58[0xc0 - 0x58];
    uint32_t state;      
};

const char* hkbInternal_hks_threadGetStatus(const void* self, ThreadState_141a38d20* thread)
{
    if (self == thread)
        return "running";

    switch (thread->state)
    {
    case 1:
    {
        int64_t diff = (int64_t)(thread->unk48 - thread->unk50);
        const char* dead = "dead";
        const char* suspended = "suspended";
        return (int)(diff >> 4) != 0 ? suspended : dead;
    }
    case 2:
        return "normal";
    case 3:
        return "suspended";
    case 4:
        return "dead";
    default:
        return 0;
    }
}
}   // namespace f4m_141a38d20

// @f4 0x141a38d80
// hkbInternal::hks::coroutine_status   lib-coroutine.cpp:138
namespace f4m_141a38d90 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void hkbInternal_luaL_checktype(lua_State* s, int narg, int t);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

const char* threadGetStatus(lua_State* s, lua_State* thread);

inline lua_State* tothread(lua_State* s, int idx)
{
    HksObject* o = s->m_apistack.base + (idx - 1);
    if (o >= s->m_apistack.top)
        return 0;
    return (o->t & 0xf) == 8 ? (lua_State*)o->value : 0;
}

// src: PC_PDB_2019 0x141a38d90
int coroutine_status(lua_State* s)
{
    hkbInternal_luaL_checktype(s, 1, 8);
    lua_State* co = tothread(s, 1);
    HksObject* top = s->m_apistack.top;
    const char* status = threadGetStatus(s, co);
    if (!status)
    {
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
        return 1;
    }
    hksi_lua_pushlstring(s, status, strlen(status));
    return 1;
}

}
}
}   // namespace f4m_141a38d90

// @f4 0x141a38e10
// hkbInternal::hks::wrap_resume   lib-coroutine.cpp:152
namespace f4m_141a38e20 {
namespace hkbInternal {
    struct lua_State;

    struct TValue {
        uint32_t tt;
        union {
            void* ptr;
            lua_State* thread;
            struct Closure* closure;
        } v;
    };

    struct Closure {
        uint8_t pad[0x30];
        TValue upvalue;
    };

    struct lua_State {
        uint8_t pad[0x48];
        TValue* top;
        TValue* base;
    };
}

int hkbInternal_hks_coroutine_resume_helper(hkbInternal::lua_State* s, hkbInternal::lua_State* co, ptrdiff_t narg);
void hkbInternal_lua_error(hkbInternal::lua_State* s);

namespace hkbInternal {
    namespace hks {
        // src: PC_PDB_2019 0x141a38e20
        int wrap_resume(lua_State* s) {
            TValue* base = s->base;
            TValue& upval = base[-1].v.closure->upvalue;
            lua_State* co = ((upval.tt & 0xf) == 8) ? upval.v.thread : nullptr;
            int res = hkbInternal_hks_coroutine_resume_helper(s, co, s->top - base);
            if (res < 0) {
                hkbInternal_lua_error(s);
            }
            return res;
        }
    }
}
}   // namespace f4m_141a38e20

// @f4 0x141a38e70
// hkbInternal::hks::coroutine_wrap   lib-coroutine.cpp:165
namespace f4m_141a38e80 {
struct InterpreterContext_141a38e80
{
    uint64_t unk00;
};

extern const char DAT_142dfb4e8[];

extern "C" void hkbInternal_hks_coroutine_create(InterpreterContext_141a38e80* context);
extern "C" void hkbInternal_hks_wrap_resume();
extern "C" void hkbInternal_hks_pushcclosure(InterpreterContext_141a38e80* context, void (*callback)(), uint32_t count, const char* name, uint32_t unk20, uint32_t unk28);

int hkbInternal_hks_coroutine_wrap(InterpreterContext_141a38e80* context)
{
    hkbInternal_hks_coroutine_create(context);
    hkbInternal_hks_pushcclosure(context, hkbInternal_hks_wrap_resume, 1, DAT_142dfb4e8, 1, 0);
    return 1;
}
}   // namespace f4m_141a38e80

// @f4 0x141a38ec0
// hkbInternal::hks::coroutine_yield   lib-coroutine.cpp:172
namespace f4m_141a38ed0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StackValue
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stackTop;
    StackValue* stackBottom;
};

int hkbInternal_lua_yield(lua_State* state, int64_t count);

int hkbInternal_hks_coroutine_yield(lua_State* state)
{
    return hkbInternal_lua_yield(state, state->stackTop - state->stackBottom);
}
}   // namespace f4m_141a38ed0

// @f4 0x141a38ee0
// hkbInternal::hks::coroutine_setname   lib-coroutine.cpp:177
namespace f4m_141a38ef0 {
struct State_141a38ef0;

struct Slot_141a38ef0
{
    uint32_t tag;                                  
    uint32_t unk04;                                
    State_141a38ef0* coroutine;                    
};

struct State_141a38ef0
{
    uint8_t unk00[0x48];                           
    Slot_141a38ef0* end;                           
    Slot_141a38ef0* position;                      
};

const char* hkbInternal_luaL_checklstring(State_141a38ef0* state, int index, uint64_t* length);
void hkbInternal_hks_setname(State_141a38ef0* state, const char* name);

int hkbInternal_hks_coroutine_setname(State_141a38ef0* state)
{
    State_141a38ef0* coroutine = state;

    if (state->position < state->end && (state->position->tag & 0xf) == 8) {
        Slot_141a38ef0* position = state->position;
        Slot_141a38ef0* end = state->end;

        if (!(position >= end) && (position->tag & 0xf) == 8)
            coroutine = position->coroutine;
        else
            coroutine = 0;

        int offset = -(int)(end - position);
        for (; offset < 0; ++offset)
            end[offset] = end[offset + 1];

        state->end = end - 1;
    }

    const char* name = hkbInternal_luaL_checklstring(state, -1, 0);
    hkbInternal_hks_setname(coroutine, name);
    return 0;
}
}   // namespace f4m_141a38ef0

// @f4 0x141a38f90
// hkbInternal::hks::coroutine_getname   lib-coroutine.cpp:189
namespace f4m_141a38fa0 {
namespace hkbInternal {
struct lua_State;
struct TValue {
    union {
        int tt;
        unsigned char type;
    };
    lua_State* thread;
};
struct lua_State {
    char header[0x48];
    TValue* top;
    TValue* base;
};
const char* hks_getname(lua_State* s);
void luaL_argcheck(lua_State* s, int cond, int arg, const char* msg);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned long long len);

namespace hks {
// src: PC_PDB_2019 0x141a38fa0
int coroutine_getname(lua_State* s)
{
    lua_State* co = s;
    if ((int)(s->top - s->base) > 0) {
        TValue* o = s->base;
        luaL_argcheck(s, o >= s->top ? 0 : (o->type & 0xf) == 8, 1, "coroutine expected");
        o = s->base;
        TValue* top = s->top;
        co = (o < top && (o->tt & 0xf) == 8) ? o->thread : 0;
        long long idx = -(int)(top - o);
        for (long long i = idx; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    const char* name = hks_getname(co);
    if (!name) {
        TValue* t = s->top;
        t->tt = 0;
        s->top = t + 1;
        return 1;
    }
    hksi_lua_pushlstring(s, name, strlen(name));
    return 1;
}
}
}
}   // namespace f4m_141a38fa0

// @f4 0x141a3adb0
// hkbInternal::hks::createFileHandle   lib-io.cpp:61
namespace f4m_141a3adc0 {
namespace hkbInternal {
    typedef struct {
        uint64_t a;
        uint64_t b;
    } HksObject;

    typedef struct {
        char pad0[0x48];
        HksObject* top;
        HksObject* base;
    } lua_State;

    void* lua_newuserdata(lua_State* s, size_t size);
    void luaL_getmetatable(lua_State* s, const char* name);
    int hks_obj_setmetatable(lua_State* s, const HksObject* obj, const HksObject* mt);

    namespace hks {
        typedef struct {
            void* f;
            int type;
        } FileHandle;

        // src: PC_PDB_2019 0x141a3adc0
        void createFileHandle(lua_State* s, void* f, int type)
        {
            FileHandle* h = (FileHandle*)lua_newuserdata(s, sizeof(FileHandle));
            h->f = f;
            h->type = type;
            luaL_getmetatable(s, "FILE*");
            HksObject* top = s->top;
            HksObject* obj = top - 2;
            if (obj >= s->base) {
                hks_obj_setmetatable(s, obj, top - 1);
                s->top--;
            }
        }
    }
}
}   // namespace f4m_141a3adc0

// @f4 0x141a3aea0
// hkbInternal::hks::getDefaultFile   lib-io.cpp:80
namespace f4m_141a3aeb0 {
namespace hkbInternal {
struct HksEnvOwner {
    void* link0;
    void* link1;
    void* link2;
    void* env;
};

struct HksLightValue {
    void* file;
};

struct HksUserData {
    void* link0;
    void* link1;
    void* link2;
    void* link3;
    char bytes[8];
};

union HksValue {
    void* raw;
    HksEnvOwner* owner;
    HksLightValue* light;
    HksUserData* userData;
};

struct HksObject {
    unsigned int type;
    HksValue value;
};

struct lua_State {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void* reserved4;
    void* reserved5;
    void* reserved6;
    void* reserved7;
    void* reserved8;
    HksObject* top;
    HksObject* base;
    void* reserved10;
    void* reserved11;
    void* reserved12;
    void* reserved13;
    void* reserved14;
    HksObject scratch;
};

void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);

namespace hks {
// src: PC_PDB_2019 0x141a3aeb0
void* getDefaultFile(lua_State* s, int index)
{
    HksObject* slot = s->top;
    s->scratch.value.raw = s->base[-1].value.owner->env;
    s->scratch.type = 5;
    hks_obj_rawgeti(s, &s->scratch, index, slot);
    s->top = slot + 1;
    HksObject* result = s->top - 1;
    if (result >= s->base) {
        unsigned int kind = result->type & 0xf;
        void** location;
        if (kind == 7)
            location = reinterpret_cast<void**>(result->value.userData->bytes);
        else if (kind == 2)
            location = &result->value.light->file;
        else
            location = nullptr;
        return *location;
    }
    void** missing = nullptr;
    return *missing;
}
}
}
}   // namespace f4m_141a3aeb0

// @f4 0x141a3af40
// hkbInternal::hks::write_file   lib-io.cpp:91
namespace f4m_141a3af50 {
// src: PC_PDB_2019 0x141a3af50

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    int32_t t;
    int32_t pad04;
    int32_t v;
    int32_t pad0c;
};

struct lua_State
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
    HksObject* top;
};

int luaL_error(lua_State* s, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
}

size_t hkbInternal_hksf_fwrite(const void* ptr, size_t size, size_t count, hkbInternal::HksFile* f);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* s, int err);

namespace hkbInternal
{
namespace hks
{
int write_file(lua_State* s, HksFile* f, int index1, int index2)
{
    size_t expected = 0;
    size_t written = 0;
    int result;

    if (f == nullptr)
    {
        result = luaL_error(s, "can't write to a closed file");
    }
    else
    {
        hksf_clearerr(f);

        for (int index = index1; index <= index2; ++index)
        {
            size_t len = 0;
            const char* str = luaL_checklstring(s, index, &len);
            expected += len;
            written += hkbInternal_hksf_fwrite(str, 1, len, f);
        }

        if (expected == written)
        {
            HksObject* slot = s->top;
            slot->v = 1;
            slot->t = 1;
            s->top = slot + 1;
            result = 1;
        }
        else
        {
            HksObject* slot = s->top;
            slot->t = 0;
            s->top = slot + 1;
            hkbInternal_hks_pushstrerror(s, 0);
            result = 3;
        }
    }

    return result;
}
}
}
}   // namespace f4m_141a3af50

// @f4 0x141a3b030
// hkbInternal::hks::io_write_file   lib-io.cpp:121
namespace f4m_141a3b040 {
extern uint64_t hkbInternal_luaL_checkudata(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_write_file(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_io_write_file(int64_t argument1)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_luaL_checkudata((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("FILE*"));
  hkbInternal_hks_write_file((uint64_t)(argument1), (uint64_t)(*value1), (uint64_t)(2), (uint64_t)((*(int64_t *)(argument1 + 0x48) - *(int64_t *)(argument1 + 0x50)) >> 4));
  return;
}
}   // namespace f4m_141a3b040

// @f4 0x141a3b080
// hkbInternal::hks::io_write   lib-io.cpp:127
namespace f4m_141a3b090 {
struct Container_141a3b090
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
    int64_t end;      
    int64_t begin;    
};

void* hkbInternal_hks_getDefaultFile(Container_141a3b090* self, int mode);
void hkbInternal_hks_write_file(Container_141a3b090* self, void* item, int index, int count);

void hkbInternal_hks_io_write(Container_141a3b090* self)
{
    void* item = hkbInternal_hks_getDefaultFile(self, 2);
    int count = (int)((self->end - self->begin) >> 4) - 1;
    hkbInternal_hks_write_file(self, item, 1, count);
}
}   // namespace f4m_141a3b090

// @f4 0x141a3b0c0
// hkbInternal::hks::io_flush_file   lib-io.cpp:133
namespace f4m_141a3b0d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

Object* hkbInternal_luaL_checkudata(void*, int, const char*);
void hkbInternal_hksf_fflush(void*);

int hkbInternal_hks_io_flush_file(void* apArg1)
{
    hkbInternal_hksf_fflush((hkbInternal_luaL_checkudata(apArg1, 1, "FILE*"))->m0);
    return 0;
}
}   // namespace f4m_141a3b0d0

// @f4 0x141a3b0f0
// hkbInternal::hks::io_flush   lib-io.cpp:140
namespace f4m_141a3b100 {
extern void hkbInternal_hksf_fflush(uint64_t);
extern uint64_t hkbInternal_hks_getDefaultFile(uint64_t, uint64_t);

uint64_t hkbInternal_hks_io_flush(uint64_t argument1)
{
  uint64_t value1;

  value1 = hkbInternal_hks_getDefaultFile((uint64_t)(argument1), (uint64_t)(2));
  hkbInternal_hksf_fflush((uint64_t)(value1));
  return 0;
}
}   // namespace f4m_141a3b100

// @f4 0x141a3b120
// hkbInternal::hks::io_close_file   lib-io.cpp:147
namespace f4m_141a3b130 {
namespace hkbInternal {

struct HksObject {
    int t;
    int pad;
    int v;
    int pad2;
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
};

struct HksFile;

struct HksFileSlot {
    HksFile* file;
    int kind;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
int hksf_feof(HksFile* f);
int hksf_fclose(HksFile* f, bool b);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);

namespace hks {

extern "C" void hkbInternal_hks_pushstrerror(lua_State* s, int err);

// src: PC_PDB_2019 0x141a3b130
int io_close_file(lua_State* s) {
    HksFileSlot* slot = static_cast<HksFileSlot*>(luaL_checkudata(s, 1, "FILE*"));
    int res = 0;
    HksFile* f = slot->file;
    if (!f) {
        return luaL_error(s, "try to close a closed file");
    }
    switch (slot->kind) {
    case 0:
        res = hksf_fclose(f, true);
        break;
    case 1:
        res = hksf_feof(f);
        break;
    case 2: {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        hksi_lua_pushlstring(s, "Cannot close std file.", 22);
        return 2;
    }
    case 3:
        res = hksf_fclose(f, true);
        break;
    }
    slot->file = 0;
    if (res == -1) {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        hkbInternal_hks_pushstrerror(s, 0);
        return 3;
    }
    HksObject* top = s->top;
    top->v = 1;
    top->t = 1;
    s->top = top + 1;
    return 1;
}

}
}
}   // namespace f4m_141a3b130

// @f4 0x141a3b230
// hkbInternal::hks::io_close   lib-io.cpp:195
namespace f4m_141a3b240 {
struct HksObject
{
	uint64_t type;   // 00
	uint64_t value;  // 08
};

// src: reasoned - Havok script VM state: makes sure the value stack has room, then continues with the next step.
struct HksState
{
	void hkbInternal_hks_getDefaultFile(int32_t a_slots);
	void hkbInternal_hks_io_close_file();
	void hkbInternal_hks_io_close();

	uint8_t unk00[0x48];
	HksObject* top;   // 48
	HksObject* base;  // 50
};

void HksState::hkbInternal_hks_io_close()
{
	const int32_t count = static_cast<int32_t>(top - base);
	if (count == 0)
		hkbInternal_hks_getDefaultFile(count + 2);
	hkbInternal_hks_io_close_file();
}
}   // namespace f4m_141a3b240

// @f4 0x141a3b270
// hkbInternal::hks::io_gc   lib-io.cpp:204
namespace f4m_141a3b280 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

Object* hkbInternal_luaL_checkudata(void*, int, const char*);
void hkbInternal_hksf_fclose(void*, int);
void hkbInternal_hks_io_close_file(void*);

int hkbInternal_hks_io_gc(void* apArg1)
{
    Object* result = hkbInternal_luaL_checkudata(apArg1, 1, "FILE*");
    if (result->m0 != 0)
    {
        if (result->m8 == 2)
        {
            hkbInternal_hksf_fclose(result->m0, 0);
            return 0;
        }
        hkbInternal_hks_io_close_file(apArg1);
    }
    return 0;
}
}   // namespace f4m_141a3b280

// @f4 0x141a3b750
// hkbInternal::hks::io_read   lib-io.cpp:370
namespace f4m_141a3b760 {
struct lua_State;

extern "C" int hkbInternal_luaL_error(lua_State* s, const char* message, ...);
extern "C" void* hkbInternal_hks_getDefaultFile(lua_State* s, int index);
extern "C" int hkbInternal_hks_io_read_file(lua_State* s);

extern const char DAT_142dfb860[];

namespace hkbInternal
{
namespace hks
{

struct LuaStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    uint64_t value;
};

struct IoState
{
    uint8_t pad00[0x48];
    LuaStackValue* top;
    LuaStackValue* bottom;
};

// src: PC_PDB_2019 0x141a3b760
int io_read(lua_State* s)
{
    IoState* state = (IoState*)s;
    LuaStackValue* top = state->top;
    LuaStackValue* bottom = state->bottom;
    int count = (int)((top - bottom));
    if (count > 0 && bottom < top)
    {
        int type = (int)(bottom->type & 0xf);
        if (type == 7 || type == 2)
            return hkbInternal_luaL_error(s, DAT_142dfb860);
    }

    hkbInternal_hks_getDefaultFile(s, 1);

    LuaStackValue* currentTop = state->top;
    uint64_t* dst = (uint64_t*)currentTop - 2;
    uint64_t saved0 = dst[0];
    uint64_t saved1 = dst[1];
    int64_t remaining = (int64_t)(int)((currentTop - state->bottom));
    if (remaining > 1)
    {
        uint64_t i = (uint64_t)remaining - 1;
        do
        {
            dst[0] = dst[-2];
            dst[1] = dst[-1];
            dst -= 2;
            --i;
        } while (i != 0);
    }

    ((uint64_t*)currentTop)[-(remaining * 2)] = saved0;
    ((uint64_t*)currentTop)[-(remaining * 2) + 1] = saved1;
    state->top = currentTop;
    return hkbInternal_hks_io_read_file(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3b760

// @f4 0x141a3b830
// hkbInternal::hks::io_lines_iterator   lib-io.cpp:382
namespace f4m_141a3b840 {
// src: PC_PDB_2019 0x141a3b840

namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    int reserved0;
    union {
        float number;
        void* pointer;
    } value;
};

struct HksFile;

struct FileUserData {
    char reserved[0x20];
    HksFile* file;
};

namespace hks {

class ChunkHeader {
public:
    char reserved[0x30];
    HksObject handle;
    HksObject control;
};

}  // namespace hks

struct lua_State {
    char reserved[0x48];
    HksObject* top;
    hks::ChunkHeader** argumentTop;
};

float hks_obj_tonumber(lua_State* L, const HksObject* o);
void hks_obj_gc_write_barrier(lua_State* L, hks::ChunkHeader* chunk, const HksObject* o);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_fclose(HksFile* file, bool closeFile);

namespace hks {

int hkbInternal_hks_io_readline(lua_State* L, HksFile* file);

inline void lua_pushnumber(lua_State* L, float v)
{
    HksObject* top = L->top;
    top->value.number = v;
    top->type = 3;
    L->top = top + 1;
}

// src: PC_PDB_2019 0x141a3b840
int io_lines_iterator(lua_State* s)
{
    hks::ChunkHeader* chunk = s->argumentTop[-1];
    HksFile** fileSlot;
    const int kind = chunk->handle.type & 0xF;
    if (kind == 7) {
        fileSlot = &((FileUserData*)chunk->handle.value.pointer)->file;
    } else if (kind == 2) {
        fileSlot = (HksFile**)chunk->handle.value.pointer;
    } else {
        fileSlot = 0;
    }
    float index = hks_obj_tonumber(s, &chunk->control);
    HksFile* f = *fileSlot;
    int n = (int)index;
    if (n == -1) {
        return luaL_error(s, "already at the end of the iterator");
    }
    if (!f) {
        return luaL_error(s, "file already closed");
    }
    if (!hkbInternal_hks_io_readline(s, f)) {
        return 1;
    }
    if (n != 0) {
        hksf_fclose(f, true);
        *fileSlot = 0;
    }
    lua_pushnumber(s, -1.0f);
    HksObject* result = s->top - 1;
    s->argumentTop[-1]->control = *result;
    hks_obj_gc_write_barrier(s, s->argumentTop[-1], result);
    s->top = result;
    return 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a3b840

// @f4 0x141a3b940
// hkbInternal::hks::io_lines_file   lib-io.cpp:411
namespace f4m_141a3b950 {
struct TValue
{
    int32_t tt;
    int32_t pad;
    union
    {
        double d;
        float f;
    } value;
};

struct lua_State
{
    uint8_t pad0[0x48];
    TValue* top;
    TValue* base;
};

void hkbInternal_hks_pushcclosure(lua_State*, int (*)(lua_State*), int, const char*, int, int);
int hkbInternal_hks_io_lines_iterator(lua_State*);

int hkbInternal_hks_io_lines_file(lua_State* L)
{
    TValue* base = L->base;
    TValue* top = L->top;
    *top = *base;
    L->top = top + 1;
    TValue* end = L->base + 1;
    TValue* o = top + 1;
    while (o < end)
    {
        o->tt = 0;
        o = o + 1;
    }
    end->value.f = 0.0f;
    end->tt = 3;
    L->top = end + 1;
    hkbInternal_hks_pushcclosure(L, hkbInternal_hks_io_lines_iterator, 2, "io_lines_iterator", 1, 0);
    return 1;
}
}   // namespace f4m_141a3b950

// @f4 0x141a3b9d0
// hkbInternal::hks::io_lines   lib-io.cpp:422
namespace f4m_141a3b9e0 {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        float number;
        uint32_t u32;
        void* ptr;
    } v;
};

struct lua_State {
    uint8_t pad0[0x48];
    HksObject* top;
    HksObject* base;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* l);
void hks_pushcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int unk1, int unk2);

namespace hks {
void createFileHandle(lua_State* s, void* file, int unk);
int io_lines_iterator(lua_State* s);
int io_lines(lua_State* s);
}

}

extern "C" {
extern const char DAT_142c4bf28[];
extern const char DAT_142dfb8d0[];
hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** ud);
int hkbInternal_luaL_error(hkbInternal::lua_State* s, const char* fmt);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* s, const char* filename);
void hkbInternal_hks_getDefaultFile(hkbInternal::lua_State* s, int idx);
}

// src: PC_PDB_2019 0x141a3b9e0
int hkbInternal::hks::io_lines(lua_State* s) {
    if ((int)(s->top - s->base) > 0) {
        const char* filename;
        HksFile* f;
        {
            void* allocatorUD;
            lua_Alloc alloc = hkbInternal_lua_getallocf(s, &allocatorUD);
            filename = luaL_checklstring(s, 1, 0);
            f = hksf_fopen(filename, DAT_142c4bf28, alloc, allocatorUD);
        }
        if (!f) {
            hkbInternal_hks_pushstrerror(s, filename);
            HksObject* obj = s->top - 2;
            const char* msg = (obj < s->base) ? 0 : hks_obj_tolstring(s, obj, 0);
            return hkbInternal_luaL_error(s, msg);
        }
        HksObject* p = s->top;
        HksObject* base = s->base;
        while (p < base) {
            p->t = 0;
            ++p;
        }
        s->top = base;
        createFileHandle(s, f, 0);
        HksObject* top = s->top;
        top->v.number = 1.0f;
        top->t = 3;
        s->top = top + 1;
    } else {
        hkbInternal_hks_getDefaultFile(s, 1);
        HksObject* top = s->top;
        top->v.u32 = 0;
        top->t = 3;
        s->top = top + 1;
    }
    hks_pushcclosure(s, io_lines_iterator, 2, DAT_142dfb8d0, 1, 0);
    return 1;
}
}   // namespace f4m_141a3b9e0

// @f4 0x141a3bcf0
// hkbInternal::hks::io_input   lib-io.cpp:491
namespace f4m_141a3bd00 {
void hkbInternal_hks_io_input_or_output(void*, int, const char*);

void hkbInternal_hks_io_input(void* apArg1)
{
    hkbInternal_hks_io_input_or_output(apArg1, 1, "r");
}
}   // namespace f4m_141a3bd00

// @f4 0x141a3bd10
// hkbInternal::hks::io_output   lib-io.cpp:496
namespace f4m_141a3bd20 {
void hkbInternal_hks_io_input_or_output(void*, int, const char*);

void hkbInternal_hks_io_output(void* apArg1)
{
    hkbInternal_hks_io_input_or_output(apArg1, 2, "w");
}
}   // namespace f4m_141a3bd20

// @f4 0x141a3bea0
// hkbInternal::hks::io_tmpfile   lib-io.cpp:530
namespace f4m_141a3beb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void* hkbInternal_lua_getallocf(void*, void*);
void* hkbInternal_hksf_tmpfile(void*, void*);
void hkbInternal_hks_pushstrerror(void*, int);
void hkbInternal_hks_createFileHandle(void*, void*, int);

int hkbInternal_hks_io_tmpfile(Object* apArg1)
{
    void* tmp;
    void* result = hkbInternal_lua_getallocf(apArg1, &tmp);
    void* result2 = hkbInternal_hksf_tmpfile(result, tmp);
    if (result2 == 0)
    {
        Object2* value3 = apArg1->m48;
        apArg1->m48->m0 = 0;
        apArg1->m48 = (Object2*)&value3->m10;
        hkbInternal_hks_pushstrerror(apArg1, 0);
        return 3;
    }
    hkbInternal_hks_createFileHandle(apArg1, result2, 3);
    return 1;
}
}   // namespace f4m_141a3beb0

// @f4 0x141a3bf10
// hkbInternal::hks::io_open   lib-io.cpp:547
namespace f4m_141a3bf20 {
struct Object2
{
    int m0;
    uint8_t pad4[0xc];
    unsigned char m10;
};

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48;
};

void* hkbInternal_lua_getallocf(void*, void*);
void* hkbInternal_luaL_checklstring(void*, int, int);
void* hkbInternal_luaL_optlstring(void*, int, const char*, int);
void* hkbInternal_hksf_fopen(void*, void*, void*, void*);
void hkbInternal_hks_pushstrerror(void*, void*);
void hkbInternal_hks_createFileHandle(void*, void*, int);

int hkbInternal_hks_io_open(Object* apArg1)
{
    void* tmp;
    void* result = hkbInternal_luaL_checklstring(apArg1, 1, 0);
    void* result2 = hkbInternal_luaL_optlstring(apArg1, 2, "r", 0);
    void* result3 = hkbInternal_lua_getallocf(apArg1, &tmp);
    void* result4 = hkbInternal_hksf_fopen(result, result2, result3, tmp);
    if (result4 == 0)
    {
        Object2* value5 = apArg1->m48;
        value5->m0 = 0;
        apArg1->m48 = (Object2*)&value5->m10;
        hkbInternal_hks_pushstrerror(apArg1, result);
        return 3;
    }
    hkbInternal_hks_createFileHandle(apArg1, result4, 0);
    return 1;
}
}   // namespace f4m_141a3bf20

// @f4 0x141a3bfd0
// hkbInternal::hks::io_seek_file   lib-io.cpp:566
namespace f4m_141a3bfe0 {
namespace hkbInternal {
struct lua_State {
    char pad00[0x48];
    char* stackTop;
    char* stackEnd;
};
struct HksFile {};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
typedef const char* const* ConstStringArray;
int hkbInternal_luaL_checkoption(lua_State* L, int idx, const char* def, ConstStringArray opts);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
int hksf_fseek(HksFile* f, long offset, int whence);
}

void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, bool value);
int hkbInternal_hksf_ftell(hkbInternal::HksFile* f);

extern const char s_io_seek_file_whencelist[];
extern const char DAT_142df5cd0[];
extern const int s_io_seek_file_mode[];

// src: PC_PDB_2019 0x141a3bfe0
int hkbInternal_hks_io_seek_file(hkbInternal::lua_State* L)
{
    hkbInternal::HksFile** ud = (hkbInternal::HksFile**)hkbInternal::luaL_checkudata(L, 1, "FILE*");
    hkbInternal::HksFile* file = ud[0];
    int opt = hkbInternal_luaL_checkoption(L, 2, DAT_142df5cd0, (const char* const*)s_io_seek_file_whencelist);
    int offset = hkbInternal::luaL_optinteger(L, 3, 0);

    if (!file) {
        return hkbInternal::luaL_error(L, "try to seek a closed file");
    }

    hkbInternal::hksf_clearerr(file);
    int whence = s_io_seek_file_mode[opt];
    int result = hkbInternal::hksf_fseek(file, offset, whence);

    char* p = L->stackTop;
    char* end = L->stackEnd;
    if (p < end) {
        do {
            *(int*)p = 0;
            p += 0x10;
        } while (p < end);
    }
    L->stackTop = end;

    if (result) {
        *(int*)end = 0;
        L->stackTop = end + 0x10;
        hkbInternal_hks_pushstrerror(L, false);
        return 3;
    }

    int pos = hkbInternal_hksf_ftell(file);
    char* slot = L->stackTop;
    *(int*)slot = 3;
    slot += 0x10;
    *(float*)(slot - 8) = (float)pos;
    L->stackTop = slot;
    return 1;
}
}   // namespace f4m_141a3bfe0

// @f4 0x141a3c0f0
// hkbInternal::hks::io_setvbuf_file   lib-io.cpp:599
namespace f4m_141a3c100 {
namespace hkbInternal {

struct HksFile;

// A value recorded in the state's setvbuf result area. src: PC_PDB_2019 layout (16-byte slots).
struct VbufResult {
    int kind;
    int unused0;
    int number;
    int unused1;
};

struct lua_State {
    char unused[0x48];
    VbufResult* results;
    VbufResult* resultsEnd;
};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
int luaL_checkoption(lua_State* L, int idx, const char* def, const char* const* const lst);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_setVbuf(HksFile* file, char* buffer, int mode, size_t size);

}

extern const char* const s_io_setvbuf_file_modenames[];   // setvbuf mode names
extern int s_io_setvbuf_file_modes[];                 // setvbuf mode values

void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, int code);

// src: PC_PDB_2019 0x141a3c100
int hkbInternal_hks_io_setvbuf_file(hkbInternal::lua_State* L)
{
    hkbInternal::HksFile* file = *(hkbInternal::HksFile**)hkbInternal::luaL_checkudata(L, 1, "FILE*");
    const int option = hkbInternal::luaL_checkoption(L, 2, 0, s_io_setvbuf_file_modenames);
    const int amount = hkbInternal::luaL_optinteger(L, 3, 512);
    if (!file)
        return hkbInternal::luaL_error(L, "file already closed");

    hkbInternal::VbufResult* it = L->results;
    hkbInternal::VbufResult* const end = L->resultsEnd;
    for (; it < end; ++it)
        it->kind = 0;
    L->results = end;

    const int status = hkbInternal::hksf_setVbuf(file, 0, s_io_setvbuf_file_modes[option], amount);
    hkbInternal::VbufResult* out = L->results;
    if (status) {
        out->kind = 0;
        ++out;
        L->results = out;
        hkbInternal_hks_pushstrerror(L, 0);
        return 3;
    }
    out->number = 1;
    out->kind = 1;
    ++out;
    L->results = out;
    return 1;
}
}   // namespace f4m_141a3c100

// @f4 0x141a3c200
// hkbInternal::hks::io_tostring   lib-io.cpp:625
namespace f4m_141a3c210 {
struct HksObject
{
    int m_type;
    uint8_t m_pad0[4];
    uint64_t m_value;
};

struct FileUserdata
{
    void* m_file;
};

struct lua_State
{
    uint8_t m_pad0[0x48];
    HksObject* m_top;
    HksObject* m_end;
};

struct Object2
{
    int m0;
};

extern "C" FileUserdata* hkbInternal_luaL_checkudata(lua_State*, int, const char*);
extern "C" HksObject hkbInternal_hks_obj_newlstringhashed(lua_State*, const char*, size_t, unsigned int);
extern "C" const char* hkbInternal_lua_pushfstring(lua_State*, const char*, ...);

int hkbInternal_hks_io_tostring(lua_State* L)
{
    FileUserdata* userdata = hkbInternal_luaL_checkudata(L, 1, "FILE*");

    void* endValue = L->m_end;
    if ((void*)L->m_top < (void*)L->m_end)
    {
        void* beginValue = L->m_top;
        void* finalValue = L->m_end;
        Object2* current = (Object2*)beginValue;
        do
        {
            current->m0 = 0;
            current = (Object2*)((uint8_t*)current + 0x10);
        } while ((void*)current < (void*)finalValue);
        endValue = finalValue;
    }
    L->m_top = (HksObject*)endValue;

    if (userdata->m_file == 0)
    {
        HksObject value = hkbInternal_hks_obj_newlstringhashed(L, "file (closed)", 13, 0x377b9582u);
        HksObject* top = L->m_top;
        *top++ = value;
        L->m_top = top;
        return 1;
    }

    hkbInternal_lua_pushfstring(L, "file (%p)", userdata);
    return 1;
}
}   // namespace f4m_141a3c210

// @f4 0x141a3c2b0
// hkbInternal::hks::io_popen   lib-io.cpp:641
namespace f4m_141a3c2c0 {
namespace hkbInternal
{
    struct TValue
    {
        int tt;
        char pad04[0xc];
    };

    struct lua_State
    {
        char pad00[0x48];
        TValue* top;            // 0x48
    };

    struct HksFile;

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);

    const char* luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
    const char* luaL_optlstring(lua_State* L, int idx, const char* def, unsigned __int64* len);
    HksFile* hksf_popen(const char* name, const char* mode, lua_Alloc alloc, void* ud);
}

extern const char DAT_142c4bf28[];
hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* L, void** ud);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, const char* name);
void hkbInternal_hks_createFileHandle(hkbInternal::lua_State* L, hkbInternal::HksFile* file, int isPipe);

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a3c2c0
        int io_popen(lua_State* s)
        {
            const char* name = luaL_checklstring(s, 1, 0);
            const char* mode = luaL_optlstring(s, 2, DAT_142c4bf28, 0);
            void* allocatorUD;
            lua_Alloc alloc = hkbInternal_lua_getallocf(s, &allocatorUD);
            HksFile* file = hksf_popen(name, mode, alloc, allocatorUD);
            if (!file)
            {
                TValue* top = s->top;
                top->tt = 0;
                s->top = top + 1;
                hkbInternal_hks_pushstrerror(s, name);
                return 3;
            }
            hkbInternal_hks_createFileHandle(s, file, 1);
            return 1;
        }
    }
}
}   // namespace f4m_141a3c2c0

// @f4 0x141a3c370
// hkbInternal::hks::math_deg   lib-math.cpp:100
namespace f4m_141a3c380 {
// src: PC_PDB_2019 0x141a3c380
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int idx);
int hkbInternal_hks_math_deg(lua_State* L) {
    float x = hkbInternal_luaL_checknumber(L, 1);
    TValue* t = L->top;
    t->type = 3;
    t->n = x * 57.29578f;
    L->top = t + 1;
    return 1;
}
}   // namespace f4m_141a3c380

// @f4 0x141a3c3c0
// hkbInternal::hks::math_frexp   lib-math.cpp:129
namespace f4m_141a3c3d0 {
struct PairBuilder_141a3c960;

struct LuaValue_141a3c3d0
{
    int type;              
    uint32_t unk04;        
    float number;          
    uint32_t unk0c;        
    int type2;             
    uint32_t unk14;        
    float number2;         
    uint32_t unk1c;        
};

struct LuaState_141a3c3d0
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
    LuaValue_141a3c3d0* top; 
};
float hkbInternal_luaL_checknumber(PairBuilder_141a3c960*,int);
extern "C" double (*imp_frexp)(double value, int* exponent);

// src: PC_PDB_2019 0x141a3c3d0
int hkbInternal_hks_math_frexp(LuaState_141a3c3d0* state)
{
    int exponent;
    float s = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)state, 1);
    float mantissaFloat = (float)imp_frexp((double)s, &exponent);

    LuaValue_141a3c3d0* slot = state->top;
    slot->type = 3;
    slot->number = mantissaFloat;
    float exponentFloat = (float)exponent;
    (&slot->type2)[0] = 3;
    slot->number2 = exponentFloat;
    state->top = slot + 1;
    return 2;
}
}   // namespace f4m_141a3c3d0

// @f4 0x141a3c430
// hkbInternal::hks::math_ldexp   lib-math.cpp:140
namespace f4m_141a3c440 {
struct PairBuilder_141a3c960;

struct EvalContext_141a3c440
{
    uint8_t unk00[0x48];             
    uint8_t* cursor;                 
};
float hkbInternal_luaL_checknumber(PairBuilder_141a3c960*,int);
int hkbInternal_luaL_checkinteger(EvalContext_141a3c440* context, int mode);

extern "C" double (*imp_ldexp)(double value, int exponent);

int hkbInternal_hks_math_ldexp(EvalContext_141a3c440* context)
{
    float mantissa = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)context, 1);
    int exponent = hkbInternal_luaL_checkinteger(context, 2);
    float stored = (float)imp_ldexp((double)mantissa, exponent);

    uint8_t* cursor = context->cursor;
    *(int*)cursor = 3;
    cursor += 0x10;
    *(float*)(cursor - 8) = stored;
    context->cursor = cursor;
    return 1;
}
}   // namespace f4m_141a3c440

// @f4 0x141a3c4a0
// hkbInternal::hks::math_max   lib-math.cpp:162
namespace f4m_141a3c4b0 {
struct PairBuilder_141a3c960;

struct Record_141a3c4b0 {
    int type;                       
    uint32_t unk04;                 
    float value;                    
    uint32_t unk0c;                 
};

struct Context_141a3c4b0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    Record_141a3c4b0* writeCursor;  
    Record_141a3c4b0* base;         
};
float hkbInternal_luaL_checknumber(PairBuilder_141a3c960*,int);

int hkbInternal_hks_math_max(Context_141a3c4b0* context)
{
    int count = (int)(context->writeCursor - context->base);
    float best = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)context, 1);
    for (int i = 2; i <= count; ++i) {
        float candidate = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)context, i);
        if (candidate > best)
            best = candidate;
    }
    Record_141a3c4b0* record = context->writeCursor;
    record->value = best;
    record->type = 3;
    context->writeCursor = record + 1;
    return 1;
}
}   // namespace f4m_141a3c4b0

// @f4 0x141a3c530
// hkbInternal::hks::math_min   lib-math.cpp:177
namespace f4m_141a3c540 {
struct PairBuilder_141a3c960;

struct Object_141a3c540 {
    uint32_t type;              
    uint32_t unk04;             
    float value;                
    uint32_t unk0c;             
};

struct Container_141a3c540 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    Object_141a3c540* writePtr;  
    Object_141a3c540* base;      
};
float hkbInternal_luaL_checknumber(PairBuilder_141a3c960*,int);

int hkbInternal_hks_math_min(Container_141a3c540* container)
{
    int count = (int)(container->writePtr - container->base);
    float best = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)container, 1);
    for (int i = 2; i <= count; ++i) {
        float value = hkbInternal_luaL_checknumber((PairBuilder_141a3c960*)container, i);
        if (value >= best)
            continue;
        best = value;
    }
    Object_141a3c540* entry = container->writePtr;
    entry->value = best;
    entry->type = 3;
    container->writePtr = entry + 1;
    return 1;
}
}   // namespace f4m_141a3c540

// @f4 0x141a3c5c0
// hkbInternal::hks::math_modf   lib-math.cpp:192
namespace f4m_141a3c5d0 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t unk04;
    float number;
    uint32_t unk0C;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CallStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* bottom;
    HksObject* base;
    HksObject* end;
};

} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int index);

namespace hks {

inline void pushnumber(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->number = n;
    s->m_apistack.top = top + 1;
}

// src: PC_PDB_2019 0x141a3c5d0
int math_modf(lua_State* s)
{
    float integral;
    float fraction = modff(luaL_checknumber(s, 1), &integral);
    pushnumber(s, integral);
    pushnumber(s, fraction);
    return 2;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3c5d0

// @f4 0x141a3c620
// hkbInternal::hks::math_rad   lib-math.cpp:215
namespace f4m_141a3c630 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    union {
        float number;
        uint64_t raw;
    } v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
};

} // namespace hks

struct lua_State {
    uint8_t pad00[0x48];
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int narg);

namespace hks {

// src: PC_PDB_2019 0x141a3c630
int math_rad(lua_State* s) {
    float deg = luaL_checknumber(s, 1);
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = deg * 0.017453292519943295f;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3c630

// @f4 0x141a3c670
// hkbInternal::hks::math_random   lib-math.cpp:223
namespace f4m_141a3c680 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbInternal::hks::math_random (0x141a3c680, 395 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?math_random@hks@hkbInternal@@YAHPEAUlua_State@2@@Z
// signature:  int __cdecl hkbInternal::hks::math_random(struct hkbInternal::lua_State *)
// params:     hkbInternal::lua_State * s
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141a0f620 hkbInternal::luaL_checkinteger
// callee:     0x141a0f440 hkbInternal::luaL_argcheck
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x1a3c670, relocations only)
//   +0x00..+0x0d lib-math.cpp:223  4 ins  INLINED from lib-math.cpp
//   +0x0e..+0x13 lib-math.cpp:227  1 ins  calls qword ptr [rip -> __imp_rand]  INLINED from lib-math.cpp
//   +0x14..+0x17 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x18..+0x25 lib-math.cpp:227  4 ins  INLINED from lib-math.cpp
//   +0x26..+0x2c lib-math.cpp:229  2 ins  INLINED from lib-math.cpp
//   +0x2d..+0x32 lib-math.cpp:227  2 ins  INLINED from lib-math.cpp
//   +0x33..+0x36 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x37..+0x56 lib-math.cpp:227  7 ins  INLINED from lib-math.cpp
//   +0x57..+0x5a lib-math.cpp:231  2 ins  INLINED from lib-math.cpp
//   +0x5b..+0x6d lib-math.cpp:233  4 ins  INLINED from lib-math.cpp
//   +0x6e..+0x72 lib-math.cpp:250  1 ins  INLINED from lib-math.cpp
//   +0x73..+0x88 lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
//   +0x89..+0x8d lib-math.cpp:235  2 ins  INLINED from lib-math.cpp
//   +0x8e..+0x97 lib-math.cpp:237  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0x98..+0xc5 lib-math.cpp:238  10 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0xc6..+0xc7 lib-math.cpp:239  1 ins  INLINED from lib-math.cpp
//   +0xc8..+0xd0 lib-math.cpp:241  2 ins  INLINED from lib-math.cpp
//   +0xd1..+0xdd lib-math.cpp:243  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xde..+0xf3 lib-math.cpp:244  5 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xf4..+0x118 lib-math.cpp:246  9 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0x119..+0x17a lib-math.cpp:247  24 ins  INLINED from lib-math.cpp
//   +0x17b..+0x18a lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
// statement order: 223 227 229 227 229 227 229 227 231 233 250 251 235 237 238 239 241 243 244 246 247 251
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbScriptInternal.obj  (module hkbScriptInternal.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// types:      34 defined here, 9 forward-declared, 7 enums
// packed:     hkbInternal::hks::HksClosure::MethodCache (pshpack1.h, library L0769)
// enums:      hkbInternal::HksBytecodeEndianness, hkbInternal::HksBytecodeSharingMode, hkbInternal::HksCompilerSettings::BytecodeSharingFormat, hkbInternal::HksCompilerSettings::IntLiteralOptions, hkbInternal::HksError, hkbInternal::hks::MemoryManager::ChunkColor, hkbInternal::lua_State::Status (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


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
namespace hkbInternal {
    enum HksBytecodeEndianness {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksBytecodeSharingMode {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksError {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:241  (size 0x8)
    union HksValue
    {
        union   // fields that share offset 0x0 in the PDB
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
    // Havok/script/vm/virtualmachine/vm-types.h:268  (size 0x10)
    struct HksObject
    {
        unsigned int t;   // 0x0
        hkbInternal::HksValue v;   // 0x8
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:64  (size 0x20)
    struct ApiStack
    {
        hkbInternal::HksObject* top;   // 0x0
        hkbInternal::HksObject* base;   // 0x8
        hkbInternal::HksObject* alloc_top;   // 0x10
        hkbInternal::HksObject* bottom;   // 0x18
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/callstack.h:16  (size 0x30)
    class CallStack
    {
    public:
        struct ActivationRecord;
        // Havok/script/vm/virtualmachine/kernel/callstack.h:33  (size 0x18)
        struct ActivationRecord
        {
            hkbInternal::HksObject* m_base;   // 0x0
            const hkbInternal::hksInstruction* m_returnAddress;   // 0x8
            short m_tailCallDepth;   // 0x10
            short m_numVarargs;   // 0x12
            int m_numExpectedReturns;   // 0x14
        };
        hkbInternal::hks::CallStack::ActivationRecord* m_records;   // 0x0
        hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;   // 0x8
        hkbInternal::hks::CallStack::ActivationRecord* m_current;   // 0x10
        const hkbInternal::hksInstruction* m_current_lua_pc;   // 0x18
        const hkbInternal::hksInstruction* m_hook_return_addr;   // 0x20
        int m_hook_level;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:23  (size 0x8)
    class GenericChunkHeader
    {
    public:
        unsigned __int64 m_flags;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:93  (size 0x10)
    class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        hkbInternal::hks::ChunkHeader* m_next;   // 0x8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:93  (size 0x20)
    struct DebugHook
    {
        void* m_callback;   // 0x0; function pointer of unrecorded signature
        int m_mask;   // 0x8
        int m_count;   // 0xc
        int m_counter;   // 0x10
        bool m_inuse;   // 0x14
        const hkbInternal::hksInstruction* m_prevPC;   // 0x18
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/state.h:273  (size 0xe8)
    struct lua_State : public hkbInternal::hks::ChunkHeader
    {
        enum Status {};   // enumerators are not in the PDB facts
        hkbInternal::hks::HksGlobal* m_global;   // 0x10
        hkbInternal::hks::CallStack m_callStack;   // 0x18
        hkbInternal::hks::ApiStack m_apistack;   // 0x48
        hkbInternal::hks::UpValue* pending;   // 0x68
        hkbInternal::HksObject globals;   // 0x70
        hkbInternal::HksObject m_cEnv;   // 0x80
        hkbInternal::hks::CallSite* m_callsites;   // 0x90
        int m_numberOfCCalls;   // 0x98
        void* m_context;   // 0xa0
        hkbInternal::hks::InternString* m_name;   // 0xa8
        hkbInternal::lua_State* m_next;   // 0xb0
        hkbInternal::lua_State* m_nextStateStack;   // 0xb8
        hkbInternal::lua_State::Status m_status;   // 0xc0
        hkbInternal::HksError m_error;   // 0xc4
        hkbInternal::hks::DebugHook m_debugHook;   // 0xc8
    };
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/hksextendedapi.h:123  (size 0x28)
    struct HksCompilerSettings
    {
        enum BytecodeSharingFormat {};   // enumerators are not in the PDB facts
        enum IntLiteralOptions {};   // enumerators are not in the PDB facts
        int m_emitStructCode;   // 0x0
        const char** m_stripNames;   // 0x8
        int m_emitGlobalMemoization;   // 0x10
        int _m_isHksGlobalMemoTestingMode;   // 0x14
        hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;   // 0x18
        hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;   // 0x1c
        void* m_debugMap;   // 0x20; function pointer of unrecorded signature
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:113  (size 0x10)
    class ChunkList
    {
    public:
        hkbInternal::hks::ChunkHeader m_head;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollectorweights.h:50  (size 0x30)
    struct HksGcWeights
    {
        int m_removeString;   // 0x0
        int m_finalizeUserdataNoMM;   // 0x4
        int m_finalizeUserdataGcMM;   // 0x8
        int m_cleanCoroutine;   // 0xc
        int m_removeWeak;   // 0x10
        int m_markObject;   // 0x14
        int m_traverseString;   // 0x18
        int m_traverseUserdata;   // 0x1c
        int m_traverseCoroutine;   // 0x20
        int m_traverseWeakTable;   // 0x24
        int m_freeChunk;   // 0x28
        int m_sweepTraverse;   // 0x2c
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollector.h:209  (size 0x150)
    class GarbageCollector
    {
    public:
        struct GreyStack;
        struct RemarkStack;
        struct ResumeStack;
        struct WeakStack;
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:230  (size 0x10)
        struct ResumeStack
        {
            hkbInternal::hks::ResumeData_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:245  (size 0x18)
        struct GreyStack
        {
            hkbInternal::HksObject* m_storage;   // 0x0
            unsigned __int64 m_numEntries;   // 0x8
            unsigned __int64 m_numAllocated;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:258  (size 0x18)
        struct RemarkStack
        {
            hkbInternal::hks::HashTable** m_storage;   // 0x0
            unsigned __int64 m_numAllocated;   // 0x8
            unsigned __int64 m_numEntries;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:219  (size 0x10)
        struct WeakStack
        {
            hkbInternal::hks::WeakStack_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        int m_target;   // 0x0
        int m_stepsLeft;   // 0x4
        int m_stepLimit;   // 0x8
        hkbInternal::hks::HksGcWeights m_costs;   // 0xc
        int m_unit;   // 0x3c
        _SETJMP_FLOAT128 (*m_jumpPoint)[16];   // 0x40
        hkbInternal::lua_State* m_mainState;   // 0x48
        hkbInternal::lua_State* m_finalizerState;   // 0x50
        hkbInternal::hks::MemoryManager* m_memory;   // 0x58
        int m_phase;   // 0x60
        hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;   // 0x68
        hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;   // 0x78
        hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;   // 0x90
        hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;   // 0xa8
        int m_finalizing;   // 0xb8
        hkbInternal::HksObject m_safeTableValue;   // 0xc0
        hkbInternal::lua_State* m_startOfStateStackList;   // 0xd0
        hkbInternal::lua_State* m_endOfStateStackList;   // 0xd8
        hkbInternal::lua_State* m_currentState;   // 0xe0
        hkbInternal::HksObject m_safeValue;   // 0xe8
        void* m_compiler;   // 0xf8
        void* m_bytecodeReader;   // 0x100
        void* m_bytecodeWriter;   // 0x108
        int m_pauseMultiplier;   // 0x110
        int m_stepMultiplier;   // 0x114
        bool m_stopped;   // 0x118
        void* m_gcPolicy;   // 0x120; function pointer of unrecorded signature
        unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
        int m_stepTriggerCountdown;   // 0x130
        unsigned int m_stringTableIndex;   // 0x134
        unsigned int m_stringTableSize;   // 0x138
        hkbInternal::hks::UserData* m_lastBlackUD;   // 0x140
        hkbInternal::hks::UserData* m_activeUD;   // 0x148
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorymanager.h:24  (size 0x58)
    class MemoryManager
    {
    public:
        enum ChunkColor {};   // enumerators are not in the PDB facts
        void* m_allocator;   // 0x0; function pointer of unrecorded signature
        void* m_allocatorUd;   // 0x8
        hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;   // 0x10
        unsigned __int64 m_used;   // 0x18
        unsigned __int64 m_highwatermark;   // 0x20
        hkbInternal::hks::ChunkList m_allocationList;   // 0x28
        hkbInternal::hks::ChunkList m_sweepList;   // 0x38
        hkbInternal::hks::ChunkHeader* m_lastKeptChunk;   // 0x48
        hkbInternal::lua_State* m_state;   // 0x50
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:168  (size 0x10)
    struct ProtoList
    {
        hkbInternal::hks::StructProto** m_protoList;   // 0x0
        unsigned short m_protoSize;   // 0x8
        unsigned short m_protoAllocSize;   // 0xa
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:121  (size 0xb0)
    struct RuntimeProfileData
    {
        struct Stats;
        // Havok/script/vm/virtualmachine/state.h:123  (size 0x50)
        struct Stats
        {
            unsigned __int64 hksTime;   // 0x0
            unsigned __int64 callbackTime;   // 0x8
            unsigned __int64 gcTime;   // 0x10
            unsigned __int64 cFinalizerTime;   // 0x18
            unsigned __int64 compilerTime;   // 0x20
            unsigned int hkssTimeSamples;   // 0x28
            unsigned int callbackTimeSamples;   // 0x2c
            unsigned int gcTimeSamples;   // 0x30
            unsigned int compilerTimeSamples;   // 0x34
            unsigned int num_newuserdata;   // 0x38
            unsigned int num_tablerehash;   // 0x3c
            unsigned int num_pushstring;   // 0x40
            unsigned int num_pushcfunction;   // 0x44
            unsigned int num_newtables;   // 0x48
        };
        __int64 stackDepth;   // 0x0
        __int64 callbackDepth;   // 0x8
        unsigned __int64 lastTimer;   // 0x10
        hkbInternal::hks::RuntimeProfileData::Stats frameStats;   // 0x18
        unsigned __int64 gcStartTime;   // 0x68
        unsigned __int64 finalizerStartTime;   // 0x70
        unsigned __int64 compilerStartTime;   // 0x78
        unsigned __int64 compilerStartGCTime;   // 0x80
        unsigned __int64 compilerStartGCFinalizerTime;   // 0x88
        unsigned __int64 compilerCallbackStartTime;   // 0x90
        __int64 compilerDepth;   // 0x98
        void* outFile;   // 0xa0
        hkbInternal::lua_State* rootState;   // 0xa8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/staticstring.h:76  (size 0x290)
    class StaticStringCache
    {
    public:
        hkbInternal::HksObject m_objects[41];   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:158  (size 0x18)
    class StringTable
    {
    public:
        hkbInternal::hks::InternString** m_data;   // 0x0
        unsigned int m_count;   // 0x8
        unsigned int m_mask;   // 0xc
        hkbInternal::hks::StringPinner* m_pinnedStrings;   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:176  (size 0x5a8)
    struct HksGlobal
    {
        hkbInternal::hks::MemoryManager m_memory;   // 0x0
        hkbInternal::hks::GarbageCollector m_collector;   // 0x58
        hkbInternal::hks::StringTable m_stringTable;   // 0x1a8
        hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;   // 0x1c0
        unsigned int m_tableVersionInitializer;   // 0x1c4
        hkbInternal::HksObject m_registry;   // 0x1c8
        hkbInternal::hks::ProtoList m_protoList;   // 0x1d8
        hkbInternal::hks::HashTable* m_structProtoByName;   // 0x1e8
        hkbInternal::hks::ChunkList m_userDataList;   // 0x1f0
        hkbInternal::lua_State* m_root;   // 0x200
        hkbInternal::hks::StaticStringCache m_staticStringCache;   // 0x208
        hkbInternal::hks::DebugInstance* m_debugger;   // 0x498
        void* m_profiler;   // 0x4a0
        hkbInternal::hks::RuntimeProfileData m_runProfilerData;   // 0x4a8
        hkbInternal::HksCompilerSettings m_compilerSettings;   // 0x558
        void* m_panicFunction;   // 0x580; function pointer of unrecorded signature
        hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;   // 0x588
        int m_heapAssertionFrequency;   // 0x590
        int m_heapAssertionCount;   // 0x594
        void* m_logFunction;   // 0x598; function pointer of unrecorded signature
        hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;   // 0x5a0
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:167  (size 0x4)
    struct hksInstruction
    {
        unsigned int code;   // 0x0
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/upvalue.h:13  (size 0x30)
    class UpValue : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksObject m_storage;   // 0x10
        hkbInternal::HksObject* loc;   // 0x20
        hkbInternal::hks::UpValue* m_next;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:17  (size 0x40)
    struct cclosure : public hkbInternal::hks::ChunkHeader
    {
        void* m_function;   // 0x10; function pointer of unrecorded signature
        hkbInternal::hks::HashTable* m_env;   // 0x18
        short m_numUpvalues;   // 0x20
        short m_flags;   // 0x22
        hkbInternal::hks::InternString* m_name;   // 0x28
        hkbInternal::HksObject m_upvalues[1];   // 0x30
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:112  (size 0x40)
    struct HksClosure : public hkbInternal::hks::ChunkHeader
    {
        struct MethodCache;
        // Havok/script/vm/virtualmachine/kernel/closure.h:137  (size 0x14)
        struct MethodCache
        {
            const hkbInternal::HksObject* consts;   // 0x0
            const hkbInternal::hksInstruction* inst;   // 0x8
            unsigned short m_numRegisters;   // 0x10
            unsigned char m_flags;   // 0x12
            unsigned char num_params;   // 0x13
        };
        hkbInternal::hks::Method* m_method;   // 0x10
        hkbInternal::hks::HashTable* m_env;   // 0x18
        unsigned char m_mayHaveUpvalues;   // 0x20
        hkbInternal::hks::HksClosure::MethodCache m_cache;   // 0x21
        hkbInternal::hks::UpValue* m_upvalues[1];   // 0x38
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/userdata.h:26  (size 0x28)
    struct UserData : public hkbInternal::hks::ChunkHeader
    {
        hkbInternal::hks::HashTable* m_env;   // 0x10
        hkbInternal::hks::Metatable* m_meta;   // 0x18
        char m_data[8];   // 0x20
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kstable/table.h:19  (size 0x48)
    struct HashTable : public hkbInternal::hks::ChunkHeader
    {
        class Node;
        hkbInternal::hks::Metatable* m_meta;   // 0x10
        unsigned int m_version;   // 0x18
        unsigned int m_mask;   // 0x1c
        hkbInternal::hks::HashTable::Node* m_hashPart;   // 0x20
        hkbInternal::HksObject* m_arrayPart;   // 0x28
        unsigned int m_arraySize;   // 0x30
        hkbInternal::hks::HashTable::Node* m_freeNode;   // 0x38
        hkbInternal::hks::HashTable::Node* m_lastNode;   // 0x40
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/hksstruct.h:380  (size 0x20)
    class StructInst : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksValue m_slotStorage[2];   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:39  (size 0x38)
    class InternString : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;   // 0x8
        unsigned int m_hash;   // 0x10
        char m_data[30];   // 0x14
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:33  (size 0x110)
    struct CallSite
    {
        _SETJMP_FLOAT128 m_jumpBuffer[16];   // 0x0
        hkbInternal::hks::CallSite* m_prev;   // 0x100
        unsigned char pad_0108[0x8];
    };
}}
namespace hkbInternal { namespace hks {
    int math_random(hkbInternal::lua_State * s);   // the target
}}
namespace hkbInternal {
    int luaL_checkinteger(hkbInternal::lua_State * s, int narg);   // callee 0x141a0f620
}
namespace hkbInternal {
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);   // callee 0x141a0f440
}


namespace hkbInternal { namespace hks {
inline void hksPushNumber(hkbInternal::lua_State * s, float v)
{
    HksObject* t = s->m_apistack.top;
    t->v.number = v;
    t->t = 3;
    s->m_apistack.top = t + 1;
}
int math_random(hkbInternal::lua_State * s)
{
    float r = (float)(rand() % 32767) * (1.0f / 32767.0f);
    int n = (int)(s->m_apistack.top - s->m_apistack.base);
    if (n == 0)
    {
        hksPushNumber(s, r);
    }
    else if (n == 1)
    {
        float u = (float)luaL_checkinteger(s, 1);
        luaL_argcheck(s, 1.0f <= u, 1, "interval is empty");
        hksPushNumber(s, floorf(r * u) + 1.0f);
    }
    else if (n >= 2)
    {
        float l = (float)luaL_checkinteger(s, 1);
        float u = (float)luaL_checkinteger(s, 2);
        luaL_argcheck(s, l <= u, 2, "interval is empty");
        hksPushNumber(s, floorf(r * (u - l + 1.0f)) + l);
    }
    return 1;
}
}}
}   // namespace f4m_141a3c680

// @f4 0x141a3c810
// hkbInternal::hks::math_randomseed   lib-math.cpp:254
namespace f4m_141a3c820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

int hkbInternal_luaL_checkinteger(void*, int);
extern "C" __declspec(dllimport) void* __stdcall srand(int);

// src: PC_PDB_2019 0x141a3c820
int math_randomseed(void* s)
{
    int result = hkbInternal_luaL_checkinteger(s, 1);
    srand(result);
    return 0;
}
}   // namespace f4m_141a3c820

// @f4 0x141a3c890
// hkbInternal::hks::math_acos   lib-math.cpp:50
namespace f4m_141a3c8a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int hkbInternal_hks_math_acos(hkbInternal::lua_State* state)
{
    float value = hkbInternal::luaL_checknumber(state, 1);
    float result = acosf(value);
    hkbInternal::StackValue* stack = state->stack;
    int count = 1;
    stack->type = 3;
    stack->number = result;
    state->stack = stack + 1;
    return count;
}
}   // namespace f4m_141a3c8a0

// @f4 0x141a3c8d0
// hkbInternal::hks::math_asin   lib-math.cpp:57
namespace f4m_141a3c8e0 {
// src: placeholder name hkbInternal_hks_math_asin (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_asin(hkbInternal::lua_State *L)
{
	float result = asinf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3c8e0

// @f4 0x141a3c910
// hkbInternal::hks::math_atan   lib-math.cpp:64
namespace f4m_141a3c920 {
// src: placeholder name hkbInternal_hks_math_atan (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_atan(hkbInternal::lua_State *L)
{
	float result = atanf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3c920

// @f4 0x141a3c950
// hkbInternal::hks::math_atan2   lib-math.cpp:71
namespace f4m_141a3c960 {
extern "C" float atan2f(float y, float x);

struct PairEntry_141a3c960
{
    int tag;                     
    uint32_t unk04;              
    float value;                 
    uint32_t unk0c;              
};

struct PairBuilder_141a3c960
{
    uint8_t unk00[0x48];         
    PairEntry_141a3c960* cursor; 
};

float hkbInternal_luaL_checknumber(PairBuilder_141a3c960* builder, int index);

int hkbInternal_hks_math_atan2(PairBuilder_141a3c960* builder)
{
    float first = hkbInternal_luaL_checknumber(builder, 1);
    float second = hkbInternal_luaL_checknumber(builder, 2);
    float angle = atan2f(first, second);

    PairEntry_141a3c960* entry = builder->cursor;
    entry->tag = 3;
    entry->value = angle;
    builder->cursor = entry + 1;
    return 1;
}
}   // namespace f4m_141a3c960

// @f4 0x141a3c9b0
// hkbInternal::hks::math_ceil   lib-math.cpp:79
namespace f4m_141a3c9c0 {
namespace hkbInternal {

struct TValue
{
    int tt;                 // 0x00
    int pad04;
    float number;           // 0x08
    int pad0c;
};

struct lua_State
{
    char pad00[0x48];
    TValue* top;            // 0x48
};

float luaL_checknumber(lua_State* L, int narg);

// src: PC_PDB_2019 0x141a3c9c0
int math_ceil(lua_State* s)
{
    float value = ceilf(luaL_checknumber(s, 1));
    TValue* top = s->top;
    top->tt = 3;
    top->number = value;
    s->top = top + 1;
    return 1;
}

}
}   // namespace f4m_141a3c9c0

// @f4 0x141a3ca20
// hkbInternal::hks::math_cos   lib-math.cpp:86
namespace f4m_141a3ca30 {
// src: placeholder name hkbInternal_hks_math_cos (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_cos(hkbInternal::lua_State *L)
{
	float result = cosf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3ca30

// @f4 0x141a3ca60
// hkbInternal::hks::math_cosh   lib-math.cpp:93
namespace f4m_141a3ca70 {
// src: placeholder name hkbInternal_hks_math_cosh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_cosh(hkbInternal::lua_State *L)
{
	float result = coshf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3ca70

// @f4 0x141a3caa0
// hkbInternal::hks::math_exp   lib-math.cpp:107
namespace f4m_141a3cab0 {
// addr: 0x141a3cab0
// src: reasoned

extern "C" float hkbInternal_luaL_checknumber(void* context, int value);
extern "C" float expf(float x);

struct ExpEntry_141a3cab0
{
    int kind;
    int unk04;
    float result;
    uint32_t unk0c;
};

struct ExpState_141a3cab0
{
    uint8_t pad[0x48];
    ExpEntry_141a3cab0* entries;
};

int hkbInternal_hks_math_exp(ExpState_141a3cab0* state)
{
    float val = expf(hkbInternal_luaL_checknumber(state, 1));
    ExpEntry_141a3cab0* entry = state->entries;
    entry->kind = 3;
    entry->result = val;
    state->entries = entry + 1;
    return 1;
}
}   // namespace f4m_141a3cab0

// @f4 0x141a3cae0
// hkbInternal::hks::math_floor   lib-math.cpp:114
namespace f4m_141a3caf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);

}

int hkbInternal_hks_math_floor(hkbInternal::lua_State* state)
{
    float value = hkbInternal::luaL_checknumber(state, 1);
    float pushed = floorf(value);
    hkbInternal::StackValue* stack = state->stack;
    stack->type = 3;
    stack->number = pushed;
    state->stack = stack + 1;
    return 1;
}
}   // namespace f4m_141a3caf0

// @f4 0x141a3cb50
// hkbInternal::hks::math_fmod   lib-math.cpp:121
namespace f4m_141a3cb60 {
// src: PC_PDB_2019 0x141a3cb60
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int n);
int hkbInternal_hks_math_fmod(lua_State* L)
{
  float a = hkbInternal_luaL_checknumber(L, 1);
  float b = hkbInternal_luaL_checknumber(L, 2);
  float r = fmodf(a, b);
  HksObject* t = L->top;
  t->t = 3;
  t->v.f = r;
  L->top = t + 1;
  return 1;
}
}
}   // namespace f4m_141a3cb60

// @f4 0x141a3cbb0
// hkbInternal::hks::math_log   lib-math.cpp:148
namespace f4m_141a3cbc0 {
namespace hkbInternal {
struct HksObject { unsigned t; unsigned pad; float n; unsigned pad2; };
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* m_top;   // 48
};
float luaL_checknumber(lua_State* L, int narg);
inline void lua_pushnumber(lua_State* L, float n) {
    HksObject* top = L->m_top;
    top->t = 3;
    top->n = n;
    L->m_top = top + 1;
}
}

using namespace hkbInternal;

// unnamed: hks math library log (math_log)
int hkbInternal_hks_math_log(lua_State* L) {
    lua_pushnumber(L, logf(luaL_checknumber(L, 1)));
    return 1;
}
}   // namespace f4m_141a3cbc0

// @f4 0x141a3cbf0
// hkbInternal::hks::math_log10   lib-math.cpp:155
namespace f4m_141a3cc00 {
// src: placeholder name hkbInternal_hks_math_log10 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_log10(hkbInternal::lua_State *L)
{
	float result = log10f(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cc00

// @f4 0x141a3cc30
// hkbInternal::hks::math_pow   lib-math.cpp:207
namespace f4m_141a3cc40 {
// src: PC_PDB_2019 0x141a3cc40
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int n);
int hkbInternal_hks_math_pow(lua_State* L)
{
  float a = hkbInternal_luaL_checknumber(L, 1);
  float b = hkbInternal_luaL_checknumber(L, 2);
  float r = powf(a, b);
  HksObject* t = L->top;
  t->t = 3;
  t->v.f = r;
  L->top = t + 1;
  return 1;
}
}
}   // namespace f4m_141a3cc40

// @f4 0x141a3cc90
// hkbInternal::hks::math_sin   lib-math.cpp:260
namespace f4m_141a3cca0 {
// src: placeholder name hkbInternal_hks_math_sin (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_sin(hkbInternal::lua_State *L)
{
	float result = sinf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cca0

// @f4 0x141a3ccd0
// hkbInternal::hks::math_sinh   lib-math.cpp:267
namespace f4m_141a3cce0 {
// src: placeholder name hkbInternal_hks_math_sinh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_sinh(hkbInternal::lua_State *L)
{
	float result = sinhf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cce0

// @f4 0x141a3cd10
// hkbInternal::hks::math_sqrt   lib-math.cpp:274
namespace f4m_141a3cd20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal
{
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int hkbInternal_hks_math_sqrt(hkbInternal::lua_State* state)
{
    float number = sqrtf(hkbInternal::luaL_checknumber(state, 1));
    hkbInternal::StackValue* stack = state->stack;
    stack->type = 3;
    stack->number = number;
    state->stack = stack + 1;
    return 1;
}
}   // namespace f4m_141a3cd20

// @f4 0x141a3cd60
// hkbInternal::hks::math_tan   lib-math.cpp:287
namespace f4m_141a3cd70 {
// src: placeholder name hkbInternal_hks_math_tan (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_tan(hkbInternal::lua_State *L)
{
	float result = tanf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cd70

// @f4 0x141a3cda0
// hkbInternal::hks::math_tanh   lib-math.cpp:294
namespace f4m_141a3cdb0 {
// src: placeholder name hkbInternal_hks_math_tanh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_tanh(hkbInternal::lua_State *L)
{
	float result = tanhf(hkbInternal::luaL_checknumber(L, 1));
	hkbInternal::TValue *top = L->top;
	top->type = 3;
	top->number = result;
	L->top = top + 1;
	return 1;
}
}   // namespace f4m_141a3cdb0

// @f4 0x141a3cde0
// hkbInternal::hks::os_execute   lib-os.cpp:48
namespace f4m_141a3cdf0 {
extern "C" __declspec(dllimport) int system(const char* command);

char* hkbInternal_luaL_optlstring(void* context, int count, void* arg2, void* arg3);

struct CommandRecord_141a3cdf0
{
    uint32_t type;                   
    uint8_t unk04[4];                
    float value;                     
    uint8_t unk0c[4];                
};

struct ExecContext_141a3cdf0
{
    uint8_t unk00[0x48];             
    CommandRecord_141a3cdf0* cursor; 
};

int hkbInternal_hks_os_execute(ExecContext_141a3cdf0* context)
{
    char* command = hkbInternal_luaL_optlstring(context, 1, 0, 0);
    int result = system(command);

    CommandRecord_141a3cdf0* record = context->cursor;
    record->type = 3;
    record->value = (float)result;
    context->cursor = record + 1;

    return 1;
}
}   // namespace f4m_141a3cdf0

// @f4 0x141a3ce30
// hkbInternal::hks::os_getenv   lib-os.cpp:67
namespace f4m_141a3ce40 {
extern "C" __declspec(dllimport) int __cdecl _dupenv_s(char** buffer, size_t* numberOfElements, const char* varname);
extern "C" __declspec(dllimport) void __cdecl free(void* block);

namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a3ce40
int os_getenv(lua_State* s)
{
    char* result = 0;
    _dupenv_s(&result, 0, luaL_checklstring(s, 1, 0));
    if (!result)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
    }
    else
    {
        hksi_lua_pushlstring(s, result, strlen(result));
    }
    free(result);
    return 1;
}

}
}
}   // namespace f4m_141a3ce40

// @f4 0x141a3ceb0
// hkbInternal::hks::os_sleep   lib-os.cpp:87
namespace f4m_141a3cec0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);
extern uint64_t hkbInternal_luaL_checkinteger(uint64_t, uint64_t);

uint64_t hkbInternal_hks_os_sleep(uint64_t argument1)
{
  int value1;

  value1 = (int)hkbInternal_luaL_checkinteger((uint64_t)(argument1), (uint64_t)(1));
  Sleep((uint32_t)(value1 * 1000));
  return 0;
}
}   // namespace f4m_141a3cec0

// @f4 0x141a3cee0
// hkbInternal::hks::os_tmpname   lib-os.cpp:113
namespace f4m_141a3cef0 {
// src: PC_PDB_2019 0x141a3cef0
namespace hkbInternal {
struct lua_State;
int hkbInternal_luaL_error(lua_State* L, const char* fmt, ...);
void hkbInternal_hksi_lua_pushlstring(lua_State* L, const char* s, unsigned long long len);
int hkbInternal_hks_os_tmpname(lua_State* L)
{
  char buf[0x12];
  if (tmpnam_s(buf, 0x12) != 0)
    return hkbInternal_luaL_error(L, "unable to generate a unique filename");
  hkbInternal_hksi_lua_pushlstring(L, buf, strlen(buf));
  return 1;
}
}
}   // namespace f4m_141a3cef0

// @f4 0x141a3cf50
// hkbInternal::hks::os_clock   lib-os.cpp:160
namespace f4m_141a3cf60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal {
struct LuaValue
{
    uint32_t kind;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    LuaValue* value;
};
}

int hkbInternal_hks_os_clock(hkbInternal::lua_State* object)
{
    int seconds = clock() / 1000;
    hkbInternal::LuaValue* value = object->value;
    value->kind = 3;
    value->number = static_cast<float>(seconds);
    object->value = value + 1;
    return 1;
}
}   // namespace f4m_141a3cf60

// @f4 0x141a3cfb0
// hkbInternal::hks::os_clockpersecond   lib-os.cpp:184
namespace f4m_141a3cfc0 {
uint64_t hkbInternal_hks_os_clockpersecond(int64_t argument1)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  value1[2] = 0x447a0000;
  *value1 = 3;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return 1;
}
}   // namespace f4m_141a3cfc0

// @f4 0x141a3cfe0
// hkbInternal::hks::os_rawclock   lib-os.cpp:194
namespace f4m_141a3cff0 {
extern "C" int (__cdecl* imp_clock)();

struct Event_141a3cff0 {
    int type;                
    uint32_t unk04;          
    float time;              
    uint32_t unk0c;          
};

struct EventQueue_141a3cff0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    Event_141a3cff0* cursor; 
};

int hkbInternal_hks_os_rawclock(EventQueue_141a3cff0* queue)
{
    int now = imp_clock();
    Event_141a3cff0* event = queue->cursor;
    event->type = 3;
    event->time = (float)now;
    queue->cursor = event + 1;
    return 1;
}
}   // namespace f4m_141a3cff0

// @f4 0x141a3d020
// hkbInternal::hks::os_exit   lib-os.cpp:208
namespace f4m_141a3d030 {
namespace hkbInternal
{
    struct lua_State;
}

int hkbInternal_luaL_optinteger(hkbInternal::lua_State* L, int arg, int fallback);

extern "C" __declspec(dllimport) __declspec(noreturn) void exit(int code);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d030
int os_exit(hkbInternal::lua_State* L)
{
    int code = hkbInternal_luaL_optinteger(L, 1, 1);
    exit(code);
}

} }
}   // namespace f4m_141a3d030

// @f4 0x141a3d040
// hkbInternal::hks::os_remove   lib-os.cpp:225
namespace f4m_141a3d050 {
struct Object_141a3d050 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct State_141a3d050 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object_141a3d050* begin;
    Object_141a3d050* end;
};

void* hkbInternal_luaL_checklstring(State_141a3d050* state, uint32_t index, uint32_t unused);
int hkbInternal_hksf_remove(void* handle);
void hkbInternal_hks_pushstrerror(State_141a3d050* state, void* handle);

int hkbInternal_hks_os_remove(State_141a3d050* state)
{
    void* handle = hkbInternal_luaL_checklstring(state, 1, 0);
    if (hkbInternal_hksf_remove(handle)) {
        Object_141a3d050* begin = state->begin;
        Object_141a3d050* end = state->end;
        while (begin < end) {
            begin->unk00 = 0;
            begin += 1;
        }
        end->unk00 = 0;
        state->begin = end + 1;
        hkbInternal_hks_pushstrerror(state, handle);
        return 3;
    }
    Object_141a3d050* begin = state->begin;
    Object_141a3d050* end = state->end;
    while (begin < end) {
        begin->unk00 = 0;
        begin += 1;
    }
    end->unk08 = 1;
    end->unk00 = 1;
    state->begin = end + 1;
    return 1;
}
}   // namespace f4m_141a3d050

// @f4 0x141a3d100
// hkbInternal::hks::os_rename   lib-os.cpp:251
namespace f4m_141a3d110 {
struct LuaState
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

void* hkbInternal_luaL_checklstring(void*, int, int) throw();
int hkbInternal_hksf_rename(void*, void*) throw();
void hkbInternal_hks_pushstrerror(LuaState*, char const*) throw();

int hkbInternal_hks_os_rename(LuaState* s)
{
    char const* from = (char const*)hkbInternal_luaL_checklstring(s, 0 + 1, 0);
    char const* to = (char const*)hkbInternal_luaL_checklstring(s, 0 + 2, 0);
    int result3 = hkbInternal_hksf_rename((void*)from, (void*)to);
    if (result3 != 0)
    {
        void* cur = s->m48;
        void* end = s->m50;
        if ((uint8_t*)cur < (uint8_t*)end)
        {
            do
            {
                *(int*)cur = 0;
                cur = (uint8_t*)cur + 0x10;
            } while ((uint8_t*)cur < (uint8_t*)end);
        }
        *(int*)end = 0;
        s->m48 = (uint8_t*)end + 0x10;
        hkbInternal_hks_pushstrerror(s, from);
        return 3;
    }
    void* cur2 = s->m48;
    void* end2 = s->m50;
    if ((uint8_t*)cur2 < (uint8_t*)end2)
    {
        do
        {
            *(int*)cur2 = 0;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((uint8_t*)cur2 < (uint8_t*)end2);
    }
    Object3* value12 = (Object3*)end2;
    Object3* next = (Object3*)((uint8_t*)end2 + 0x10);
    value12->m8 = 1;
    value12->m0 = 1;
    s->m48 = next;
    return 1;
}
}   // namespace f4m_141a3d110

// @f4 0x141a3d1d0
// hkbInternal::hks::settimetable   lib-os.cpp:269
namespace f4m_141a3d1e0 {
// src: PC_PDB_2019 0x141a3d1e0

// The Lua field-setting routine this helper tail-calls; the key is passed as a pointer-sized value.
void hkbInternal_hksi_lua_setfield(void* s, int tableIndex, void* key);

// The script state's stack: a small header, then the write cursor at +0x48.
struct ScriptState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* m_cursor;  // 48
};

// A stack entry: the type tag at 0, an unknown dword at 4, and the value at 8.
struct StackEntry
{
    int m_type;  // 00
    int m_padding;  // 04
    float m_value;  // 08
    int m_trailingPadding;  // 0c
};

// Sets a named field on a timetable: pushes an integer type tag (3) and the value converted
// from int to float, then delegates to the Lua field setter.
void hks_settimetable(ScriptState* s, void* key, int value)
{
    StackEntry* entry = (StackEntry*)s->m_cursor;
    entry->m_type = 3;
    entry->m_value = (float)value;
    s->m_cursor = entry + 1;
    hkbInternal_hksi_lua_setfield(s, -2, key);
}
}   // namespace f4m_141a3d1e0

// @f4 0x141a3d210
// hkbInternal::hks::os_date   lib-os.cpp:275
namespace f4m_141a3d220 {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_pad0;
    int m_value;
    int m_pad1;
};

struct ApiStack {
    HksObject* m_top;
};

struct lua_State {
    char m_pad0[0x48];
    ApiStack m_apistack;
};

const char* __cdecl luaL_optlstring(lua_State* L, int n, const char* def, size_t* len);
int __cdecl luaL_optinteger(lua_State* L, int n, int def);
void __cdecl hksi_lua_pushlstring(lua_State* L, const char* s, size_t len);
void __cdecl hksi_lua_setfield(lua_State* L, int idx, const char* name);

} // namespace hkbInternal

extern "C" {
void hkbInternal_lua_createtable(hkbInternal::lua_State* L, int narr, int nrec);
void hkbInternal_hks_settimetable(hkbInternal::lua_State* L, const char* name, int value);
}

namespace hkbInternal {
namespace hks {

static inline void pushBoolean(lua_State* L, int value) {
    HksObject* top = L->m_apistack.m_top;
    top->m_value = value;
    top->m_type = 1;
    L->m_apistack.m_top = top + 1;
}

// src: PC_PDB_2019 0x141a3d220
int os_date(lua_State* s) {
    const char* strtime = luaL_optlstring(s, 1, "", NULL);
    __time64_t timer = (__time64_t)luaL_optinteger(s, 2, -1);
    if (timer == (__time64_t)-1)
        timer = _time64(NULL);

    struct tm gtnp;
    if (*strtime == '!') {
        ++strtime;
        _gmtime64_s(&gtnp, &timer);
    } else {
        _localtime64_s(&gtnp, &timer);
    }

    if (*strtime == 0) {
        strtime = "%c";
    } else if (*strtime == '*' && strtime[1] == 't' && strtime[2] == 0) {
        hkbInternal_lua_createtable(s, 10, 1);
        hkbInternal_hks_settimetable(s, "year", gtnp.tm_year + 1900);
        hkbInternal_hks_settimetable(s, "month", gtnp.tm_mon + 1);
        hkbInternal_hks_settimetable(s, "day", gtnp.tm_mday);
        hkbInternal_hks_settimetable(s, "hour", gtnp.tm_hour);
        hkbInternal_hks_settimetable(s, "min", gtnp.tm_min);
        hkbInternal_hks_settimetable(s, "sec", gtnp.tm_sec);
        hkbInternal_hks_settimetable(s, "wday", gtnp.tm_wday + 1);
        hkbInternal_hks_settimetable(s, "yday", gtnp.tm_yday + 1);
        int isdst = gtnp.tm_isdst;
        if (isdst >= 0) {
            pushBoolean(s, isdst > 0);
            hksi_lua_setfield(s, -2, "isdst");
        }
        return 1;
    }

    char buff[1024];
    if (strftime(buff, sizeof(buff), strtime, &gtnp)) {
        hksi_lua_pushlstring(s, buff, strlen(buff));
    } else {
        HksObject* top = s->m_apistack.m_top;
        top->m_type = 0;
        ++top;
        s->m_apistack.m_top = top;
    }
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3d220

// @f4 0x141a3d790
// hkbInternal::hks::os_difftime   lib-os.cpp:413
namespace f4m_141a3d7a0 {
struct EvalContext_141a3c440;

struct Record_141a3d7a0 {
    uint32_t kind;                  
    uint32_t unk04;                 
    float seconds;                  
    uint32_t unk0c;                 
};

struct Timeline_141a3d7a0 {
    uint8_t unk00[0x48];            
    Record_141a3d7a0* writeCursor;  
    Record_141a3d7a0* usedEnd;      
};

extern double (*imp_difftime64)(int64_t time1, int64_t time0);
int hkbInternal_luaL_checkinteger(EvalContext_141a3c440*,int);

int hkbInternal_hks_os_difftime(Timeline_141a3d7a0* timeline)
{
    int64_t endTime = hkbInternal_luaL_checkinteger((EvalContext_141a3c440*)timeline, 1);
    int64_t startTime = hkbInternal_luaL_checkinteger((EvalContext_141a3c440*)timeline, 2);

    Record_141a3d7a0* usedEnd = timeline->usedEnd;
    Record_141a3d7a0* cursor = timeline->writeCursor;
    while (cursor < usedEnd)
    {
        cursor->kind = 0;
        ++cursor;
    }
    timeline->writeCursor = usedEnd;

    float seconds = 0.0f;
    seconds = (float)imp_difftime64(endTime, startTime);
    Record_141a3d7a0* record = timeline->writeCursor;
    record->kind = 3;
    record->seconds = seconds;
    timeline->writeCursor = record + 1;

    return 1;
}
}   // namespace f4m_141a3d7a0

// @f4 0x141a3ed00
// hkbInternal::hks::MemoryBuffer::MemoryBuffer   lib-serialize.cpp:19
namespace f4m_141a3ed10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void* hkbInternal_hks_getMemoryNoHeader(void*, int, int);

Object* hks_MemoryBuffer_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m18 = apArg2;
    void* result = hkbInternal_hks_getMemoryNoHeader(apArg2, 0x400, 0x15);
    apArg1->m8 = 0x400;
    apArg1->m10 = 0;
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace f4m_141a3ed10

// @f4 0x141a3ed50
// hkbInternal::hks::MemoryBuffer::~MemoryBuffer   lib-serialize.cpp:31
namespace f4m_141a3ed60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hks_MemoryManager_release(void*, void*, void*, int);

void hks_MemoryBuffer_dtor(Object* apArg1)
{
    hks_MemoryManager_release(apArg1->m18->m10, apArg1->m0, apArg1->m8, 0x15);
}
}   // namespace f4m_141a3ed60

// @f4 0x141a3ed80
// hkbInternal::hks::MemoryBuffer::grow   lib-serialize.cpp:38
namespace f4m_141a3ed90 {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_BUFFER = 21 };   // type name from the callee symbol; enumerator named here, value from the call

// The memory manager of a Lua runtime.
class MemoryManager {
public:
    void release(void* p, unsigned __int64 size, AllocTypes type);
};

// The state shared by every thread of a Lua runtime; its memory manager comes first.
struct HksGlobal {
    MemoryManager m_memory;
};
}

struct lua_State {
    char unk000[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// A growable byte buffer allocated from a Lua state's memory.  src: PC_PDB_2019
class MemoryBuffer {
public:
    void grow();

    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_curr;
    lua_State* m_state;
};

// Doubles the buffer: copies the data into a block twice the size and releases the old one.
// src: PC_PDB_2019 0x141a3ed90
void MemoryBuffer::grow()
{
    unsigned __int64 newSize = m_size * 2;
    char* newData = static_cast<char*>(getMemoryNoHeader(m_state, newSize, HKS_MEMCAT_BUFFER));
    memcpy(newData, m_data, m_size);
    m_state->m_global->m_memory.release(m_data, m_size, HKS_MEMCAT_BUFFER);
    m_data = newData;
    m_size = newSize;
}

}
}
}   // namespace f4m_141a3ed90

// @f4 0x141a41d50
// hkbInternal::hks::table_foreach   lib-table.cpp:46
namespace f4m_141a41d60 {
// Havok Script (hks) table library: foreach, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            float n;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TNUMBER = 3,
        LUA_TTABLE = 5,
        LUA_TFUNCTION = 6
    };

    void lua_call(lua_State* L, int nargs, int nresults);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at stack slot 1 after the key on top
    __forceinline int hksi_lua_next1(lua_State* L)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, L->m_base, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }


    __forceinline void hksi_lua_pushvalue_pos(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        HksObject* top = L->m_top;
        *top = *o;
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushvalue_neg(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }
}

void hkbInternal_luaL_checktype(hkbInternal::lua_State* L, int narg, int t);   // hkbInternal::luaL_checktype

// src: PC_PDB_2019 0x141a41d60
int hkbInternal_hks_table_foreach(hkbInternal::lua_State* L)   // foreach
{
    using namespace hkbInternal;
    hkbInternal_luaL_checktype(L, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(L, 2, LUA_TFUNCTION);
    hksi_lua_settop(L, 2);
    hksi_lua_pushnil(L);   // first key
    while (hksi_lua_next1(L))
    {
        hksi_lua_pushvalue_pos(L, 2);
        hksi_lua_pushvalue_neg(L, -3);   // key
        hksi_lua_pushvalue_neg(L, -3);   // value
        lua_call(L, 2, 1);
        const HksObject* r = L->m_top - 1;
        if (!(r >= L->m_base && (r->t & 0xf) == LUA_TNIL))
            return 1;
        L->m_top -= 2;   // remove value and result
    }
    return 0;
}
}   // namespace f4m_141a41d60

// @f4 0x141a41e80
// hkbInternal::hks::table_foreachi   lib-table.cpp:68
namespace f4m_141a41e90 {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TNIL = 0, LUA_TNUMBER = 3, LUA_TTABLE = 5, LUA_TIFUNCTION = 6 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

void hkbInternal_luaL_checktype(lua_State* L, int narg, int t);  // luaL_checktype
size_t hks_obj_objlen(lua_State* L, const HksObject* o);
void hks_obj_rawgeti(lua_State* L, const HksObject* t, int n, HksObject* res);
void hkbInternal_lua_call(lua_State* L, int nargs, int nresults);  // lua_call

namespace hks {

// The stack slot of a positive index.
inline HksObject* index2adr(lua_State* L, int idx) { return L->base + (idx - 1); }

// Sets the stack top to a negative index (the index's slot becomes the new top).
inline void settop(lua_State* L, int idx) { L->top += idx + 1; }

inline void pushvalue(lua_State* L, int idx)
{
    HksObject* top = L->top;
    *top = *index2adr(L, idx);
    L->top = top + 1;
}

inline void pushnumber(lua_State* L, float n)
{
    HksObject* top = L->top;
    top->t = LUA_TNUMBER;
    top->v.n = n;
    L->top = top + 1;
}

inline void rawgeti(lua_State* L, int idx, int n)
{
    HksObject* top = L->top;
    hks_obj_rawgeti(L, index2adr(L, idx), n, top);
    L->top = top + 1;
}

int table_foreachi(lua_State* L);

// table.foreachi: calls the function with each index and value of the array part until it returns a non-nil value.
// src: PC_PDB_2019 0x141a41e90
int table_foreachi(lua_State* L)
{
    hkbInternal_luaL_checktype(L, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(L, 2, LUA_TIFUNCTION);
    HksObject* newTop = L->base + 2;
    for (HksObject* o = L->top; o < newTop; ++o)
        o->t = LUA_TNIL;
    L->top = newTop;
    int n = 0;
    if (L->base < newTop)
        n = static_cast<int>(hks_obj_objlen(L, L->base));
    for (int i = 1; i <= n; ++i) {
        pushvalue(L, 2);
        pushnumber(L, static_cast<float>(i));
        rawgeti(L, 1, i);
        hkbInternal_lua_call(L, 2, 1);
        HksObject* result = L->top - 1;
        if (result < L->base || (result->t & 0xf) != LUA_TNIL)
            return 1;
        settop(L, -2);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41e90

// @f4 0x141a41fa0
// hkbInternal::hks::table_insert   lib-table.cpp:96
namespace f4m_141a41fb0 {
// src: PC_PDB_2019 0x141a41fb0 hkbInternal::hks::table_insert
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
unsigned long long hks_obj_objlen(lua_State* s, const HksObject* o);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* out);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_error(lua_State* s, const char* fmt, ...);
namespace hks {
int hkbInternal_hks_table_insert(lua_State* s)
{
  int nargs = (int)(s->m_top - s->m_base);
  hksL_checktable(s, 1);
  int n;
  if (s->m_base >= s->m_top)
    n = 0;
  else
    n = (int)hks_obj_objlen(s, s->m_base);
  int pos;
  if (nargs == 2) {
    pos = n + 1;
  } else if (nargs > 2) {
    pos = luaL_checkinteger(s, 2);
    HksObject* newTop = s->m_base + 3;
    for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
    s->m_top = newTop;
  } else {
    return luaL_error(s, "inserted value must be specified");
  }
  for (int i = n; i >= pos; i--) {
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    hks_obj_rawseti(s, s->m_base, i + 1, s->m_top - 1);
    s->m_top--;
  }
  hks_obj_rawseti(s, s->m_base, pos, s->m_top - 1);
  s->m_top--;
  return 0;
}
}
}
}   // namespace f4m_141a41fb0

// @f4 0x141a420d0
// hkbInternal::hks::table_create   lib-table.cpp:127
namespace f4m_141a420e0 {
void hkbInternal_lua_createtable(void*, int, int);
int hkbInternal_luaL_checkinteger(void*, int);

int hkbInternal_hks_table_create(void* apArg1)
{
    int result = hkbInternal_luaL_checkinteger(apArg1, 1);
    int result2 = hkbInternal_luaL_checkinteger(apArg1, 2);
    hkbInternal_lua_createtable(apArg1, result, result2);
    return 1;
}
}   // namespace f4m_141a420e0

// @f4 0x141a42120
// hkbInternal::hks::table_getn   lib-table.cpp:136
namespace f4m_141a42130 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct HksObject;

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
    StackValue* object;
};

struct HksObject
{
    uint8_t unknown000[1];
};

void hksL_checktable(lua_State* state, int index);

uint64_t hks_obj_objlen(lua_State* state, const HksObject* object);

}

int hkbInternal_hks_table_getn(hkbInternal::lua_State* state)
{
    hkbInternal::hksL_checktable(state, 1);
    uint64_t length = (state->object >= state->stack)
        ? 0
        : hkbInternal::hks_obj_objlen(state, (const hkbInternal::HksObject*)state->object);
    hkbInternal::StackValue* slot = state->stack;
    slot->type = 3;
    slot->number = (float)(int)length;
    state->stack = slot + 1;
    return 1;
}
}   // namespace f4m_141a42130

// @f4 0x141a42180
// hkbInternal::hks::table_remove   lib-table.cpp:143
namespace f4m_141a42190 {
void hkbInternal_hks_obj_rawgeti(__int64, __int64, int, __int64);
void hkbInternal_hks_obj_rawseti(__int64, __int64, int, __int64);
__int64 hkbInternal_hks_obj_objlen(__int64, __int64);
int hkbInternal_luaL_optinteger(__int64, int, int);
void hkbInternal_hksL_checktable(__int64, int);

int hkbInternal_hks_table_remove(__int64 obj)
{
    __int64 value2;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 ptr;
    unsigned int value12;
    __int64 value13;
    __int64 value14;
    hkbInternal_hksL_checktable(obj, 1);
    __int64 value = *(__int64*)((char*)obj + 0x50);
    if ((unsigned __int64)value >= (unsigned __int64)*(__int64*)((char*)obj + 0x48)) {
        value2 = 0;
    } else {
        value2 = hkbInternal_hks_obj_objlen(obj, value);
    }
    unsigned int value3 = hkbInternal_luaL_optinteger(obj, 2, (unsigned int)value2);
    unsigned int value4 = value3;
    if ((int)value3 >= 1) {
        if ((int)value3 <= (int)(unsigned int)value2) {
            value5 = *(__int64*)((char*)obj + 0x50);
            value6 = *(__int64*)((char*)obj + 0x48);
            hkbInternal_hks_obj_rawgeti(obj, value5, value3, value6);
            *(__int64*)((char*)obj + 0x48) = value6 + 16;
            if ((int)value4 < (int)(unsigned int)value2) {
                do {
                    value7 = *(__int64*)((char*)obj + 0x48);
                    value8 = *(__int64*)((char*)obj + 0x50);
                    value9 = value4 + 1;
                    hkbInternal_hks_obj_rawgeti(obj, value8, value9, value7);
                    value10 = *(__int64*)((char*)obj + 0x50);
                    value11 = value7 + 16;
                    *(__int64*)((char*)obj + 0x48) = value11;
                    hkbInternal_hks_obj_rawseti(obj, value10, value4, value11 + -16);
                    *(__int64*)((char*)obj + 0x48) += (__int64)-16;
                    value4 = value9;
                } while ((int)value9 < (int)(unsigned int)value2);
            }
            ptr = *(__int64*)((char*)obj + 0x48);
            value12 = (unsigned int)value2;
            value13 = ptr + 16;
            *(int*)ptr = 0;
            value14 = *(__int64*)((char*)obj + 0x50);
            *(__int64*)((char*)obj + 0x48) = value13;
            hkbInternal_hks_obj_rawseti(obj, value14, value12, value13 + -16);
            *(__int64*)((char*)obj + 0x48) += (__int64)-16;
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a42190

// @f4 0x141a423e0
// hkbInternal::hks::swap   lib-table.cpp:191
namespace f4m_141a423f0 {
extern void hkbInternal_hks_obj_rawseti(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_swap(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  hkbInternal_hks_obj_rawseti((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  hkbInternal_hks_obj_rawseti((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  return;
}
}   // namespace f4m_141a423f0

// @f4 0x141a42520
// hkbInternal::hks::quicksort   lib-table.cpp:220
namespace f4m_141a42530 {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State;
extern void hks_obj_rawgeti(lua_State *, const HksObject *, int, HksObject *);
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top, *base;
  } m_apistack;
  void get(int index) {
    HksObject *top = m_apistack.top;
    hks_obj_rawgeti(this, m_apistack.base, index, top);
    m_apistack.top = top + 1;
  }
  void removeSecond() {
    HksObject *top = m_apistack.top;
    HksObject *src = top - 1;
    HksObject *dst = src - 1;
    for (int i = 0; i < 2; ++i)
      *dst++ = *src++;
    m_apistack.top = top - 1;
  }
};
namespace hks {
extern int hkbInternal_hks_lessthan(lua_State *, int, int, int);
extern void hkbInternal_hks_swap(lua_State *, int, int);
// src: PC_PDB_2019 0x141a42530
void quicksort(lua_State *s, int l, int r, int flag) {
  if (l >= r)
    return;
  s->get(l);
  s->get(r);
  if (hkbInternal_hks_lessthan(s, -1, -2, flag))
    hkbInternal_hks_swap(s, l, r);
  else
    s->m_apistack.top -= 2;
  if (r - l == 1)
    return;
  int mid = (l + r) / 2;
  s->get(l);
  s->get(mid);
  if (hkbInternal_hks_lessthan(s, -2, -1, flag)) {
    s->removeSecond();
    s->get(r);
    if (hkbInternal_hks_lessthan(s, -2, -1, flag))
      s->m_apistack.top -= 2;
    else
      hkbInternal_hks_swap(s, mid, r);
  } else
    hkbInternal_hks_swap(s, l, mid);
  if (r - l == 2)
    return;
  s->get(mid);
  int i = l + 1, j = r - 1;
  while (i <= j) {
    s->get(i);
    while (hkbInternal_hks_lessthan(s, -1, -2, flag)) {
      --s->m_apistack.top;
      s->get(++i);
    }
    s->get(j);
    while (hkbInternal_hks_lessthan(s, -3, -1, flag)) {
      --s->m_apistack.top;
      s->get(--j);
    }
    if (i <= j) {
      if (i != j)
        hkbInternal_hks_swap(s, i, j);
      else
        s->m_apistack.top -= 2;
      ++i;
      --j;
    } else
      s->m_apistack.top -= 2;
  }
  --s->m_apistack.top;
  quicksort(s, l, j, flag);
  quicksort(s, i, r, flag);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a42530

// @f4 0x141a42880
// hkbInternal::hks::table_sort   lib-table.cpp:319
namespace f4m_141a42890 {
// Havok Script (hks) table library: sort, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TNIL = 0,
        LUA_TFUNCTION = 6,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    namespace hks
    {
        void quicksort(lua_State* L, int lo, int up, int noFunction);
    }

    void hksL_checktable(lua_State* L, int narg);
    size_t hks_obj_objlen(lua_State* L, const HksObject* o);
    void luaL_argcheck(lua_State* L, int cond, int narg, const char* extramsg);

    // a positive index's slot, or null past the top
    __forceinline const HksObject* hks_argslot(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        return o < L->m_top ? o : 0;
    }

    __forceinline size_t hksi_lua_objlen(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return hks_obj_objlen(L, o);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isnil(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return (o->t & 0xf) == LUA_TNIL;
    }

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }
}

extern const char DAT_142dfbe58[];   // "function expected"

// src: PC_PDB_2019 0x141a42890
int hkbInternal_hks_table_sort(hkbInternal::lua_State* L)   // sort
{
    using namespace hkbInternal;
    hksL_checktable(L, 1);
    size_t n = hksi_lua_objlen(L, 1);
    if (n <= 1)   // only one element?
        return 0;
    hksi_lua_settop(L, 2);   // make sure there is two arguments
    const HksObject* f = L->m_base + 1;
    if (!(f < L->m_top && (f->t & 0xf) == LUA_TNIL))   // is there a 2nd argument?
        luaL_argcheck(L, hksi_lua_type(L, 2) == LUA_TFUNCTION, 2, DAT_142dfbe58);
    hks::quicksort(L, 1, (int)n, hksi_lua_isnil(L, 2));
    return 0;
}
}   // namespace f4m_141a42890

// @f4 0x141a43d70
// hkbInternal::LuaPlus::LuaObject::GetByType<hkbInternal::LuaPlus::LuaObject const &,1>   luaobject.cpp:215
namespace f4m_141a43d80 {
struct Vec4_141a43d80 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Allocator_141a43d80 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x30];
    uint8_t* cursor;   
    uint8_t unk50[8];
    uint8_t* end;      
};

struct Context_141a43d80 {
    Allocator_141a43d80* allocator;
    Vec4_141a43d80 first;
    Vec4_141a43d80 second;
};

void hks_CallStack_growApiStack(void* allocator, Allocator_141a43d80* state, uint32_t count);
void hkbInternal_hks_obj_rawget(Allocator_141a43d80* state, uint8_t* dest, uint8_t* src, uint8_t* src2);
void LuaPlus_LuaObject_ctor(void* target, Allocator_141a43d80* state, int flags);

void* LuaPlus_LuaObject_GetByType_6(Context_141a43d80* context, void* target, Vec4_141a43d80* source)
{
    Allocator_141a43d80* state = context->allocator;

    if ((uint8_t*)(state->cursor + 0x20) > state->end)
        hks_CallStack_growApiStack((uint8_t*)state + 0x18, state, 2);

    uint8_t* cursor = state->cursor;
    *(uint64_t*)(cursor) = context->first.x;
    *(uint64_t*)(cursor + 8) = context->first.y;
    uint8_t* next = cursor + 0x10;
    state->cursor = next;
    *(uint64_t*)(next) = source->y;
    *(uint64_t*)(next + 8) = source->z;
    next += 0x10;
    state->cursor = next;

    uint8_t* src2 = next - 0x10;
    hkbInternal_hks_obj_rawget(state, next - 0x20, src2, src2);

    LuaPlus_LuaObject_ctor(target, context->allocator, -1);

    state->cursor -= 0x20;
    return target;
}
}   // namespace f4m_141a43d80

// @f4 0x141a43f00
// hkbInternal::LuaPlus::LuaObject::GetByType<char const *,1>   luaobject.cpp:215
namespace f4m_141a43f10 {
// hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 1>(const char* key) const
// src: PC_PDB_2019 0x141a43f10 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Raw-gets this[key] and returns it as a new LuaObject.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (object type tags)
    enum HksObjectType
    {
        TNIL = 0
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    void hks_obj_rawget(lua_State* s, const HksObject* t, const HksObject* key, HksObject* result);
    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
    // src: Havok Script (CallStack)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
        void* m_global;            // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
    };

namespace LuaPlus
{
    class LuaState;

    class LuaObject
    {
    public:
        LuaObject(LuaState* state, int stackIndex);

        template <typename KeyT, int N>
        LuaObject GetByType(const KeyT key) const;

        LuaState* m_state;         // 00
        HksObject m_object;        // 08
        LuaObject* m_next;         // 18
        LuaObject* m_prev;         // 20
    };

    template <>
    LuaObject LuaObject::GetByType<const char*, 1>(const char* const key) const
    {
        lua_State* L = (lua_State*)m_state;
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);

        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;

        if (key == 0)
        {
            HksObject* nil = L->m_apistack.top;
            nil->t = TNIL;
            L->m_apistack.top = nil + 1;
        }
        else
        {
            hksi_lua_pushlstring(L, key, strlen(key));
        }

        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
        LuaObject ret(m_state, -1);
        L->m_apistack.top -= 2;
        return ret;
    }
}
}
}   // namespace f4m_141a43f10

// @f4 0x141a440c0
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,int const ,0>   luaobject.cpp:246
namespace f4m_141a440d0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}


// Sets this[key] = value (number key and value).
// src: PC_PDB_2019 0x141a440d0
template<>
void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const int, 0>(int key, int value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    hks_pushnumber(L, static_cast<float>(key));
    hks_pushnumber(L, static_cast<float>(value));
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}
}   // namespace f4m_141a440d0

// @f4 0x141a44230
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,bool const ,0>   luaobject.cpp:246
namespace f4m_141a44240 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44240
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const bool, 0>(int key, bool value);
}   // namespace f4m_141a44240

// @f4 0x141a442f0
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,hkbInternal::LPCD::LuaNil const &,0>   luaobject.cpp:246
namespace f4m_141a44300 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44300
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LPCD::LuaNil&, 0>(int key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace f4m_141a44300

// @f4 0x141a44390
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,hkbInternal::LuaPlus::LuaObject const &,0>   luaobject.cpp:246
namespace f4m_141a443a0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a443a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LuaPlus::LuaObject&, 0>(int key, const hkbInternal::LuaPlus::LuaObject& value);
}   // namespace f4m_141a443a0

// @f4 0x141a44500
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,char const *,0>   luaobject.cpp:246
namespace f4m_141a44510 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44510
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const char*, 0>(int key, const char* const value);
}   // namespace f4m_141a44510

// @f4 0x141a445d0
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,int const ,0>   luaobject.cpp:246
namespace f4m_141a445e0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a445e0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const int, 0>(const hkbInternal::LuaPlus::LuaObject& key, int value);
}   // namespace f4m_141a445e0

// @f4 0x141a44740
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,bool const ,0>   luaobject.cpp:246
namespace f4m_141a44750 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44750
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const bool, 0>(const hkbInternal::LuaPlus::LuaObject& key, bool value);
}   // namespace f4m_141a44750

// @f4 0x141a44800
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,hkbInternal::LPCD::LuaNil const &,0>   luaobject.cpp:246
namespace f4m_141a44810 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44810
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const hkbInternal::LPCD::LuaNil&, 0>(const hkbInternal::LuaPlus::LuaObject& key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace f4m_141a44810

// @f4 0x141a448a0
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,hkbInternal::LuaPlus::LuaObject const &,0>   luaobject.cpp:246
namespace f4m_141a448b0 {
namespace hkbInternal {

struct HksObject
{
    uint64_t t;
    void* v;
};

struct lua_State;

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State
{
    char header[0x18];
    hks::CallStack callStack;   // 0x18
    char pad[0x48 - 0x18 - 1];
    HksObject* top;             // 0x48
    char pad2[0x58 - 0x50];
    HksObject* limit;           // 0x58

    void push(const HksObject& o)
    {
        HksObject* p = top;
        p->t = o.t;
        p->v = o.v;
        top = p + 1;
    }
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

namespace LuaPlus {

class LuaObject
{
public:
    template <class K, class V, int N> void SetByType(K key, V val);

    lua_State* m_state;         // 0x00
    HksObject m_object;         // 0x08
    LuaObject* m_next;          // 0x18
    LuaObject* m_prev;          // 0x20
};

// src: PC_PDB_2019 0x141a448b0
template <>
void LuaObject::SetByType<const LuaObject&, const LuaObject&, 0>(const LuaObject& key, const LuaObject& val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    s->push(m_object);
    s->push(key.m_object);
    s->push(val.m_object);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
}   // namespace f4m_141a448b0

// @f4 0x141a44a10
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,char const *,0>   luaobject.cpp:246
namespace f4m_141a44a20 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44a20
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const char*, 0>(const hkbInternal::LuaPlus::LuaObject& key, const char* value);
}   // namespace f4m_141a44a20

// @f4 0x141a44af0
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,int const ,0>   luaobject.cpp:246
namespace f4m_141a44b00 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        uint64_t u64;
        float number;
    } v;
};

struct lua_State;

namespace hks {
struct CallStack {
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hks::CallStack m_callStack;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* m_apiStackTop;
    uint64_t unk50;
    HksObject* m_apiStackLimit;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);

namespace LuaPlus {

class LuaState {
public:
    lua_State m_state;
};

class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;

    template <typename KeyType, typename ValType, int Raw>
    void SetByType(KeyType const key, ValType val);
};

// src: PC_PDB_2019 0x141a44b00
template <>
void LuaObject::SetByType<const char*, const int, 0>(const char* const key, const int val) {
    lua_State* L = &m_state->m_state;
    if (L->m_apiStackTop + 3 > L->m_apiStackLimit) {
        L->m_callStack.growApiStack(L, 3);
    }

    HksObject* obj = L->m_apiStackTop;
    *obj = m_object;
    L->m_apiStackTop = obj + 1;

    if (!key) {
        HksObject* nilObj = L->m_apiStackTop;
        nilObj->t = 0;
        L->m_apiStackTop = nilObj + 1;
    } else {
        hksi_lua_pushlstring(L, key, strlen(key));
    }

    HksObject* top = L->m_apiStackTop;
    top->t = 3;
    top->v.number = static_cast<float>(val);
    L->m_apiStackTop = top + 1;

    HksObject* curTop = L->m_apiStackTop;
    hks_obj_settable(L, curTop - 3, curTop - 2, curTop - 1);
    L->m_apiStackTop -= 3;
}

}
}
}   // namespace f4m_141a44b00

// @f4 0x141a44bd0
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,float const ,0>   luaobject.cpp:246
namespace f4m_141a44be0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44be0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const float, 0>(const char* key, float value);
}   // namespace f4m_141a44be0

// @f4 0x141a44ca0
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,bool const ,0>   luaobject.cpp:246
namespace f4m_141a44cb0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44cb0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const bool, 0>(const char* key, bool value);
}   // namespace f4m_141a44cb0

// @f4 0x141a44d80
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,hkbInternal::LPCD::LuaNil const &,0>   luaobject.cpp:246
namespace f4m_141a44d90 {
// src: PC_PDB_2019 0x141a44d90 (hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const LPCD::LuaNil&>,
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// table[key] = nil: pushes the table, the key and nil on the API stack, stores, then pops the table.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (tagged value: type tag, then the value)
    struct HksObject
    {
        unsigned int t;     // 00
        void* v;            // 08
    };

    enum
    {
        TNIL = 0
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* key, const HksObject* val);

namespace hks
{
    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;            // 00
        void* m_lastrecord;         // 08
        void* m_current;            // 10
        void* m_current_lua_pc;     // 18
        void* m_hook_return_addr;   // 20
        int m_hook_level;           // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];              // 00
        void* m_global;                 // 10
        hks::CallStack m_callStack;     // 18
        hks::ApiStack m_apistack;       // 48
    };

    inline void lua_checkstack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    inline void lua_pushnil(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }

    inline void lua_pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            lua_pushnil(s);
        else
            hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void lua_settable(lua_State* s, int /*index: -3*/)
    {
        HksObject* top = s->m_apistack.top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->m_apistack.top -= 2;
    }

    inline void lua_pop(lua_State* s, int n)
    {
        s->m_apistack.top -= n;
    }

namespace LPCD
{
    // src: PC_PDB_2019 (hkbInternal::LPCD::LuaNil)
    struct LuaNil
    {
    };

    inline void Push(lua_State* L, const char* value) { lua_pushstring(L, value); }
    inline void Push(lua_State* L, const LuaNil&) { lua_pushnil(L); }
}

namespace LuaPlus
{
    class LuaState;

    inline lua_State* LuaState_to_lua_State(LuaState* state) { return (lua_State*)state; }

    // src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject)
    class LuaObject
    {
    private:
        template <typename KeyT, typename ValueT, int N>
        void SetByType(const KeyT key, ValueT val);

        LuaState* m_state;      // 00
        HksObject m_object;     // 08
        LuaObject* m_next;      // 18
        LuaObject* m_prev;      // 20
    };

    template <>
    void LuaObject::SetByType<const char*, const LPCD::LuaNil&, 0>(const char* const key, const LPCD::LuaNil& val)
    {
        lua_State* L = LuaState_to_lua_State(m_state);
        lua_checkstack(L, 3);
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
        LPCD::Push(L, key);
        LPCD::Push(L, val);
        lua_settable(L, -3);
        lua_pop(L, 1);
    }
}
}
}   // namespace f4m_141a44d90

// @f4 0x141a44e40
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,hkbInternal::LuaPlus::LuaObject const &,0>   luaobject.cpp:246
namespace f4m_141a44e50 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int              m_type;
    char             m_padding[4];
    unsigned __int64 m_value;
};

namespace hks {

struct ApiStack {
    HksObject* m_top;
    void*      m_padding;
    HksObject* m_last;
};

struct CallStack {
    char m_data[48];
    void growApiStack(lua_State* state, int count);
};

} // namespace hks

struct lua_State {
    char           m_chunk[0x18];
    hks::CallStack m_callStack;
    hks::ApiStack  m_apiStack;
    char           m_rest[0xE8];
};

void hksi_lua_pushlstring(lua_State* state, char const* str, size_t len);
void hks_obj_settable(lua_State* state, HksObject const* table, HksObject const* key, HksObject const* value);

namespace LuaPlus {

class LuaObject {
public:
    template <typename T, typename U, int N>
    void SetByType(T const key, U const& val);

    lua_State* m_state;
    HksObject  m_object;
};

// src: PC_PDB_2019 0x141a44e50
template <>
void LuaObject::SetByType<char const*, hkbInternal::LuaPlus::LuaObject const&, 0>(
    char const* const key, hkbInternal::LuaPlus::LuaObject const& val)
{
    lua_State* state = m_state;
    hks::ApiStack& stack = state->m_apiStack;
    if (stack.m_top + 3 > stack.m_last)
        state->m_callStack.growApiStack(state, 3);

    HksObject* table = stack.m_top;
    *table = m_object;
    HksObject* keyObject = table + 1;
    stack.m_top = keyObject;

    if (!key) {
        keyObject->m_type = 0;
        stack.m_top = keyObject + 1;
    } else {
        hksi_lua_pushlstring(state, key, strlen(key));
    }

    HksObject* top = stack.m_top;
    *top = val.m_object;
    stack.m_top = ++top;

    hks_obj_settable(state, top - 3, top - 2, top - 1);
    stack.m_top -= 3;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace f4m_141a44e50

// @f4 0x141a44f10
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,void *,0>   luaobject.cpp:246
namespace f4m_141a44f20 {
// src: PC_PDB_2019 0x141a44f20
namespace hkbInternal {
struct HksObject { int type; unsigned flags; void* value; };
struct lua_State;
namespace hks { class CallStack { char state[48]; public: void growApiStack(lua_State*,int); }; }
struct lua_State {
    char stateHeader[24]; hks::CallStack calls; HksObject* top; HksObject* base; HksObject* limit;
};
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
void hks_obj_settable(lua_State*,const HksObject*,const HksObject*,const HksObject*);
namespace LuaPlus {
class LuaObject {
    lua_State* state;
    HksObject object;
    template<class K,class V,int mode> void SetByType(const K,const V);
};
template<> void LuaObject::SetByType<const char*,void*,0>(const char* const key,void* const val) {
    lua_State* s = state;
    if (s->top + 3 > s->limit) s->calls.growApiStack(s,3);
    HksObject* top = s->top;
    *top = object;
    s->top = top+1;
    if (!key) { top=s->top; top->type = 0; s->top=top+1; }
    else hksi_lua_pushlstring(s,key,strlen(key));
    top=s->top;
    top->value = val;
    top->type = 2;
    s->top = top+1;
    hks_obj_settable(s,s->top-3,s->top-2,s->top-1);
    s->top -= 3;
}
} }
}   // namespace f4m_141a44f20

// @f4 0x141a44fe0
// hkbInternal::LuaPlus::LuaObject::SetByType<char const *,char const *,0>   luaobject.cpp:246
namespace f4m_141a44ff0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44ff0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const char*, 0>(const char* key, const char* value);
}   // namespace f4m_141a44ff0

// @f4 0x141a48b10
// hkbInternal::hks::IProfiler::IProfiler   instructionprofiler.cpp:25
namespace f4m_141a48b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142df8b78[];

Object* hks_IProfiler_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142df8b78;
    return apArg1;
}
}   // namespace f4m_141a48b20

// @f4 0x141a494d0
// hkbInternal::hks::StringReader::StringReader   lib-serialize.cpp:52
namespace f4m_141a494e0 {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, unsigned __int64* len);

namespace hks {

enum AllocTypes { HKS_MEMCAT_STRING_READER = 22 };   // type name from the callee symbol; enumerator named here, value from the call

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// Reads a chunk from a Lua string on top of the stack.  src: PC_PDB_2019
class StringReader {
public:
    StringReader(lua_State* L);

    char* m_data;
    unsigned __int64 m_dataSize;
    unsigned __int64 m_size;
    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a494e0
StringReader::StringReader(lua_State* L)
{
    m_state = L;
    const char* str = luaL_checklstring(L, -1, &m_dataSize);
    m_size = m_dataSize;
    m_data = static_cast<char*>(getMemoryNoHeader(m_state, m_size, HKS_MEMCAT_STRING_READER));
    memcpy(m_data, str, m_size);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace f4m_141a494e0

// @f4 0x141a4b160
// hkbInternal::hks::`anonymous namespace'::SafePattern::operator*   lib-string-regex.cpp:455
namespace f4m_141a4b170 {
struct Cursor_141a4b170 {
    uint8_t* begin;
    uint8_t* limit;
};

uint8_t hks_SafePattern_op_times(Cursor_141a4b170* cursor)
{
    uint8_t result = 0;
    uint8_t* p = cursor->begin;
    if (p <= cursor->limit)
        result = *p;
    return result;
}
}   // namespace f4m_141a4b170

// @f4 0x141a4b510
// hkbInternal::LuaPlus::LuaStateOutFile::`scalar deleting destructor'
namespace f4m_141a4b520 {
void op_delete(void*);
void LuaPlus_LuaStateOutFile_dtor(void*, int);

void* LuaPlus_LuaStateOutFile_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LuaPlus_LuaStateOutFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b520

// @f4 0x141a4b680
// hkbInternal::hks::StringPinner::`scalar deleting destructor'
namespace f4m_141a4b690 {
void op_delete(void*);
void hks_StringPinner_dtor(void*, int);

void* hks_StringPinner_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    hks_StringPinner_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b690

// @f4 0x141a4e6a0
// hkbInternal::hks::FrequencyProfiler::destroy   instructionprofiler.cpp:59
namespace f4m_141a4e6b0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct IProfiler {
    virtual ~IProfiler();
    virtual void destroy(lua_State* s) = 0;
};

struct FrequencyProfiler : IProfiler {
    virtual void destroy(lua_State* s);
};

// src: PC_PDB_2019 0x141a4e6b0
void FrequencyProfiler::destroy(lua_State* s) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a4e6b0

// @f4 0x141a4ee60
// frexp   math.h:523
namespace f4m_141a4ee70 {
float frexp_f(float _X, int * _Y)
{
    double result = frexp((double)_X, _Y);
    return (float)result;
}
}   // namespace f4m_141a4ee70

// @f4 0x141a50dc0
// hkbInternal::hksAlloc   memory.cpp:18
namespace f4m_141a50dd0 {
extern void (*imp_aligned_malloc)(void);

void hkbInternal_hksAlloc(void)
{
    imp_aligned_malloc();
    return;
}
}   // namespace f4m_141a50dd0

// @f4 0x141a50dd0
// hkbInternal::hksFree   memory.cpp:23
namespace f4m_141a50de0 {
extern void (*imp_aligned_free)(void);

void hkbInternal_hksFree(void)
{
    imp_aligned_free();
    return;
}
}   // namespace f4m_141a50de0

// @f4 0x141a50ea0
// hkbInternal::hks_obj_getstack   hksobject.inl:273
namespace f4m_141a50eb0 {
// src: PC_PDB_2019 0x141a50eb0

namespace hkbInternal {

struct HksObject_141a50eb0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a50eb0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a50eb0 m_upvalues[1];
};

struct HksGlobal_141a50eb0 {
    uint8_t pad00[0x1c8];
    HksObject_141a50eb0 m_registry;
};

struct ApiStack_141a50eb0 {
    HksObject_141a50eb0* top;
    HksObject_141a50eb0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a50eb0 {
    uint8_t pad00[0x10];
    HksGlobal_141a50eb0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a50eb0 m_apistack;
    void* pending;
    HksObject_141a50eb0 globals;
    HksObject_141a50eb0 m_cEnv;
};

void hks_obj_getstack(lua_State_141a50eb0* s, int index, HksObject_141a50eb0* out) {
    HksObject_141a50eb0* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            out->t = 0;
            return;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a50eb0* cl = reinterpret_cast<CClosure_141a50eb0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a50eb0* cl = reinterpret_cast<CClosure_141a50eb0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    *out = *o;
}

} // namespace hkbInternal
}   // namespace f4m_141a50eb0

// @f4 0x141a50fd0
// hkbInternal::hks_obj_isifunction   hksobject.inl:58
namespace f4m_141a50fe0 {
struct Object
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isifunction(Object* object)
{
    return (object->unknown000 & 0xf) == 9;
}
}   // namespace f4m_141a50fe0

// @f4 0x141a50ff0
// hkbInternal::hks_obj_isstring   hksobject.inl:72
namespace f4m_141a51000 {
int hkbInternal_hks_obj_isstring(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 3 <= 1;
}
}   // namespace f4m_141a51000

// @f4 0x141a51010
// hkbInternal::hks_obj_isstruct   hksobject.inl:91
namespace f4m_141a51020 {
struct Object
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isstruct(Object* object)
{
    return (object->unknown000 & 0xf) == 0xc;
}
}   // namespace f4m_141a51020

// @f4 0x141a51040
// hkbInternal::hks_obj_isthread   hksobject.inl:99
namespace f4m_141a51050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int hkbInternal_hks_obj_isthread(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 8;
}
}   // namespace f4m_141a51050

// @f4 0x141a51070
// hkbInternal::hks_obj_newboolean   hksobject.inl:113
namespace f4m_141a51080 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};


bool hkbInternal_hks_obj_newboolean(int apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    apArg2->m8 = (apArg1 != 0);
    return (apArg1 != 0);
}
}   // namespace f4m_141a51080

// @f4 0x141a510b0
// hkbInternal::hks_obj_newlightuserdata   hksobject.inl:133
namespace f4m_141a510c0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


void hkbInternal_hks_obj_newlightuserdata(void* apArg1, Object* apArg2)
{
    apArg2->m8 = apArg1;
    apArg2->m0 = 2;
}
}   // namespace f4m_141a510c0

// @f4 0x141a510d0
// hkbInternal::hks_obj_newnumber   hksobject.inl:123
namespace f4m_141a510e0 {
namespace hkbInternal
{
// Tag of the value an object slot holds.
enum HksType
{
    HKS_OBJ_TYPE_NUMBER = 3
};

// The payload of one script value.
union HksValue
{
    void* p;
    double d;
    float n;
};

struct HksObject
{
    unsigned int t;   // 0x00
    HksValue v;       // 0x08
};

void hks_obj_newnumber(float n, HksObject* ret);
}

// src: PC_PDB_2019 0x141a510e0
void hkbInternal::hks_obj_newnumber(float n, hkbInternal::HksObject* ret)
{
    ret->v.n = n;
    ret->t = hkbInternal::HKS_OBJ_TYPE_NUMBER;
}
}   // namespace f4m_141a510e0

// @f4 0x141a510e0
// hkbInternal::hks_obj_pop   hksobject.inl:267
namespace f4m_141a510f0 {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a510f0

namespace hkbInternal
{
union HksValue
{
    void* m_pointer;
    double m_number;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type; // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;       // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;   // 0x00
    hks::HksGlobal* m_global;    // 0x10
    hks::CallStack m_callStack;  // 0x18
    hks::ApiStack m_apistack;    // 0x48
};

void hks_obj_pop(lua_State* s, HksObject* ret)
{
    HksObject* top = s->m_apistack.m_top;
    HksObject value = top[-1];
    s->m_apistack.m_top = top - 1;
    *ret = value;
}
}
}   // namespace f4m_141a510f0

// @f4 0x141a51140
// hkbInternal::hks_obj_tointeger   hksobject.inl:287
namespace f4m_141a51150 {
// src: PC_PDB_2019 0x141a51150

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* s, const HksObject* obj);

int hks_obj_tointeger(lua_State* s, const HksObject* obj)
{
    return (int)hks_obj_tonumber(s, obj);
}
}
}   // namespace f4m_141a51150

// @f4 0x141a511d0
// hkbInternal::hks_obj_tothread   hksobject.inl:239
namespace f4m_141a511e0 {
// Returns the pointer payload when the low four type bits of the header equal 8, else null. Name unknown.
struct FUN_141a511e0_Value
{
    unsigned int uiFlags;  // 00
    void* pPayload;        // 08
};

void* hkbInternal_hks_obj_tothread(const FUN_141a511e0_Value* apValue)
{
    if ((apValue->uiFlags & 0xF) == 8)
    {
        return apValue->pPayload;
    }
    return nullptr;
}
}   // namespace f4m_141a511e0

// @f4 0x141a51220
// hkbInternal::hksi_hks_isstruct   lua_impl.inl:314
namespace f4m_141a51230 {
namespace hkbInternal {

struct HksObject_141a51230 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51230 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51230 m_upvalues[1];
};

struct HksGlobal_141a51230 {
    uint8_t pad00[0x1c8];
    HksObject_141a51230 m_registry;
};

struct ApiStack_141a51230 {
    HksObject_141a51230* top;
    HksObject_141a51230* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51230 {
    uint8_t pad00[0x10];
    HksGlobal_141a51230* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51230 m_apistack;
    void* pending;
    HksObject_141a51230 globals;
    HksObject_141a51230 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has the Havok struct type tag.
// src: PC_PDB_2019 0x141a51230
int hksi_hks_isstruct(lua_State_141a51230* s, int index) {
    HksObject_141a51230* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51230* cl = reinterpret_cast<CClosure_141a51230*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51230* cl = reinterpret_cast<CClosure_141a51230*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 12;
}

} // namespace hkbInternal
}   // namespace f4m_141a51230

// @f4 0x141a51330
// hkbInternal::hksi_lua_checkstack   lua_impl.inl:1122
namespace f4m_141a51340 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* state, int count);
        };
    }

    struct StackValue
    {
        uint8_t data[16];
    };

    struct lua_State
    {
        uint8_t unknown000[0x18];
        hks::CallStack callStack;
        uint8_t unknown019[0x2F];
        StackValue* unknown048;
        uint8_t unknown050[8];
        StackValue* unknown058;
    };

    int hkbInternal_hksi_lua_checkstack(lua_State* state, int count)
    {
        if (count > 0 && state->unknown048 + count > state->unknown058)
            state->callStack.growApiStack(state, count);
        return 1;
    }
}
}   // namespace f4m_141a51340

// @f4 0x141a51370
// hkbInternal::hksi_lua_equal   lua_impl.inl:1021
namespace f4m_141a51380 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_equal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr_141a51380(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a51380
int hksi_lua_cmp_141a51380(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr_141a51380(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr_141a51380(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_equal(L, o1, o2);
}
}   // namespace f4m_141a51380

// @f4 0x141a51510
// hkbInternal::hksi_lua_getfenv   lua_impl.inl:1059
namespace f4m_141a51520 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* result);

// src: PC_PDB_2019 0x141a51520
void hksi_lua_getfenv(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
        {
            t = s->base + index - 1;
            if (t >= s->top)
                goto pushNil;
        }
        else if (index >= 0)
            goto pushNil;
        else
        {
            t = s->top + index;
            if (t < s->base)
                goto pushNil;
        }
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    {
        HksObject* top = s->top;
        hks_obj_getfenv(s, t, top);
        s->top = top + 1;
        return;
    }
pushNil:
    HksObject* old = s->top;
    HksObject* top = old + 1;
    old->t = 0;
    s->top = top;
}

}
}   // namespace f4m_141a51520

// @f4 0x141a51600
// hkbInternal::hksi_lua_getfield   lua_impl.inl:1103
namespace f4m_141a51610 {
struct Value_141a51610
{
    uint32_t type;                       
    uint32_t unk04;                      
    uint64_t data;                       
};

struct Owner_141a51610
{
    uint8_t unk0000[0x18];               
    uint64_t value18;                    
    uint8_t unk0020[0x10];               
    Value_141a51610 values[1];           
};

struct OwnerRef_141a51610
{
    Owner_141a51610* owner;              
};

struct Unknown10_141a51610
{
    uint8_t unk0000[0x1c8];              
    Value_141a51610 value1c8;            
};

struct Object_141a51610
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    Unknown10_141a51610* unk10;          
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    Value_141a51610* cursor;             
    Value_141a51610* values;             
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    Value_141a51610 value70;             
    Value_141a51610 value80;             
};

static inline Owner_141a51610* ownerOf_141a51610(Value_141a51610* values)
{
    return ((OwnerRef_141a51610*)values - 1)->owner;
}

void hkbInternal_hksi_lua_pushlstring(Object_141a51610* object, const char* text, size_t length);
Value_141a51610* hkbInternal_hks_obj_getfield(Value_141a51610* result, Object_141a51610* object, Value_141a51610 first, Value_141a51610 second);

void hkbInternal_hksi_lua_getfield(Object_141a51610* object, int index, const char* text)
{
    Value_141a51610* source;

    if (index > -10000)
    {
        if (index > 0)
            source = &(object->values - 1)[index];
        else
            source = &object->cursor[index];
    }
    else if (index == -10000)
    {
        source = &object->unk10->value1c8;
    }
    else if (index == -10002)
    {
        source = &object->value70;
    }
    else if (index == -10001)
    {
        Owner_141a51610* owner = ownerOf_141a51610(object->values);
        object->value80.data = owner->value18;
        source = &object->value80;
        source->type = 5;
    }
    else
    {
        Owner_141a51610* owner = ownerOf_141a51610(object->values);
        source = &owner->values[-10003 - index];
    }

    Value_141a51610 value = *source;

    if (!text)
    {
        Value_141a51610* slot = object->cursor;
        slot->type = 0;
        object->cursor = slot + 1;
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(object, text, strlen(text));
    }

    Value_141a51610 second = object->cursor[-1];
    Value_141a51610 first = value;
    Value_141a51610 result;
    Value_141a51610* combined = hkbInternal_hks_obj_getfield(&result, object, first, second);
    Value_141a51610 combinedValue = *combined;
    Value_141a51610* slot = object->cursor - 1;
    *slot = combinedValue;
    object->cursor = slot + 1;
}
}   // namespace f4m_141a51610

// @f4 0x141a51730
// hkbInternal::hksi_lua_getglobal   lua_impl.inl:1165
namespace f4m_141a51740 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_getglobal@hkbInternal@@YAXPEAUlua_State@1@PEBD@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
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
namespace hkbInternal {
	void hksi_lua_getglobal(hkbInternal::lua_State * s, char const * k);
}
namespace hkbInternal {
	void hksi_lua_pushlstring(hkbInternal::lua_State * s, char const * str, unsigned __int64 l);
}
namespace hkbInternal {
	hkbInternal::HksObject hks_obj_getfield(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject key);
}
// ref: Lua 5.1.5 lapi.c lua_getglobal (MIT), the base of Havok Script
namespace hkbInternal {
void hksi_lua_getglobal(lua_State* s, const char* name)
{
    HksObject g = s->globals;
    if (!name)
    {
        hks::ApiStack& a = s->m_apistack; HksObject* t = a.top; t[0].t = 0; a.top = t + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, name, strlen(name));
    }
    hks::ApiStack& st = s->m_apistack;
    HksObject r = hks_obj_getfield(s, g, st.top[-1]);
    HksObject* top = st.top;
    top[-1] = r;
    st.top = top;
}
}
}   // namespace f4m_141a51740

// @f4 0x141a517c0
// hkbInternal::hksi_lua_getmetatable   lua_impl.inl:1191
namespace f4m_141a517d0 {
struct HksObject {
    uint64_t a;
    uint64_t b;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint64_t reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    uint8_t base70;
};

int hkbInternal_hks_obj_getmetatable(lua_State* L, const HksObject* obj, HksObject* out);

int hkbInternal_hksi_lua_getmetatable(lua_State* L, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(L->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)L->top) {
                goto fail;
            }
            goto common;
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)L->top + ((int64_t)index << 4));
            if ((uint8_t*)obj >= (uint8_t*)L->stack) {
                goto common;
            }
            goto fail;
        } else {
            goto fail;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(*(uint8_t**)((uint8_t*)L + 0x10) + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = (const HksObject*)&L->base70;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = L->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        *(uint32_t*)((uint8_t*)L + 0x80) = 5;
        *(uint64_t*)((uint8_t*)L + 0x88) = value;
        obj = (const HksObject*)((uint8_t*)L + 0x80);
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = L->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
common:
    HksObject* top = L->top;
    if (hkbInternal_hks_obj_getmetatable(L, obj, top)) {
        L->top = top + 1;
        return 1;
    }
    return 0;
fail:
    return 0;
}
}   // namespace f4m_141a517d0

// @f4 0x141a518b0
// hkbInternal::hksi_lua_gettable   lua_impl.inl:1238
namespace f4m_141a518c0 {
namespace hkbInternal
{
    struct HksObject
    {
        int32_t t;
        int32_t pad;
        void* v;
    };

    struct CClosure
    {
        int64_t unk00;
        int64_t unk08;
        int64_t unk10;
        void* m_env;
        int64_t unk20;
        int64_t unk28;
        HksObject m_upvalues[1];
    };

    namespace hks
    {
        struct HksGlobal
        {
            int64_t pad[57];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        int64_t header00;
        int64_t header08;
        hks::HksGlobal* m_global;
        int64_t callStack[6];
        hks::ApiStack m_apistack;
        void* pending;
        HksObject globals;
        HksObject m_cEnv;
    };

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);

    // src: PC_PDB_2019 0x141a518c0
    void hksi_lua_gettable(lua_State* s, int index)
    {
        const HksObject* table;
        if (index > -10000)
        {
            if (index > 0)
            {
                table = (s->m_apistack.base - 1) + index;
            }
            else
            {
                table = s->m_apistack.top + index;
            }
        }
        else if (index == -10000)
        {
            table = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            table = &s->globals;
        }
        else if (index == -10001)
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            void* env = func->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v = env;
            table = &s->m_cEnv;
        }
        else
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            table = &func->m_upvalues[-10003 - index];
        }

        HksObject result = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
        s->m_apistack.top[-1] = result;
    }
}
}   // namespace f4m_141a518c0

// @f4 0x141a519a0
// hkbInternal::hksi_lua_insert   lua_impl.inl:895
namespace f4m_141a519b0 {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a519b0
void hksi_lua_insert(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    int distance;
    if (index > 0)
        distance = static_cast<int>(top - s->m_apistack.base) - index + 1;
    else
        distance = -index;

    HksObject* source = top - 1;
    HksObject value = *source;
    HksObject* dest = source;
    ptrdiff_t count = distance;
    if (count > 1) {
        ptrdiff_t remaining = count - 1;
        do {
            HksObject* from = dest - 1;
            *dest = *from;
            dest = from;
            --remaining;
        } while (remaining != 0);
    }
    *(top - count) = value;
    s->m_apistack.top = top;
}
}
}   // namespace f4m_141a519b0

// @f4 0x141a51a20
// hkbInternal::hksi_lua_isboolean   lua_impl.inl:160
namespace f4m_141a51a30 {
namespace hkbInternal {

struct HksObject_141a51a30 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51a30 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51a30 m_upvalues[1];
};

struct HksGlobal_141a51a30 {
    uint8_t pad00[0x1c8];
    HksObject_141a51a30 m_registry;
};

struct ApiStack_141a51a30 {
    HksObject_141a51a30* top;
    HksObject_141a51a30* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51a30 {
    uint8_t pad00[0x10];
    HksGlobal_141a51a30* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51a30 m_apistack;
    void* pending;
    HksObject_141a51a30 globals;
    HksObject_141a51a30 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 1 (boolean).
// src: PC_PDB_2019 0x141a51a30
int hksi_lua_isboolean(lua_State_141a51a30* s, int index) {
    HksObject_141a51a30* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51a30* cl = reinterpret_cast<CClosure_141a51a30*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51a30* cl = reinterpret_cast<CClosure_141a51a30*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a51a30

// @f4 0x141a51b10
// hkbInternal::hksi_lua_iscfunction   lua_impl.inl:228
namespace f4m_141a51b20 {
namespace hkbInternal {

struct HksObject_141a51b20 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51b20 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51b20 m_upvalues[1];
};

struct HksGlobal_141a51b20 {
    uint8_t pad00[0x1c8];
    HksObject_141a51b20 m_registry;
};

struct ApiStack_141a51b20 {
    HksObject_141a51b20* top;
    HksObject_141a51b20* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51b20 {
    uint8_t pad00[0x10];
    HksGlobal_141a51b20* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51b20 m_apistack;
    void* pending;
    HksObject_141a51b20 globals;
    HksObject_141a51b20 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 10.
// src: PC_PDB_2019 0x141a51b20
int hksi_lua_iscfunction(lua_State_141a51b20* s, int index) {
    HksObject_141a51b20* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51b20* cl = reinterpret_cast<CClosure_141a51b20*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51b20* cl = reinterpret_cast<CClosure_141a51b20*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 10;
}

} // namespace hkbInternal
}   // namespace f4m_141a51b20

// @f4 0x141a51c00
// hkbInternal::hksi_lua_isfunction   lua_impl.inl:262
namespace f4m_141a51c10 {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int hkbInternal_hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < (uint8_t*)s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = (obj->t & 0xf) - 9;
    return t <= 1;
}
}   // namespace f4m_141a51c10

// @f4 0x141a51d00
// hkbInternal::hksi_lua_isifunction   lua_impl.inl:245
namespace f4m_141a51d10 {
namespace hkbInternal {

struct HksObject_141a51d10 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51d10 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51d10 m_upvalues[1];
};

struct HksGlobal_141a51d10 {
    uint8_t pad00[0x1c8];
    HksObject_141a51d10 m_registry;
};

struct ApiStack_141a51d10 {
    HksObject_141a51d10* top;
    HksObject_141a51d10* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51d10 {
    uint8_t pad00[0x10];
    HksGlobal_141a51d10* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51d10 m_apistack;
    void* pending;
    HksObject_141a51d10 globals;
    HksObject_141a51d10 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 9.
// src: PC_PDB_2019 0x141a51d10
int hksi_lua_isifunction(lua_State_141a51d10* s, int index) {
    HksObject_141a51d10* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51d10* cl = reinterpret_cast<CClosure_141a51d10*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51d10* cl = reinterpret_cast<CClosure_141a51d10*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 9;
}

} // namespace hkbInternal
}   // namespace f4m_141a51d10

// @f4 0x141a51df0
// hkbInternal::hksi_lua_isnil   lua_impl.inl:177
namespace f4m_141a51e00 {
// src: PC_PDB_2019 0x141a51e00

namespace hkbInternal {

struct HksObject_141a51e00 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51e00 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51e00 m_upvalues[1];
};

struct HksGlobal_141a51e00 {
    uint8_t pad00[0x1c8];
    HksObject_141a51e00 m_registry;
};

struct ApiStack_141a51e00 {
    HksObject_141a51e00* top;
    HksObject_141a51e00* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51e00 {
    uint8_t pad00[0x10];
    HksGlobal_141a51e00* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51e00 m_apistack;
    void* pending;
    HksObject_141a51e00 globals;
    HksObject_141a51e00 m_cEnv;
};



int hksi_lua_isnil(lua_State_141a51e00* s, int index) {
    HksObject_141a51e00* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51e00* cl = reinterpret_cast<CClosure_141a51e00*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51e00* cl = reinterpret_cast<CClosure_141a51e00*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (o->t & 0xF) == 0;
}

} // namespace hkbInternal
}   // namespace f4m_141a51e00

// @f4 0x141a51ed0
// hkbInternal::hksi_lua_isnone   lua_impl.inl:366
namespace f4m_141a51ee0 {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

enum {
    RegistryIndex = -10000,
    EnvironmentIndex = -10001
};

// src: PC_PDB_2019 0x141a51ee0
int hksi_lua_isnone(lua_State* s, int index) {
    int none;
    if (index > RegistryIndex) {
        if (index > 0) {
            none = s->m_apistack.base - 1 + index >= s->m_apistack.top;
        } else if (index < 0) {
            none = s->m_apistack.top + index < s->m_apistack.base;
        } else {
            none = 1;
        }
    } else {
        none = 0;
        if (index == EnvironmentIndex) {
            hks::Table* environment = s->m_apistack.base[-1].v.closure->m_environment;
            s->m_cEnv.t = HksObject::TTable;
            s->m_cEnv.v.table = environment;
        }
    }
    return none;
}
}
}   // namespace f4m_141a51ee0

// @f4 0x141a51f50
// hkbInternal::hksi_lua_isnumber   lua_impl.inl:194
namespace f4m_141a51f60 {
// src: PC_PDB_2019 0x141a51f60

namespace hkbInternal {

struct HksObject_141a51f60 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a51f60 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a51f60 m_upvalues[1];
};

struct HksGlobal_141a51f60 {
    uint8_t pad00[0x1c8];
    HksObject_141a51f60 m_registry;
};

struct ApiStack_141a51f60 {
    HksObject_141a51f60* top;
    HksObject_141a51f60* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a51f60 {
    uint8_t pad00[0x10];
    HksGlobal_141a51f60* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a51f60 m_apistack;
    void* pending;
    HksObject_141a51f60 globals;
    HksObject_141a51f60 m_cEnv;
};

extern "C" int hkbInternal_hks_obj_isnumber(void* s, void* o);

int hksi_lua_isnumber(lua_State_141a51f60* s, int index) {
    HksObject_141a51f60* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a51f60* cl = reinterpret_cast<CClosure_141a51f60*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a51f60* cl = reinterpret_cast<CClosure_141a51f60*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_isnumber(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a51f60

// @f4 0x141a52010
// hkbInternal::hksi_lua_isstring   lua_impl.inl:279
namespace f4m_141a52020 {
namespace hkbInternal
{

struct HksObject
{
    uint32_t t;
    uint32_t pad04;
    void* v;
};

struct CClosure
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* m_env;
    uint64_t unk20;
    uint64_t unk28;
    HksObject m_upvalues[1];
};

namespace hks
{

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct HksGlobal
{
    uint64_t unk00[57];
    HksObject m_registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    uint64_t m_callStack[6];
    hks::ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isstring(lua_State* s, int index);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a52020
int hkbInternal::hksi_lua_isstring(hkbInternal::lua_State* s, int index)
{
    const HksObject* obj;
    if (index > -10000)
    {
        if (index > 0)
        {
            HksObject* candidate = s->m_apistack.base + index - 1;
            if (candidate < s->m_apistack.top)
            {
                obj = candidate;
                goto check_type;
            }
        }
        else if (index < 0)
        {
            HksObject* candidate = s->m_apistack.top + index;
            if (candidate >= s->m_apistack.base)
            {
                obj = candidate;
                goto check_type;
            }
        }
        return 0;
    }
    else if (index == -10000)
    {
        obj = &s->m_global->m_registry;
    }
    else if (index == -10002)
    {
        obj = &s->globals;
    }
    else if (index == -10001)
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        void* env = c->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        obj = &s->m_cEnv;
    }
    else
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        obj = &c->m_upvalues[-10003 - index];
    }

check_type:
    if (((obj->t & 0xF) - 3u) <= 1u)
        return 1;
    return 0;
}
}   // namespace f4m_141a52020

// @f4 0x141a52110
// hkbInternal::hksi_lua_istable   lua_impl.inl:296
namespace f4m_141a52120 {
// src: PC_PDB_2019 0x141a52120

namespace hkbInternal {

struct HksObject_141a52120 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a52120 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a52120 m_upvalues[1];
};

struct HksGlobal_141a52120 {
    uint8_t pad00[0x1c8];
    HksObject_141a52120 m_registry;
};

struct ApiStack_141a52120 {
    HksObject_141a52120* top;
    HksObject_141a52120* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a52120 {
    uint8_t pad00[0x10];
    HksGlobal_141a52120* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a52120 m_apistack;
    void* pending;
    HksObject_141a52120 globals;
    HksObject_141a52120 m_cEnv;
};



int hksi_lua_istable(lua_State_141a52120* s, int index) {
    HksObject_141a52120* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a52120* cl = reinterpret_cast<CClosure_141a52120*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a52120* cl = reinterpret_cast<CClosure_141a52120*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    int t = o->t & 0xF; return t == 5 || t == 0xC;
}

} // namespace hkbInternal
}   // namespace f4m_141a52120

// @f4 0x141a521d0
// hkbInternal::hksi_lua_isthread   lua_impl.inl:332
namespace f4m_141a521e0 {
namespace hkbInternal {

struct HksObject_141a521e0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a521e0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a521e0 m_upvalues[1];
};

struct HksGlobal_141a521e0 {
    uint8_t pad00[0x1c8];
    HksObject_141a521e0 m_registry;
};

struct ApiStack_141a521e0 {
    HksObject_141a521e0* top;
    HksObject_141a521e0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a521e0 {
    uint8_t pad00[0x10];
    HksGlobal_141a521e0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a521e0 m_apistack;
    void* pending;
    HksObject_141a521e0 globals;
    HksObject_141a521e0 m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 8.
// src: PC_PDB_2019 0x141a521e0
int hksi_lua_isthread(lua_State_141a521e0* s, int index) {
    HksObject_141a521e0* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a521e0* cl = reinterpret_cast<CClosure_141a521e0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a521e0* cl = reinterpret_cast<CClosure_141a521e0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 8;
}

} // namespace hkbInternal
}   // namespace f4m_141a521e0

// @f4 0x141a522c0
// hkbInternal::hksi_lua_isuserdata   lua_impl.inl:349
namespace f4m_141a522d0 {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int hkbInternal_hksi_lua_isuserdata(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < (uint8_t*)s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = obj->t & 0xf;
    if (t == 7 || t == 2) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a522d0

// @f4 0x141a52380
// hkbInternal::hksi_lua_lessthan   lua_impl.inl:1002
namespace f4m_141a52390 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_lessthan(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr_141a52390(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a52390
int hksi_lua_cmp_141a52390(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr_141a52390(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr_141a52390(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_lessthan(L, o1, o2);
}
}   // namespace f4m_141a52390

// @f4 0x141a52610
// hkbInternal::hksi_lua_objlen   lua_impl.inl:1397
namespace f4m_141a52620 {
// src: PC_PDB_2019 0x141a52620

namespace hkbInternal {

struct HksObject_141a52620 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a52620 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a52620 m_upvalues[1];
};

struct HksGlobal_141a52620 {
    uint8_t pad00[0x1c8];
    HksObject_141a52620 m_registry;
};

struct ApiStack_141a52620 {
    HksObject_141a52620* top;
    HksObject_141a52620* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a52620 {
    uint8_t pad00[0x10];
    HksGlobal_141a52620* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a52620 m_apistack;
    void* pending;
    HksObject_141a52620 globals;
    HksObject_141a52620 m_cEnv;
};

extern "C" size_t hkbInternal_hks_obj_objlen(void* s, void* o);

size_t hksi_lua_objlen(lua_State_141a52620* s, int index) {
    HksObject_141a52620* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a52620* cl = reinterpret_cast<CClosure_141a52620*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a52620* cl = reinterpret_cast<CClosure_141a52620*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_objlen(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a52620

// @f4 0x141a526e0
// hkbInternal::hksi_lua_pushboolean   lua_impl.inl:382
namespace f4m_141a526f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_lua_pushboolean(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a526f0

// @f4 0x141a52720
// hkbInternal::hksi_lua_pushlightuserdata   lua_impl.inl:446
namespace f4m_141a52730 {
void hkbInternal_hksi_lua_pushlightuserdata(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a52730

// @f4 0x141a52ce0
// hkbInternal::hksi_lua_pushvalue   lua_impl.inl:836
namespace f4m_141a52cf0 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        void* ptr;
        uint64_t raw;
    } v;
};

struct CClosure {
    uint8_t pad0[0x18];
    void* m_env;
    uint8_t pad1[0x10];
    HksObject m_upvalues[1];
};

namespace hks {

struct HksGlobal {
    uint8_t pad0[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* bottom;
    HksObject* end;
};

} // namespace hks

struct lua_State {
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad1[0x30];
    hks::ApiStack m_apistack;
    uint8_t pad2[0x08];
    HksObject globals;
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a52cf0
void hksi_lua_pushvalue(lua_State* s, int index) {
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.base + index - 1;
        } else {
            obj = s->m_apistack.top + index;
        }
    } else {
        if (index == -10000) {
            obj = &s->m_global->m_registry;
        } else if (index == -10002) {
            obj = &s->globals;
        } else if (index == -10001) {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            void* env = cl->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.ptr = env;
            obj = &s->m_cEnv;
        } else {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            obj = &cl->m_upvalues[-10003 - index];
        }
    }

    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a52cf0

// @f4 0x141a52f30
// hkbInternal::hksi_lua_rawget   lua_impl.inl:1275
namespace f4m_141a52f40 {
struct HksObject
{
    uint32_t value;
    uint32_t type;
    uint64_t data;
};

struct lua_State
{
    uint8_t pad00[0x10];
    void* m_global;
    uint8_t pad18[0x30];
    HksObject* data48;
    HksObject* data50;
    uint8_t pad58[0x18];
    uint32_t special;
    uint8_t pad5c[4];
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    uint64_t pad80;
    uint64_t pad88;
};

void hkbInternal_hks_obj_rawget(lua_State* s, const HksObject* entry, const HksObject* end, const HksObject* aEnd2);

// src: PC_PDB_2019 0x141a52f40
void hksi_lua_rawget(lua_State* s, int index)
{
    const HksObject* entry;

    if (index > -10000)
    {
        if (index > 0)
            entry = (const HksObject*)((uint8_t*)s->data50 + ((int64_t)index * 16 - 16));
        else
            entry = (const HksObject*)((uint8_t*)s->data48 + ((int64_t)index * 16));
    }
    else if (index == -10000)
        entry = (const HksObject*)((uint8_t*)s->m_global + 0x1c8);
    else if (index == -10002)
        entry = (const HksObject*)((uint8_t*)s + 0x70);
    else if (index == -10001)
    {
        HksObject* source = s->data50;
        void* prior = *(void**)((uint8_t*)source - 8);
        uint64_t value = *(uint64_t*)((uint8_t*)prior + 0x18);
        *(uint32_t*)((uint8_t*)s + 0x80) = 5;
        *(uint64_t*)((uint8_t*)s + 0x88) = value;
        entry = (const HksObject*)((uint8_t*)s + 0x80);
    }
    else
    {
        int adjusted = -10003 - index;
        int64_t offset = (int64_t)adjusted + 3;
        HksObject* base = s->data50;
        void* origin = *(void**)((uint8_t*)base - 8);
        entry = (const HksObject*)((uint8_t*)origin + (offset * 16));
    }

    const HksObject* end = s->data48 - 1;
    const HksObject* top = s->data48 - 1;
    hkbInternal_hks_obj_rawget(s, entry, end, top);
}
}   // namespace f4m_141a52f40

// @f4 0x141a530a0
// hkbInternal::hksi_lua_rawgeti   lua_impl.inl:1290
namespace f4m_141a530b0 {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

    // src: PC_PDB_2019 0x141a530b0
    // Pushes t[n] for the table at the given stack or pseudo index, without metamethods.
    void hksi_lua_rawgeti(lua_State* s, int index, int n)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject* top = s->m_apistack.top;
        hks_obj_rawgeti(s, t, n, top);
        s->m_apistack.top = top + 1;
    }
}
}   // namespace f4m_141a530b0

// @f4 0x141a53210
// hkbInternal::hksi_lua_rawset   lua_impl.inl:1307
namespace f4m_141a53220 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53220
void hksi_lua_rawset(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace f4m_141a53220

// @f4 0x141a53420
// hkbInternal::hksi_lua_rawseti   lua_impl.inl:1325
namespace f4m_141a53430 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawseti(lua_State* s, const HksObject* table, int n, const HksObject* value);

// src: PC_PDB_2019 0x141a53430
void hksi_lua_rawseti(lua_State* s, int index, int n)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawseti(s, t, n, s->top - 1);
    s->top -= 1;
}

}
}   // namespace f4m_141a53430

// @f4 0x141a53540
// hkbInternal::hksi_lua_replace   lua_impl.inl:948
namespace f4m_141a53550 {
// src: PC_PDB_2019 0x141a53550

struct lua_State;
struct GCObject;
struct Table;

struct TValue {
    int tt;
    int pad;
    union {
        GCObject* gc;
        void* p;
        double n;
        int b;
    } value;
};

struct CClosure {
    uint64_t unk00[3];
    Table* env;          // +0x18
    uint64_t unk20[2];
    TValue upvalue[1];   // +0x30
};

struct CallInfo {
    uint64_t unk00[3];   // 24 bytes (0x18)
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
    uint64_t unk1d8[5];
    Table* gt_unused;    // +0x200 (actually mainthread or something at +0x200)
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    CallInfo* base_ci;   // +0x18
    uint64_t unk20;
    CallInfo* ci;        // +0x28
    uint64_t unk30[3];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

void hkbInternal_hksi_lua_pushlstring(lua_State* L, const char* msg, int len);
void hkbInternal_hksi_lua_error(lua_State* L);
void hkbInternal_hks_obj_gc_write_barrier(lua_State* L, void* p, TValue* top);

void hkbInternal_hksi_lua_replace(lua_State* L, int idx) {
    TValue* o;
    if (idx == -10001) {
        if ((int)(L->ci - L->base_ci) < 0) {
            hkbInternal_hksi_lua_pushlstring(L, "no calling environment", 0x16);
            hkbInternal_hksi_lua_error(L);
        }
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        Table* env = func->env;
        o = &L->env;
        o->tt = 5;
        L->env.value.gc = reinterpret_cast<GCObject*>(env);
    } else if (idx > -10000) {
        if (idx > 0) {
            o = L->base + idx - 1;
        } else {
            o = L->top + idx;
        }
    } else if (idx == -10000) {
        o = &L->l_G->l_registry;
    } else if (idx == -10002) {
        o = &L->l_gt;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        o = &func->upvalue[(-10002 - idx) - 1];
    }

    TValue* top = L->top - 1;
    *o = *top;
    if (idx <= -10000) {
        if (idx == -10000) {
            hkbInternal_hks_obj_gc_write_barrier(L, reinterpret_cast<void*>(L->l_G->gt_unused), top);
        } else if (idx == -10002) {
            hkbInternal_hks_obj_gc_write_barrier(L, L, top);
        } else if (idx == -10001) {
            CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
            func->env = reinterpret_cast<Table*>(top->value.gc);
            hkbInternal_hks_obj_gc_write_barrier(L, func, top);
        } else {
            hkbInternal_hks_obj_gc_write_barrier(L, L->base[-1].value.gc, top);
        }
    }
    L->top = top;
}
}   // namespace f4m_141a53550

// @f4 0x141a536a0
// hkbInternal::hksi_lua_setfenv   lua_impl.inl:1084
namespace f4m_141a536b0 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HashTable;
class UpValue;
}

enum HksObjectType
{
    HKS_TTABLE = 5  // src: reasoned from the environment table tag
};

union HksValue
{
    hks::cclosure* cClosure;
    hks::HashTable* table;
};

struct HksObject
{
    HksObjectType type;
    HksValue value;
};

namespace hks
{
class ChunkHeader
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
};

struct cclosure : ChunkHeader
{
    int (*function)(lua_State*);
    HashTable* environment;
    const char* name;
    unsigned int upvalueCount;
    HksObject upvalues[1];
};

struct HksGlobal
{
    // src: registry position inferred from pseudo-index access
    uint64_t m_unknown000;
    uint64_t m_unknown008;
    uint64_t m_unknown010;
    uint64_t m_unknown018;
    uint64_t m_unknown020;
    uint64_t m_unknown028;
    uint64_t m_unknown030;
    uint64_t m_unknown038;
    uint64_t m_unknown040;
    uint64_t m_unknown048;
    uint64_t m_unknown050;
    uint64_t m_unknown058;
    uint64_t m_unknown060;
    uint64_t m_unknown068;
    uint64_t m_unknown070;
    uint64_t m_unknown078;
    uint64_t m_unknown080;
    uint64_t m_unknown088;
    uint64_t m_unknown090;
    uint64_t m_unknown098;
    uint64_t m_unknown0a0;
    uint64_t m_unknown0a8;
    uint64_t m_unknown0b0;
    uint64_t m_unknown0b8;
    uint64_t m_unknown0c0;
    uint64_t m_unknown0c8;
    uint64_t m_unknown0d0;
    uint64_t m_unknown0d8;
    uint64_t m_unknown0e0;
    uint64_t m_unknown0e8;
    uint64_t m_unknown0f0;
    uint64_t m_unknown0f8;
    uint64_t m_unknown100;
    uint64_t m_unknown108;
    uint64_t m_unknown110;
    uint64_t m_unknown118;
    uint64_t m_unknown120;
    uint64_t m_unknown128;
    uint64_t m_unknown130;
    uint64_t m_unknown138;
    uint64_t m_unknown140;
    uint64_t m_unknown148;
    uint64_t m_unknown150;
    uint64_t m_unknown158;
    uint64_t m_unknown160;
    uint64_t m_unknown168;
    uint64_t m_unknown170;
    uint64_t m_unknown178;
    uint64_t m_unknown180;
    uint64_t m_unknown188;
    uint64_t m_unknown190;
    uint64_t m_unknown198;
    uint64_t m_unknown1a0;
    uint64_t m_unknown1a8;
    uint64_t m_unknown1b0;
    uint64_t m_unknown1b8;
    uint64_t m_unknown1c0;
    HksObject registry;
};

class CallStack
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    uint64_t m_unknown18;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* stack;
};
}

struct lua_State : hks::ChunkHeader  // src: PC_PDB_2019 0x141a536b0
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

enum LuaPseudoIndex
{
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX = -10001,
    LUA_GLOBALSINDEX = -10002,
    LUA_FIRSTUPVALUEINDEX = LUA_GLOBALSINDEX - 1
};

int hks_obj_setfenv(lua_State* s, const HksObject* object, const HksObject* environment);
int hksi_lua_setfenv(lua_State* s, int index);
}

// src: PC_PDB_2019 0x141a536b0
int hkbInternal::hksi_lua_setfenv(lua_State* s, int index)
{
    const HksObject* object;
    int result;
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            object = s->m_apistack.base + (static_cast<ptrdiff_t>(index) - 1);
            if (object >= s->m_apistack.top)
                goto invalidIndex;
            goto setEnvironment;
        }
        if (index < 0) {
            object = s->m_apistack.top + index;
            if (object >= s->m_apistack.base)
                goto setEnvironment;
        }

    invalidIndex:
        result = 0;
        goto popEnvironment;
    }

    if (index == LUA_REGISTRYINDEX) {
        object = &s->m_global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        object = &s->globals;
    } else if (index == LUA_ENVIRONINDEX) {
        HksObject* base = s->m_apistack.base;
        hks::HashTable* table = base[-1].value.cClosure->environment;
        s->m_cEnv.type = HKS_TTABLE;
        s->m_cEnv.value.table = table;
        object = &s->m_cEnv;
    } else {
        int upvalue = LUA_FIRSTUPVALUEINDEX - index;
        object = &s->m_apistack.base[-1].value.cClosure->upvalues[upvalue];
    }

setEnvironment:
    result = hks_obj_setfenv(s, object, s->m_apistack.top - 1);
popEnvironment:
    --s->m_apistack.top;
    return result;
}
}   // namespace f4m_141a536b0

// @f4 0x141a53770
// hkbInternal::hksi_lua_setfield   lua_impl.inl:1145
namespace f4m_141a53780 {
// src: PC_PDB_2019 0x141a53780
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    void* v;
};

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int size);
    char data[0x30];
};
}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;    // +0x18
    HksObject* m_top;              // +0x48
    HksObject* m_base;             // +0x50
    HksObject* m_alloc_top;        // +0x58
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);
void hksi_lua_settable(lua_State* s, int index);

enum { LUA_REGISTRYINDEX = -10000 };

void hksi_lua_setfield(lua_State* s, int index, const char* k)
{
    if (s->m_top + 2 > s->m_alloc_top)
        s->m_callStack.growApiStack(s, 2);
    if (k == 0)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }
    else
        hksi_lua_pushlstring(s, k, strlen(k));
    HksObject* top = s->m_top;
    HksObject* p = top - 1;
    HksObject tmp = *p;
    *p = p[-1];
    p[-1] = tmp;
    s->m_top = top;
    hksi_lua_settable(s, index - (index > LUA_REGISTRYINDEX && index < 0));
}

}
}   // namespace f4m_141a53780

// @f4 0x141a53840
// hkbInternal::hksi_lua_setmetatable   lua_impl.inl:1215
namespace f4m_141a53850 {
struct Frame_141a53850
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint8_t* unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint8_t* stackTop;       
    uint8_t* stackEnd;       
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t item70;         
    uint64_t item78;         
    uint32_t type80;         
    uint32_t unk84;          
    uint64_t value88;        
};

void hkbInternal_hks_obj_setmetatable(Frame_141a53850* frame, const void* source, void* destination);

int hkbInternal_hksi_lua_setmetatable(Frame_141a53850* frame, int index)
{
    const uint8_t* item;

    if (index > -10000)
    {
        if (index > 0)
        {
            uint8_t* address = frame->stackEnd + (int64_t)index * 16 - 16;
            if (address < frame->stackTop)
                item = address;
            else
                return 1;
        }
        else if (index < 0)
        {
            uint8_t* address = frame->stackTop + (int64_t)index * 16;
            if (address >= frame->stackEnd)
                item = address;
            else
                return 1;
        }
        else
        {
            return 1;
        }
    }
    else if (index == -10000)
    {
        item = frame->unk10 + 0x1c8;
    }
    else if (index == -10002)
    {
        item = (const uint8_t*)&frame->item70;
    }
    else if (index == -10001)
    {
        uint8_t* end = frame->stackEnd;
        uint64_t value = *(uint64_t*)((uint8_t*)(*(void**)(end - 8)) + 0x18);
        item = (const uint8_t*)&frame->type80;
        frame->type80 = 5;
        frame->value88 = value;
    }
    else
    {
        int offset = -10003 - index;
        int64_t wideOffset = (int64_t)offset;
        uint8_t* end = frame->stackEnd;
        item = *(uint8_t**)(end - 8) + (wideOffset + 3) * 16;
    }

    hkbInternal_hks_obj_setmetatable(frame, item, frame->stackTop - 16);
    frame->stackTop += -16;
    return 1;
}
}   // namespace f4m_141a53850

// @f4 0x141a53920
// hkbInternal::hksi_lua_settable   lua_impl.inl:1257
namespace f4m_141a53930 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53930
void hksi_lua_settable(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_settable(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace f4m_141a53930

// @f4 0x141a53a40
// hkbInternal::hksi_lua_toboolean   lua_impl.inl:533
namespace f4m_141a53a50 {
struct Object_141a53a50
{
    uint32_t flags;       
    uint32_t unk04;       
    uint32_t unk08;       
    uint32_t unk0c;       
};

struct Large_141a53a50
{
    uint8_t unk00[0x1c8];  
    Object_141a53a50 entry; 
};

struct Owner_141a53a50
{
    uint8_t unk00[0x18];   
    uint64_t unk18;        
};

struct Prefix_141a53a50
{
    Object_141a53a50* owner; 
};

struct Context_141a53a50
{
    uint8_t unk00[0x10];         
    Large_141a53a50* large;      
    uint8_t unk18[0x30];         
    Object_141a53a50* end;        
    Object_141a53a50* firstEntry; 
    uint8_t unk58[0x18];         
    Object_141a53a50 inlineEntry; 
    uint32_t field80;            
    uint32_t unk84;              
    uint64_t field88;            
};

static inline Object_141a53a50* getOwner_141a53a50(Object_141a53a50* firstEntry)
{
    return ((Prefix_141a53a50*)firstEntry)[-1].owner;
}

int hkbInternal_hksi_lua_toboolean(Context_141a53a50* self, int index)
{
    Object_141a53a50* entry;

    if (index > -10000)
    {
        if (index > 0)
        {
            entry = self->firstEntry - 1;
            entry += index;
            if (entry >= self->end)
                return false;
        }
        else if (index < 0)
        {
            entry = self->end + index;
            if (entry < self->firstEntry)
                return false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if (index == -10000)
        {
            entry = &self->large->entry;
        }
        else if (index == -10002)
        {
            entry = &self->inlineEntry;
        }
        else if (index == -10001)
        {
            uint64_t value = ((Owner_141a53a50*)getOwner_141a53a50(self->firstEntry))->unk18;
            entry = (Object_141a53a50*)&self->field80;
            entry->flags = 5;
            self->field88 = value;
        }
        else
        {
            int64_t slot = -10003 - index;
            entry = &getOwner_141a53a50(self->firstEntry)[slot + 3];
        }
    }

    uint32_t kind = entry->flags & 0xf;
    if (kind == 0)
        return false;
    if (kind == 1)
    {
        if (entry->unk08 == 0)
            return false;
    }
    return true;
}
}   // namespace f4m_141a53a50

// @f4 0x141a53b10
// hkbInternal::hksi_lua_tointeger   lua_impl.inl:567
namespace f4m_141a53b20 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_tointeger@hkbInternal@@YAHPEAUlua_State@1@H@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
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
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_tointeger(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal {
	float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
}
// ref: Lua 5.1.5 lapi.c index2adr / lua_tointeger (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_tointeger(lua_State* s, int index)
{
    const HksObject* o;
    if (index > -10000)
    {
        if (0 < index)
        {
            const HksObject* p = s->m_apistack.base + ((__int64)index - 1);
            return p < s->m_apistack.top ? (int)hks_obj_tonumber(s, p) : 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
        {
            return 0;
        }
    }
    else if (index == -10000)
    {
        o = (const HksObject*)((char*)s->m_global + 0x1c8);
    }
    else if (index == -10002)
    {
        o = &s->globals;
    }
    else if (index == -10001)
    {
        void* env = *(void**)((char*)s->m_apistack.base[-1].v.ptr + 0x18);
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
        o = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        o = (const HksObject*)s->m_apistack.base[-1].v.ptr + ((__int64)n + 3);
    }
    return (int)hks_obj_tonumber(s, o);
}
}
}   // namespace f4m_141a53b20

// @f4 0x141a53cd0
// hkbInternal::hksi_lua_tonumber   lua_impl.inl:550
namespace f4m_141a53ce0 {
// src: PC_PDB_2019 0x141a53ce0

namespace hkbInternal {

struct HksObject_141a53ce0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53ce0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53ce0 m_upvalues[1];
};

struct HksGlobal_141a53ce0 {
    uint8_t pad00[0x1c8];
    HksObject_141a53ce0 m_registry;
};

struct ApiStack_141a53ce0 {
    HksObject_141a53ce0* top;
    HksObject_141a53ce0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53ce0 {
    uint8_t pad00[0x10];
    HksGlobal_141a53ce0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53ce0 m_apistack;
    void* pending;
    HksObject_141a53ce0 globals;
    HksObject_141a53ce0 m_cEnv;
};

extern "C" float hkbInternal_hks_obj_tonumber(void* s, void* o);

float hksi_lua_tonumber(lua_State_141a53ce0* s, int index) {
    HksObject_141a53ce0* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0.0f;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53ce0* cl = reinterpret_cast<CClosure_141a53ce0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53ce0* cl = reinterpret_cast<CClosure_141a53ce0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tonumber(s, o);
}

} // namespace hkbInternal
}   // namespace f4m_141a53ce0

// @f4 0x141a53e50
// hkbInternal::hksi_lua_tostring   lua_impl.inl:727
namespace f4m_141a53e60 {
// src: PC_PDB_2019 0x141a53e60

namespace hkbInternal {

struct HksObject_141a53e60 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a53e60 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a53e60 m_upvalues[1];
};

struct HksGlobal_141a53e60 {
    uint8_t pad00[0x1c8];
    HksObject_141a53e60 m_registry;
};

struct ApiStack_141a53e60 {
    HksObject_141a53e60* top;
    HksObject_141a53e60* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a53e60 {
    uint8_t pad00[0x10];
    HksGlobal_141a53e60* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a53e60 m_apistack;
    void* pending;
    HksObject_141a53e60 globals;
    HksObject_141a53e60 m_cEnv;
};

extern "C" const char* hkbInternal_hks_obj_tolstring(void* s, void* o, size_t* len);

const char* hksi_lua_tostring(lua_State_141a53e60* s, int index) {
    HksObject_141a53e60* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a53e60* cl = reinterpret_cast<CClosure_141a53e60*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a53e60* cl = reinterpret_cast<CClosure_141a53e60*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tolstring(s, o, nullptr);
}

} // namespace hkbInternal
}   // namespace f4m_141a53e60

// @f4 0x141a53f20
// hkbInternal::hksi_lua_tothread   lua_impl.inl:761
namespace f4m_141a53f30 {
// src: PC_PDB_2019 0x141a53f30
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    union
    {
        void* ptr;
        lua_State* thread;
    } v;
};

namespace hks {
struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;          // +0x1c8
};
struct HksClosure
{
    char pad[0x18];
    void* m_env;                   // +0x18
    char pad20[0x10];
    HksObject m_upvals[1];         // +0x30
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;      // +0x10
    char pad18[0x30];
    HksObject* m_top;              // +0x48 (m_apistack.top)
    HksObject* m_base;             // +0x50 (m_apistack.base)
    char pad58[0x18];
    HksObject globals;             // +0x70
    HksObject m_cEnv;              // +0x80
};

enum { LUA_REGISTRYINDEX = -10000, LUA_ENVIRONINDEX = -10001, LUA_GLOBALSINDEX = -10002, TTABLE = 5, TTHREAD = 8 };

lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_base - 1 + index;
            if (o >= s->m_top)
                return 0;
        }
        else
        {
            if (index >= 0)
                return 0;
            o = s->m_top + index;
            if (o < s->m_base)
                return 0;
        }
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* pEnv = ((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_env;
        o = &s->m_cEnv;
        o->t = TTABLE;
        s->m_cEnv.v.ptr = pEnv;
    }
    else
        o = &((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_upvals[LUA_GLOBALSINDEX - 1 - index];
    if ((o->t & 0xf) != TTHREAD)
        return 0;
    return o->v.thread;
}

}
}   // namespace f4m_141a53f30

// @f4 0x141a53fe0
// hkbInternal::hksi_lua_touserdata   lua_impl.inl:584
namespace f4m_141a53ff0 {
// hkbInternal::hksi_lua_touserdata(lua_State*, int)
// src: PC_PDB_2019 0x141a53ff0 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Returns the block of a full userdata or the pointer of a light userdata at a stack or pseudo index, else 0.

namespace hkbInternal
{
    // src: Havok Script (object type tags, low 4 bits of HksObject::t)
    enum HksObjectType
    {
        TLIGHTUSERDATA = 2,
        TTABLE = 5,
        TUSERDATA = 7
    };

    // src: Havok Script (pseudo indices, as in Lua 5.1)
    enum
    {
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

namespace hks
{
    // src: Havok Script (ChunkHeader, the GC header every collectable starts with)
    struct ChunkHeader
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
    };

    // src: Havok Script (UserData: header, then the user block at +0x20)
    struct UserData : ChunkHeader
    {
        void* m_env;               // 10
        size_t m_size;             // 18
        char m_data[8];            // 20
    };

    // src: Havok Script (cclosure, reduced)
    struct cclosure : ChunkHeader
    {
        void* m_function;          // 10
        void* m_env;               // 18
        void* m_name;              // 20
        int m_numUpvalues;         // 28
        HksObject m_upvalues[1];   // 30
    };

    // src: Havok Script (HksGlobal, reduced: the registry slot)
    struct HksGlobal
    {
        char m_memory[0x1c8];
        HksObject m_registry;      // 1c8
    };

    // src: Havok Script (CallStack)
    struct CallStack
    {
        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
        void* pending;             // 68
        HksObject globals;         // 70
        HksObject m_cEnv;          // 80
    };

    void* hksi_lua_touserdata(lua_State* s, int index)
    {
        const HksObject* o;
        if (index > LUA_REGISTRYINDEX)
        {
            if (index > 0)
            {
                o = s->m_apistack.base + index - 1;
                if (o >= s->m_apistack.top)
                    return 0;
            }
            else if (index < 0)
            {
                o = s->m_apistack.top + index;
                if (o < s->m_apistack.base)
                    return 0;
            }
            else
            {
                return 0;
            }
        }
        else if (index == LUA_REGISTRYINDEX)
        {
            o = &s->m_global->m_registry;
        }
        else if (index == LUA_GLOBALSINDEX)
        {
            o = &s->globals;
        }
        else if (index == LUA_ENVIRONINDEX)
        {
            void* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v)->m_env;
            s->m_cEnv.t = TTABLE;
            s->m_cEnv.v = pEnv;
            o = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v;
            o = &pFunc->m_upvalues[LUA_GLOBALSINDEX - 1 - index];
        }

        unsigned int type = o->t & 0xf;
        if (type == TUSERDATA)
            return ((hks::UserData*)o->v)->m_data;
        if (type == TLIGHTUSERDATA)
            return o->v;
        return 0;
    }
}
}   // namespace f4m_141a53ff0

// @f4 0x141a540b0
// hkbInternal::hksi_lua_type   lua_impl.inl:143
namespace f4m_141a540c0 {
namespace hkbInternal {
namespace hks {
typedef struct { int type; void* value; } HksObject;
typedef struct { HksObject* top; HksObject* base; } ApiStack;
typedef struct { char pad[0x1c8]; HksObject registry; } HksGlobal;
typedef struct { char pad[0x18]; void* m_func; } HksCallFrame;
}
typedef struct {
    char pad0[0x10]; hks::HksGlobal* m_global; char pad1[0x30];
    hks::ApiStack m_apistack; char pad2[0x18];
    hks::HksObject globals; hks::HksObject m_cEnv; char pad3[0x70];
} lua_State;
// src: PC_PDB_2019 0x141a540c0
int hksi_lua_type(lua_State* s, int index)
{
    hks::HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base - 1 + index;
            if (o >= s->m_apistack.top) { goto invalid; }
        } else {
            if (index >= 0) { goto invalid; }
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) { goto invalid; }
        }
    } else if (index == -10000) {
        o = &s->m_global->registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        void* env = ((hks::HksCallFrame*)frame)->m_func;
        o = &s->m_cEnv;
        o->type = 5;
        s->m_cEnv.value = env;
    } else {
        int n = -10003 - index;
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        o = frame + n + 3;
    }
    int t = o->type & 0xf;
    return ((unsigned)(t - 9) > 1) ? t : 6;
invalid:
    return -1;
}
}
}   // namespace f4m_141a540c0

// @f4 0x141a54170
// hkbInternal::hksi_lua_xmove   lua_impl.inl:1453
namespace f4m_141a54180 {
struct Container_141a54180
{
    uint8_t unk00[0x48];
    uint8_t* end;                
};

void hkbInternal_hksi_lua_xmove(Container_141a54180* dest, Container_141a54180* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace f4m_141a54180

// @f4 0x141a55480
// hkbInternal::hks::StringTable::insert   internstring.cpp:150
namespace f4m_141a55490 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct InternString;

struct StringTable
{
    InternString** data;
    uint8_t unknown008[4];
    uint32_t mask;
    uint8_t unknown010[8];
};

void hks_StringTable_insert(StringTable* object, InternString* datum, const uint32_t hash)
{
    uint32_t index = hash;
    while (object->data[index & object->mask] != 0)
        ++index;
    object->data[index & object->mask] = datum;
}
}   // namespace f4m_141a55490

// @f4 0x141a55de0
// ldexp   math.h:525
namespace f4m_141a55df0 {
// src: PC_PDB_2019 0x141a55df0

// The runtime's ldexp, imported.
extern "C" __declspec(dllimport) double __cdecl ldexp(double m, int e);

float ldexp(float m, int e)
{
    return (float)ldexp((double)m, e);
}
}   // namespace f4m_141a55df0

// @f4 0x141a55f10
// hkbInternal::lua_checkstack   lua_impl.inl:1136
namespace f4m_141a55f20 {
// A Lua state: the call stack at +0x18, the API stack bounds at +0x48 and +0x58.
struct LuaState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_callStack;  // 18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    char* m_apistack;  // 48
    void* unk50;
    char* m_apistack_end;  // 58
};

extern "C" void hks_CallStack_growApiStack(void* stack, LuaState* s, int extra);

// Reserves slots on the Lua API stack when the requested top is past its end.
int hkbInternal_lua_checkstack(LuaState* s, int extra)
{
    if (extra <= 0) return 1;
    long long count = extra;
    if (s->m_apistack + (count << 4) > s->m_apistack_end)
        hks_CallStack_growApiStack(&s->m_callStack, s, extra);
    return 1;
}
}   // namespace f4m_141a55f20

// @f4 0x141a55fa0
// hkbInternal::lua_gettable   lua_impl.inl:1250
namespace f4m_141a55fb0 {
void hkbInternal_hksi_lua_gettable();

void hkbInternal_lua_gettable(void)
{
    hkbInternal_hksi_lua_gettable();
    return;
}
}   // namespace f4m_141a55fb0

// @f4 0x141a55fc0
// hkbInternal::lua_insert   lua_impl.inl:941
namespace f4m_141a55fd0 {
void hkbInternal_hksi_lua_insert();

void hkbInternal_lua_insert(void)
{
    hkbInternal_hksi_lua_insert();
    return;
}
}   // namespace f4m_141a55fd0

// @f4 0x141a56030
// hkbInternal::lua_isnumber   lua_impl.inl:203
namespace f4m_141a56040 {
void hkbInternal_hksi_lua_isnumber();

void hkbInternal_lua_isnumber(void)
{
    hkbInternal_hksi_lua_isnumber();
    return;
}
}   // namespace f4m_141a56040

// @f4 0x141a56050
// hkbInternal::lua_istable   lua_impl.inl:305
namespace f4m_141a56060 {
void hkbInternal_hksi_lua_istable();

void hkbInternal_lua_istable(void)
{
    hkbInternal_hksi_lua_istable();
    return;
}
}   // namespace f4m_141a56060

// @f4 0x141a56080
// hkbInternal::lua_lessthan   lua_impl.inl:1013
namespace f4m_141a56090 {
void hkbInternal_hksi_lua_lessthan();

void hkbInternal_lua_lessthan(void)
{
    hkbInternal_hksi_lua_lessthan();
    return;
}
}   // namespace f4m_141a56090

// @f4 0x141a560c0
// hkbInternal::lua_pushboolean   lua_impl.inl:391
namespace f4m_141a560d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_lua_pushboolean(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a560d0

// @f4 0x141a56100
// hkbInternal::lua_pushlightuserdata   lua_impl.inl:455
namespace f4m_141a56110 {
void hkbInternal_lua_pushlightuserdata(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a56110

// @f4 0x141a56120
// hkbInternal::lua_pushlstring   lua_impl.inl:483
namespace f4m_141a56130 {
void hkbInternal_hksi_lua_pushlstring();

void hkbInternal_lua_pushlstring(void)
{
    hkbInternal_hksi_lua_pushlstring();
    return;
}
}   // namespace f4m_141a56130

// @f4 0x141a563d0
// hkbInternal::lua_pushnumber   lua_impl.inl:423
namespace f4m_141a563e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* current;
    };
}

void hkbInternal_lua_pushnumber(hkbInternal::lua_State* state, float value)
{
    hkbInternal::StackValue* slot = state->current;
    slot->type = 3;
    slot->value = value;
    state->current = slot + 1;
}
}   // namespace f4m_141a563e0

// @f4 0x141a56470
// hkbInternal::lua_rawget   lua_impl.inl:1283
namespace f4m_141a56480 {
void hkbInternal_hksi_lua_rawget();

void hkbInternal_lua_rawget(void)
{
    hkbInternal_hksi_lua_rawget();
    return;
}
}   // namespace f4m_141a56480

// @f4 0x141a56490
// hkbInternal::lua_rawset   lua_impl.inl:1318
namespace f4m_141a564a0 {
void hkbInternal_hksi_lua_rawset();

void hkbInternal_lua_rawset(void)
{
    hkbInternal_hksi_lua_rawset();
    return;
}
}   // namespace f4m_141a564a0

// @f4 0x141a56520
// hkbInternal::lua_replace   lua_impl.inl:995
namespace f4m_141a56530 {
void hkbInternal_hksi_lua_replace();

void hkbInternal_lua_replace(void)
{
    hkbInternal_hksi_lua_replace();
    return;
}
}   // namespace f4m_141a56530

// @f4 0x141a56540
// hkbInternal::lua_setfield   lua_impl.inl:1158
namespace f4m_141a56550 {
void hkbInternal_hksi_lua_setfield();

void hkbInternal_lua_setfield(void)
{
    hkbInternal_hksi_lua_setfield();
    return;
}
}   // namespace f4m_141a56550

// @f4 0x141a56560
// hkbInternal::lua_settable   lua_impl.inl:1268
namespace f4m_141a56570 {
void hkbInternal_hksi_lua_settable();

void hkbInternal_lua_settable(void)
{
    hkbInternal_hksi_lua_settable();
    return;
}
}   // namespace f4m_141a56570

// @f4 0x141a565e0
// hkbInternal::lua_tonumber   lua_impl.inl:559
namespace f4m_141a565f0 {
void hkbInternal_hksi_lua_tonumber();

void hkbInternal_lua_tonumber(void)
{
    hkbInternal_hksi_lua_tonumber();
    return;
}
}   // namespace f4m_141a565f0

// @f4 0x141a56600
// hkbInternal::lua_tostring   lua_impl.inl:736
namespace f4m_141a56610 {
void hkbInternal_hksi_lua_tostring();

void hkbInternal_lua_tostring(void)
{
    hkbInternal_hksi_lua_tostring();
    return;
}
}   // namespace f4m_141a56610

// @f4 0x141a56640
// hkbInternal::lua_xmove   lua_impl.inl:1476
namespace f4m_141a56650 {
struct Container_141a56650
{
    uint8_t unk00[0x48];
    uint8_t* end;                
};

void hkbInternal_lua_xmove(Container_141a56650* dest, Container_141a56650* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace f4m_141a56650

// @f4 0x141a5b420
// hkbInternal::hks::FrequencyProfiler::opcodeFrequency   instructionprofiler.cpp:54
namespace f4m_141a5b430 {
// hks_FrequencyProfiler_opcodeFrequency: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hks_FrequencyProfiler_opcodeFrequency(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141a5b430

// @f4 0x141a5c170
// hkbInternal::hks::FrequencyProfiler::profile   instructionprofiler.cpp:40
namespace f4m_141a5c180 {
// src: PC_PDB_2019 0x141a5c180
namespace hkbInternal { struct HksObject; }
namespace hkbInternal { struct lua_State; }
namespace hkbInternal {
namespace hks {
class FrequencyProfiler {
public:
    virtual void profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int);
};
}
}

void hkbInternal::hks::FrequencyProfiler::profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int)
{
    ++*reinterpret_cast<__int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_141a5c180

// @f4 0x141a5cfc0
// hkbInternal::hks::stateCheckStack   state.h:429
namespace f4m_141a5cfd0 {
struct Container_141a5cfd0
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
    uint64_t data;    
    uint64_t unk50;   
    uint64_t end;     
};

bool hkbInternal_hks_stateCheckStack(Container_141a5cfd0* self, int index)
{
    uint64_t address = (uint64_t)(int64_t)index * 16 + self->data;
    return address > self->end;
}
}   // namespace f4m_141a5cfd0

// @f4 0x141a5d020
// hkbInternal::hks::stateIsMain   state.h:346
namespace f4m_141a5d030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x200];
    void* m200; // +0x200
};


bool hkbInternal_hks_stateIsMain(Object* apArg1)
{
    return ((void*)apArg1->m10->m200 == (void*)apArg1);
}
}   // namespace f4m_141a5d030

// @f4 0x141a5da60
// frexpf   math.h:388
namespace f4m_141a5da70 {
// src: PC_PDB_2019 0x141a5da70

float frexpf_f(float x, int* e)
{
    return (float)frexp((double)x, e);
}
}   // namespace f4m_141a5da70

// @f4 0x141a5da80
// ldexpf   math.h:396
namespace f4m_141a5da90 {
// src: PC_PDB_2019 0x141a5da90

float ldexpf_f(float x, int e)
{
    return (float)ldexp((double)x, e);
}
}   // namespace f4m_141a5da90
