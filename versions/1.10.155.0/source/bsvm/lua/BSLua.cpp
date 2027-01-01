#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bslua/lua.hpp"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "bsvm/bsvm.h"
#include "bsvm/lua/bslua.h"
#include "bsvm/lua/bslua.local.h"
#include "gamebryo/corelibs/nisystem/nipath.h"

#undef BS_FILE
#define BS_FILE "Lua\\BSLua.cpp"
namespace WildCard { bool Match(const char *apPattern, const char *aFlags, unsigned int buffer); }
namespace BSRandom { void Init(unsigned int aSeed); }
namespace BSVM { namespace Lua { 
const unsigned int LuaMemory::TotalMemoryC = 20 * 1024 * 1024;
const unsigned int LuaMemory::StartupMemoryC = 1024 * 1024;
LuaLibrary *LuaThread::pLibraries = nullptr;
int OutputFunc(lua_State *apState);
int OutputFuncR(lua_State *apState);
int luasleep(lua_State *apState);
int ttdirty(lua_State *apState);
int path(lua_State *apState);
int datapath(lua_State *apState);
int getchar(lua_State *apState);
int bsfixedstringnew(lua_State *apState);
int bsfixedstringnewset(lua_State *apState, const BSFixedString &arSource);
int bsfixedstringgc(lua_State *apState);
int bsfixedstringset(lua_State *apState);
int bsfixedstringstartswith(lua_State *apState);
int bsfixedstringfind(lua_State *apState);
int bsfixedstringseq(lua_State *apState);
int bsfixedstringget(lua_State *apState);
int bsfixedstringgetat(lua_State *apState);
int bsfixedstringlen(lua_State *apState);
int arraynew(lua_State *apState);
int arrayget(lua_State *apState);
int arrayset(lua_State *apState);
int arrayclear(lua_State *apState);
int arraysize(lua_State *apState);
int array2string(lua_State *apState);
int randinit(lua_State *apState);
int randint(lua_State *apState);
int randfloat(lua_State *apState);
int randfloatseed(lua_State *apState);
luaL_Reg LuaThread::FunctionDefA[] = {{"d", OutputFuncR}, {"print", OutputFunc}, {nullptr, nullptr}};
luaL_Reg BSSystemFuncA[] = {{"path", path}, {"datapath", datapath}, {"ttdirty", ttdirty}, {"getchar", getchar}, {"sleep", luasleep}, {nullptr, nullptr}};
luaL_Reg BSRandomFuncA[] = {{"init", randinit}, {"int", randint}, {"float", randfloat}, {"floatseed", randfloatseed}, {nullptr, nullptr}};
luaL_Reg ArrayMetaA[] = {{"__newindex", arrayset}, {"__index", arrayget}, {"__len", arraysize}, {"__tostring", array2string}, {nullptr, nullptr}};
luaL_Reg ArrayFuncA[] = {{"new", arraynew}, {"clear", arrayclear}, {nullptr, nullptr}};
luaL_Reg BSFixedStringMetaA[] = {{"set", bsfixedstringset}, {"get", bsfixedstringget}, {"startswith", bsfixedstringstartswith}, {"find", bsfixedstringfind}, {"__gc", bsfixedstringgc}, {"__eq", bsfixedstringseq}, {"__len", bsfixedstringlen}, {"__tostring", bsfixedstringget}, {nullptr, nullptr}};
luaL_Reg BSFixedStringFuncA[] = {{"new", bsfixedstringnew}, {"__call", bsfixedstringnew}, {nullptr, nullptr}};
LuaLibrary LibraryA[] = {{"bssystem", BSSystemFuncA}, {"bsrandom", BSRandomFuncA}, {nullptr, ArrayMetaA}, {"carray", ArrayFuncA}, {nullptr, BSFixedStringMetaA}, {"BSFixedString", BSFixedStringFuncA}, {nullptr, nullptr}};
}}

namespace BSVM { namespace Lua {

LuaMemory::LuaMemory() : MemoryHeap(TotalMemoryC, StartupMemoryC, "LuaHeap", 0) {}

void *LuaMemory::ReAllocate(void *apOldMem, unsigned __int64 aNewSize) {
    void *pnewMem = nullptr;
    if (aNewSize) {
        pnewMem = Allocate(aNewSize, 0);
        if (apOldMem) {
            if (pnewMem) {
                unsigned __int64 oldSize = Size(apOldMem);
                BSmemcpy(pnewMem, aNewSize, apOldMem, BSMIN(oldSize, aNewSize));
            }
            Deallocate(apOldMem, 0);
        }
    }
    return pnewMem;
}

void LuaMemory::Init() { InitHeap(); }

void *Alloc(void *, void *apPtr, unsigned __int64, unsigned __int64 aSize) {
    AutoMemContext tempMemContext22(MC_LUA, true, BS_FILE, 89);
    void *pmem = nullptr;
    if (aSize == 0)
        LuaMemory::QInstance().Deallocate(apPtr, 0);
    else
        pmem = LuaMemory::QInstance().ReAllocate(apPtr, aSize);
    return pmem;
}

void InitMemory() {
    LuaMemory::InitSDM();
    LuaMemory::QInstance().Init();
}

LuaThread::LuaThread() : VMBase("LuaVM"), pLState(nullptr), pFormatFunc(nullptr), pScreen(nullptr), bFormatOn(false) {
    PathA[0] = 0;
    InitMemory();
}

LuaThread::~LuaThread() {
    SetFormatFunc(nullptr);
    LuaMemory::KillSDM();
}

void LuaThread::SetFormatFunc(void *apFunc) { pFormatFunc = apFunc; }

bool LuaThread::QFormatOn() const { return bFormatOn; }

void LuaThread::SetFormatOn(bool abTF) { bFormatOn = abTF; }

void LuaThread::RegisterLibraries(const LuaLibrary *apLibraries) {
    if (pLState) {
        const LuaLibrary *pmetaTable = nullptr;
        for (; apLibraries && apLibraries->pMethods; ++apLibraries) {
            if (!apLibraries->pName)
                pmetaTable = apLibraries;
            else {
                int stackTop = lua_gettop(pLState);
                if (pmetaTable) {
                    BSStaticStringT<128> metaName(apLibraries->pName);
                    metaName += "M";
                    luaL_newmetatable(pLState, metaName.QString());
                    lua_pushvalue(pLState, -1);
                    lua_setfield(pLState, -2, "__index");
                    luaL_openlib(pLState, nullptr, pmetaTable->pMethods, 0);
                    pmetaTable = nullptr;
                }
                luaL_openlib(pLState, apLibraries->pName, apLibraries->pMethods, 0);
                lua_settop(pLState, stackTop);
            }
        }
    }
}

const char *LuaThread::GetPath() const { return PathA; }

int LuaThread::MakeList(const BSScrapArray<BSFixedString> &arFrom) {
    lua_createtable(pLState, arFrom.QSize(), 0);
    unsigned int i = 1;
    for (const BSFixedString &rvalue : arFrom) {
        lua_pushinteger(pLState, i++);
        bsfixedstringnewset(pLState, rvalue);
        lua_settable(pLState, -3);
    }
    return 1;
}

int LuaThread::MakeList(const BSScrapArray<const char *> &arFrom) {
    lua_createtable(pLState, arFrom.QSize(), 0);
    unsigned int i = 1;
    for (const char *const &rvalue : arFrom) {
        lua_pushinteger(pLState, i++);
        lua_pushstring(pLState, rvalue);
        lua_settable(pLState, -3);
    }
    return 1;
}

int LuaThread::MakeList(const BSScrapArray<unsigned int> &arFrom) {
    lua_createtable(pLState, arFrom.QSize(), 0);
    unsigned int i = 1;
    for (const unsigned int &rvalue : arFrom) {
        lua_pushinteger(pLState, i++);
        lua_pushinteger(pLState, rvalue);
        lua_settable(pLState, -3);
    }
    return 1;
}

int LuaThread::MakeList(const BSScrapArray<float> &arFrom) {
    lua_createtable(pLState, arFrom.QSize(), 0);
    unsigned int i = 1;
    for (const float &rvalue : arFrom) {
        lua_pushinteger(pLState, i++);
        lua_pushnumber(pLState, rvalue);
        lua_settable(pLState, -3);
    }
    return 1;
}

char *LuaThread::TerminalMem() const { return pScreen ? pScreen->pData : nullptr; }

const char *LuaThread::FormatLine(const char *apInput) { return lua_tolstring(pLState, -1, nullptr); }

void LuaThread::ExecuteCommands() {
    BSAutoPerf tempAutoPerf23(BSPerfBudget::TYPE_CPU, "ExecuteCommands");
    const char *pcommand = GetCommand();
    while (pcommand) {
        const char *pformattedCommand = nullptr;
        if (QFormatOn())
            pformattedCommand = FormatLine(pcommand);
        if (!pformattedCommand)
            pformattedCommand = pcommand;
        ExecuteCommand(pformattedCommand);
        delete[] pcommand;
        pcommand = GetCommand();
    }
    lua_gc(pLState, LUA_GCCOLLECT, 0);
}

void LuaThread::SetTerminal(unsigned int aRows, unsigned int aCols, void *apMemoryView) {
    pScreen = static_cast<TerminalBuffer *>(apMemoryView);
    Rows = aRows;
    Cols = aCols;
}

unsigned int LuaThread::ThreadProc() {
    NiPath::GetExecutableDirectory(PathA, sizeof(PathA));
    NiPath::RemoveDotDots(PathA);
    pLState = lua_newstate(Alloc, this);
    if (pLState) {
        lua_atpanic(pLState, OutputFunc);
        luaL_openlibs(pLState);
        RegisterDefaultFuncs();
        RegisterLibraries(LibraryA);
        if (pLibraries)
            RegisterLibraries(pLibraries);
        ExecuteCommand("dofile('Lua/init.lua')");
    }
    unsigned int res = VMBase::ThreadProc();
    if (pLState) {
        lua_close(pLState);
        pLState = nullptr;
    }
    return res;
}

bool LuaThread::HasTerminal() { return pScreen != nullptr; }

void LuaThread::RegisterDefaultFuncs() {
    int stackTop = lua_gettop(pLState);
    lua_pushglobaltable(pLState);
    luaL_openlib(pLState, nullptr, FunctionDefA, 0);
    lua_settop(pLState, stackTop);
}

VMBase *Start(void (*apFunc)(const char *), BSThread::StackSize aStackSize, int aPriority, LuaLibrary *apLibraries) {
    if (!LuaThread::QInitialized()) {
        LuaThread::InitSDM();
        LuaThread::pLibraries = apLibraries;
        LuaThread::QInstance().Start(apFunc, aStackSize, aPriority);
    }
    return &LuaThread::QInstance();
}

VMBase *GetVM() { return LuaThread::QInitialized() ? &LuaThread::QInstance() : nullptr; }

bool GetFormatOn() { return LuaThread::QInitialized() ? LuaThread::QInstance().QFormatOn() : false; }

void SetFormatOn(bool abTF) {
    if (LuaThread::QInitialized())
        LuaThread::QInstance().SetFormatOn(abTF);
}

void RegisterLibraries(const LuaLibrary *apLibraries) {
    if (LuaThread::QInitialized())
        LuaThread::QInstance().RegisterLibraries(apLibraries);
}

int MakeList(const BSScrapArray<const char *> &arFrom) { return LuaThread::QInitialized() ? LuaThread::QInstance().MakeList(arFrom) : 0; }

int MakeList(const BSScrapArray<BSFixedString> &arFrom) { return LuaThread::QInitialized() ? LuaThread::QInstance().MakeList(arFrom) : 0; }

int MakeList(const BSScrapArray<unsigned int> &arFrom) { return LuaThread::QInitialized() ? LuaThread::QInstance().MakeList(arFrom) : 0; }

int MakeList(const BSScrapArray<float> &arFrom) { return LuaThread::QInitialized() ? LuaThread::QInstance().MakeList(arFrom) : 0; }

int OutputFunc(lua_State *apState) {
    int args = lua_gettop(apState);
    for (int i = 1; i <= args; ++i) {
        const char *v = lua_tolstring(apState, i, nullptr);
        LuaThread::QInstance().OutputString(v);
    }
    return 0;
}

int OutputFuncR(lua_State *apState) {
    int args = lua_gettop(apState);
    for (int i = 1; i <= args; ++i) {
        BSStaticStringT<2048> line;
        line = lua_tolstring(apState, i, nullptr);
        line += "\n";
        LuaThread::QInstance().OutputString(line.QString());
    }
    return 0;
}

int luasleep(lua_State *apState) {
    float object = luaL_checknumber(apState, 1);
    BSSleep(static_cast<unsigned int>(object * 1000.0f));
    return 0;
}

int ttdirty(lua_State *) {
    LuaThread::QInstance().SetDirty();
    return 0;
}

int path(lua_State *apState) {
    const char *ppath = LuaThread::QInstance().GetPath();
    lua_pushstring(apState, ppath);
    return 1;
}

int datapath(lua_State *apState) {
    const char *ppath = LuaThread::QInstance().GetPath();
    lua_pushstring(apState, ppath);
    return 1;
}

int getchar(lua_State *apState) {
    unsigned char res = LuaThread::QInstance().GetChar();
    lua_pushinteger(apState, res);
    return 1;
}

int bsfixedstringnew(lua_State *apState) {
    int args = lua_gettop(apState);
    BSFixedString *pstring = static_cast<BSFixedString *>(lua_newuserdata(apState, sizeof(BSFixedString)));
    if (args) {
        BSFixedString *psrcString = static_cast<BSFixedString *>(luaL_testudata(apState, 1, "BSFixedStringM"));
        if (psrcString)
            new (pstring) BSFixedString(*psrcString);
        else {
            const char *pvalue = lua_tolstring(apState, 1, nullptr);
            new (pstring) BSFixedString(pvalue);
        }
    } else
        new (pstring) BSFixedString();
    luaL_getmetatable(apState, "BSFixedStringM");
    lua_setmetatable(apState, -2);
    return 1;
}

int bsfixedstringnewset(lua_State *apState, const BSFixedString &arSource) {
    BSFixedString *pstring = static_cast<BSFixedString *>(lua_newuserdata(apState, sizeof(BSFixedString)));
    new (pstring) BSFixedString(arSource);
    luaL_getmetatable(apState, "BSFixedStringM");
    lua_setmetatable(apState, -2);
    return 1;
}

int bsfixedstringgc(lua_State *apState) {
    BSFixedString *pstring = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    pstring->~BSFixedString();
    return 0;
}

int bsfixedstringset(lua_State *apState) {
    BSFixedString *pbsString = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    const char *pstring = luaL_checklstring(apState, 2, nullptr);
    *pbsString = BSFixedString(pstring);
    return 0;
}

int bsfixedstringstartswith(lua_State *apState) {
    BSFixedString *pbsString = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    const char *pstring = luaL_checklstring(apState, 2, nullptr);
    unsigned __int64 len = BSstrlen(pstring);
    bool bres = false;
    if (len <= pbsString->QLength())
        bres = BSstrnicmp(pbsString->QString(), pstring, len) == 0;
    lua_pushboolean(apState, bres);
    return 1;
}

int bsfixedstringfind(lua_State *apState) {
    BSFixedString *pbsString = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    const char *pstring = luaL_checklstring(apState, 2, nullptr);
    unsigned __int64 len = BSstrlen(pstring);
    bool bres = false;
    if (len <= pbsString->QLength()) {
        MemoryManager::AutoScrapBuffer buffer(len + 8, 8);
        char *ppattern = static_cast<char *>(buffer.QPtr());
        char *ptmp = ppattern;
        *ptmp++ = '*';
        for (unsigned int i = 0; i < len; ++i)
            *ptmp++ = pstring[i];
        *ptmp++ = '*';
        *ptmp = 0;
        const char *pvalue = pbsString->QString();
        bres = WildCard::Match(pvalue, ppattern, 0);
    }
    lua_pushboolean(apState, bres);
    return 1;
}

int bsfixedstringseq(lua_State *apState) {
    BSFixedString *pbsString1 = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    BSFixedString *pbsString2 = static_cast<BSFixedString *>(luaL_testudata(apState, 2, "BSFixedStringM"));
    if (pbsString2)
        lua_pushboolean(apState, *pbsString1 == *pbsString2);
    else {
        const char *pvalue = lua_tolstring(apState, 2, nullptr);
        BSFixedString tst(pvalue);
        lua_pushboolean(apState, *pbsString1 == tst);
    }
    return 1;
}

int bsfixedstringget(lua_State *apState) {
    BSFixedString *pbsString = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    if (pbsString->QEmpty())
        lua_pushnil(apState);
    else
        lua_pushstring(apState, pbsString->QString());
    return 1;
}

int bsfixedstringlen(lua_State *apState) {
    BSFixedString *pbsString = static_cast<BSFixedString *>(luaL_checkudata(apState, 1, "BSFixedStringM"));
    lua_pushinteger(apState, pbsString->QLength());
    return 1;
}

int arraynew(lua_State *apState) {
    unsigned int size = luaL_checkinteger(apState, 1);
    if (size) {
        TerminalBuffer *pbuffer = static_cast<TerminalBuffer *>(lua_newuserdata(apState, size + sizeof(unsigned int)));
        pbuffer->Size = size;
        luaL_getmetatable(apState, "carrayM");
        lua_setmetatable(apState, -2);
    } else
        lua_pushnil(apState);
    return 1;
}

TerminalBuffer *CheckArray(lua_State *apState) {
    TerminalBuffer *pbuffer = static_cast<TerminalBuffer *>(luaL_checkudata(apState, 1, "carrayM"));
    luaL_argcheck(apState, pbuffer != nullptr, 1, " carray' expected");
    return pbuffer;
}

char *ArrayGetAt(lua_State *apState) {
    TerminalBuffer *pbuffer = CheckArray(apState);
    if (pbuffer) {
        unsigned int index = luaL_checkinteger(apState, 2);
        if (index >= pbuffer->Size) {
            BSStaticStringT<256> errorString;
            errorString.SPrintF("carray index out of range %u|%u", index, pbuffer->Size);
            luaL_argerror(apState, 2, errorString.QString());
        }
        return &pbuffer->pData[index];
    }
    return nullptr;
}

int arrayget(lua_State *apState) {
    char *pbuffer = ArrayGetAt(apState);
    lua_pushinteger(apState, pbuffer ? *pbuffer : 0);
    return 1;
}

int arrayset(lua_State *apState) {
    char *pbuffer = ArrayGetAt(apState);
    if (pbuffer)
        *pbuffer = static_cast<char>(luaL_checkinteger(apState, 3));
    return 0;
}

int arrayclear(lua_State *apState) {
    TerminalBuffer *pbuffer = CheckArray(apState);
    int value = luaL_checkinteger(apState, 2);
    BSmemset(pbuffer->pData, value, pbuffer->Size);
    return 0;
}

int arraysize(lua_State *apState) {
    TerminalBuffer *pbuffer = CheckArray(apState);
    lua_pushinteger(apState, pbuffer ? pbuffer->Size : 0);
    return 1;
}

int array2string(lua_State *apState) {
    TerminalBuffer *pbuffer = CheckArray(apState);
    lua_pushfstring(apState, "carray(%d)", pbuffer ? pbuffer->Size : 0);
    return 1;
}

int randinit(lua_State *apState) {
    unsigned int seed = luaL_checkinteger(apState, 1);
    BSRandom::Init(seed);
    return 0;
}

int randint(lua_State *apState) {
    int args = lua_gettop(apState);
    switch (args) {
    case 0:
        lua_pushinteger(apState, RandomUnsignedInt(0xffffffff));
        break;
    case 1: {
        unsigned int max = luaL_checkinteger(apState, 1);
        lua_pushinteger(apState, RandomUnsignedInt(max));
        break;
    }
    case 2: {
        unsigned int min = luaL_checkinteger(apState, 1);
        unsigned int max = luaL_checkinteger(apState, 2);
        lua_pushinteger(apState, RandomUnsignedInt(min, max));
        break;
    }
    }
    return 1;
}

int randfloat(lua_State *apState) {
    int args = lua_gettop(apState);
    switch (args) {
    case 1: {
        float max = luaL_checknumber(apState, 1);
        lua_pushnumber(apState, RandomFloat(0.0f, max));
        break;
    }
    case 2: {
        float min = luaL_checknumber(apState, 1);
        float max = luaL_checknumber(apState, 2);
        lua_pushnumber(apState, RandomFloat(min, max));
        break;
    }
    default:
        lua_pushnumber(apState, RandomFloat0To1());
        break;
    }
    return 1;
}

int randfloatseed(lua_State *apState) {
    int args = lua_gettop(apState);
    unsigned int seed = luaL_checkinteger(apState, 1);
    switch (args) {
    case 2: {
        float max = luaL_checknumber(apState, 2);
        lua_pushnumber(apState, BSRandom::Float0To1Seed(seed) * max);
        break;
    }
    case 3: {
        float min = luaL_checknumber(apState, 1);
        float max = luaL_checknumber(apState, 2);
        float range = max - min;
        lua_pushnumber(apState, BSRandom::Float0To1Seed(seed) * range + min);
        break;
    }
    default:
        lua_pushnumber(apState, BSRandom::Float0To1Seed(seed));
        break;
    }
    return 1;
}

}}  // namespace BSVM::Lua
