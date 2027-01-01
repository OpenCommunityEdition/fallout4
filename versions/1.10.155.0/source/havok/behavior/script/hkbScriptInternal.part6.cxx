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

// @f4 0x141a25b70
// hkbInternal::hks::CodeGenerator::onForNumericIteratorTyped   compilersdcodegenerator_struct.cpp:838
namespace f4m_141a25b80 {
extern uint64_t DAT_14383b5e0[];
extern uint8_t DAT_142df8970;

void hks_CodeGenerator_resolveTypeDecoration(void* self, void* arg, int* outIndex, void* outValue);
void hks_CodeGenerator_signalError_2(void* self, void* name, void* value);
void hks_CodeGenerator_createLocalVariable(void* self, void* arg, int a3, int a4, void* value);

void hks_CodeGenerator_onForNumericIteratorTyped(void* self, void* arg, void* value)
{
    int index = -1;
    uint64_t outValue;
    hks_CodeGenerator_resolveTypeDecoration(self, value, &index, &outValue);

    int idx = index;
    if ((uint32_t)(idx + 1) > 1 && idx != 3)
        hks_CodeGenerator_signalError_2(self, &DAT_142df8970, reinterpret_cast<void**>(DAT_14383b5e0)[idx]);

    hks_CodeGenerator_createLocalVariable(self, arg, 3, idx, (void*)outValue);
}
}   // namespace f4m_141a25b80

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
