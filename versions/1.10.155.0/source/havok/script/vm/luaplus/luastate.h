#pragma once

namespace hkbInternal { class HksStateSettings; struct lua_Debug; struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; class LuaStackObject; class LuaState; class LuaStateAuto; class LuaStateOutFile; class LuaStateOwner; }}

namespace hkbInternal {

namespace LuaPlus {

extern void (*g_errorFunction)(hkbInternal::lua_State *, const char *);

void RegisterErrorCallback(void (*callback)(hkbInternal::lua_State *, const char *));
void ReportError(hkbInternal::lua_State * state);
void ReportBadArgument(hkbInternal::lua_State * state, int narg);
void ReportStackTrace(hkbInternal::lua_State * state, const char * message);

class LuaState {
public:
    enum DumpObjectTypes {
        DUMP_ALPHABETICAL = 1,
        DUMP_WRITEALL,
        DUMP_WRITETABLEPOINTERS = 4,
    };
    enum DefaultMaxIndent {
        DEFAULT_MAX_INDENT = -1,
    };
    static hkbInternal::LuaPlus::LuaState * Create(hkbInternal::HksStateSettings &, bool);
    static hkbInternal::LuaPlus::LuaState * Create(bool);
    static hkbInternal::LuaPlus::LuaObject CreateThread(hkbInternal::LuaPlus::LuaState *);
    static void Destroy(hkbInternal::LuaPlus::LuaState *);
    int (*AtPanic(int (*)(hkbInternal::lua_State *)))(hkbInternal::lua_State *);
    void OpenLibs();
    hkbInternal::LuaPlus::LuaStackObject Stack(int);
    hkbInternal::LuaPlus::LuaStackObject StackTop();
    int GetTop() const;
    void SetTop(int);
    void PushValue(hkbInternal::LuaPlus::LuaStackObject &);
    void PushValue(int);
    void Remove(int);
    void Insert(int);
    void Replace(int);
    void CheckStack(int, const char *);
    int CheckStack(int);
    void XMove(hkbInternal::LuaPlus::LuaState *, int);
    void Pop(int);
    int Equal(const hkbInternal::LuaPlus::LuaObject &, const hkbInternal::LuaPlus::LuaObject &);
    int Equal(int, int);
    int RawEqual(int, int);
    int LessThan(const hkbInternal::LuaPlus::LuaObject &, const hkbInternal::LuaPlus::LuaObject &);
    int LessThan(int, int);
    hkbInternal::LuaPlus::LuaStackObject PushNil();
    hkbInternal::LuaPlus::LuaStackObject PushNumber(const float);
    hkbInternal::LuaPlus::LuaStackObject PushInteger(const int);
    hkbInternal::LuaPlus::LuaStackObject PushLString(const char *, unsigned __int64);
    hkbInternal::LuaPlus::LuaStackObject PushString(const char *);
    hkbInternal::LuaPlus::LuaStackObject PushVFString(const char *, char *);
    hkbInternal::LuaPlus::LuaStackObject PushFString(const char *, ...);
    hkbInternal::LuaPlus::LuaStackObject PushCClosure(int (*)(hkbInternal::LuaPlus::LuaState *), int);
    hkbInternal::LuaPlus::LuaStackObject PushCClosure(int (*)(hkbInternal::lua_State *), int);
    hkbInternal::LuaPlus::LuaStackObject PushFunction(int (*)(hkbInternal::lua_State *));
    hkbInternal::LuaPlus::LuaStackObject PushBoolean(const bool);
    hkbInternal::LuaPlus::LuaStackObject PushLightUserData(void *);
    hkbInternal::LuaPlus::LuaStackObject PushThread();
    hkbInternal::LuaPlus::LuaStackObject CreateTable(int, int);
    hkbInternal::LuaPlus::LuaStackObject NewUserData(unsigned __int64);
    void GetTable(int);
    void RawGet(int);
    void RawGetI(int, int);
    hkbInternal::LuaPlus::LuaStackObject GetMetaTable(int);
    void SetTable(int);
    void RawSet(int);
    void RawSetI(int, int);
    void SetMetaTable(int);
    hkbInternal::LuaPlus::LuaObject GetGlobals();
    hkbInternal::LuaPlus::LuaStackObject GetGlobals_Stack();
    hkbInternal::LuaPlus::LuaObject GetRegistry();
    hkbInternal::LuaPlus::LuaStackObject GetRegistry_Stack();
    hkbInternal::LuaPlus::LuaObject GetGlobal(const char *);
    hkbInternal::LuaPlus::LuaStackObject GetGlobal_Stack(const char *);
    void Call(int, int);
    int PCall(int, int, int);
    int CPCall(int (*)(hkbInternal::lua_State *), void *);
    int Load(const char * (*)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *, const char *);
    int Dump(int (*)(hkbInternal::lua_State *, const void *, unsigned __int64, void *), void *, int, char);
    int Dump(int (*)(hkbInternal::lua_State *, const void *, unsigned __int64, void *), void *);
    int CoYield(int);
    int CoResume(int);
    int CoStatus();
    int CollectGarbage(int, int);
    int GC(int, int);
    int Error(const char *, ...);
    int Error();
    int Next(int);
    void Concat(int);
    int GetStack(int, hkbInternal::lua_Debug *);
    int GetInfo(const char *, hkbInternal::lua_Debug *);
    const char * GetLocal(hkbInternal::lua_Debug *, int);
    const char * SetLocal(hkbInternal::lua_Debug *, int);
    const char * GetUpValue(int, int);
    const char * SetUpValue(int, int);
    int TypeError(int, const char *);
    int ArgError(int, const char *);
    const char * CheckLString(int, unsigned __int64 *);
    const char * OptLString(int, const char *, unsigned __int64 *);
    float CheckNumber(int);
    float OptNumber(int, float);
    int CheckInteger(int);
    int OptInteger(int, int);
    void CheckType(int, int);
    void CheckAny(int);
    hkbInternal::LuaPlus::LuaStackObject NewMetaTable(const char *);
    void * CheckUData(int, const char *);
    void Where(int);
    int CheckOption(int, const char *, const char * const *);
    int Ref(int);
    void Unref(int, int);
    int LoadFile(const char *);
    int LoadBuffer(const char *, unsigned __int64, const char *);
    int LoadStringW(const char *);
    const char * GSub(const char *, const char *, const char *);
    const char * FindTable(int, const char *, int);
    void ArgCheck(bool, int, const char *);
    const char * CheckString(int);
    const char * OptString(int, const char *);
    int CheckInt(int);
    int OptInt(int, int);
    long CheckLong(int);
    long OptLong(int, int);
    int DoFile(const char *);
    int DoString(const char *);
    int DoBuffer(const char *, unsigned __int64, const char *);
    bool DumpGlobals(hkbInternal::LuaPlus::LuaStateOutFile &, unsigned int, unsigned int);
    bool DumpGlobals(const char *, unsigned int, unsigned int);
    bool DumpObject(hkbInternal::LuaPlus::LuaStateOutFile &, hkbInternal::LuaPlus::LuaObject &, hkbInternal::LuaPlus::LuaObject &, unsigned int, int, unsigned int);
    operator hkbInternal::lua_State *();
    hkbInternal::lua_State * GetCState() const { return reinterpret_cast<hkbInternal::lua_State *>(const_cast<LuaState *>(this)); }
    static hkbInternal::LuaPlus::LuaState *CastState(hkbInternal::lua_State *apLua_State) {
        return reinterpret_cast<hkbInternal::LuaPlus::LuaState *>(apLua_State);
    }
    hkbInternal::LuaPlus::LuaStackObject BoxPointer(void *);
    void * UnBoxPointer(int);
    void SetFEnv(int);
    LuaState(hkbInternal::lua_State *);
    ~LuaState();
};

class LuaStateAuto {
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
public:
    const hkbInternal::LuaPlus::LuaState & operator*() const;
    hkbInternal::LuaPlus::LuaState & operator*();
    const hkbInternal::LuaPlus::LuaState * operator->() const;
    hkbInternal::LuaPlus::LuaState * operator->();
    hkbInternal::LuaPlus::LuaState * Get() const;
protected:
    LuaStateAuto(const hkbInternal::LuaPlus::LuaStateAuto &);
public:
    LuaStateAuto(hkbInternal::LuaPlus::LuaState *);
    LuaStateAuto();
protected:
    hkbInternal::LuaPlus::LuaStateAuto & operator=(const hkbInternal::LuaPlus::LuaStateAuto &);
public:
    hkbInternal::LuaPlus::LuaStateAuto & operator=(hkbInternal::LuaPlus::LuaState *);
    ~LuaStateAuto();
protected:
    void Assign(hkbInternal::LuaPlus::LuaState *);
public:
    hkbInternal::LuaPlus::LuaState * m_state;  // 0x0
};

class LuaStateOwner : public hkbInternal::LuaPlus::LuaStateAuto {
    LuaStateOwner(const hkbInternal::LuaPlus::LuaStateOwner &);
public:
    LuaStateOwner(hkbInternal::LuaPlus::LuaState *);
    LuaStateOwner(hkbInternal::HksStateSettings &, bool);
    LuaStateOwner(bool);
private:
    hkbInternal::LuaPlus::LuaStateOwner & operator=(const hkbInternal::LuaPlus::LuaStateOwner &);
public:
    hkbInternal::LuaPlus::LuaStateOwner & operator=(hkbInternal::LuaPlus::LuaState *);
    ~LuaStateOwner();
};

}  // namespace LuaPlus

}  // namespace hkbInternal

#include "havok/script/vm/luaplus/luastate.inl"
