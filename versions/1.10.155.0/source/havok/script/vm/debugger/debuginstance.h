#pragma once

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace hks { class DebugInstance; class Debugger; struct HksClosure; struct Method; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class DebugInstance {
    friend class Debugger;
public:
    struct RuntimeProfilerStats {
        int hksTime;  // 0x0
        int callbackTime;  // 0x4
        int gcTime;  // 0x8
        int cFinalizerTime;  // 0xc
        __int64 heapSize;  // 0x10
        __int64 num_newuserdata;  // 0x18
        __int64 num_pushstring;  // 0x20
    };
    void Poll(hkbInternal::lua_State *, const hkbInternal::hksInstruction *, hkbInternal::HksObject *&);
    bool SteppingTest(hkbInternal::lua_State *, int);
    void CFunctionCall(hkbInternal::lua_State *, const hkbInternal::hksInstruction *, const hkbInternal::hks::cclosure *);
    void LuaFunctionCall(hkbInternal::lua_State *);
    void Return(hkbInternal::lua_State *, bool);
    hkbInternal::HksObject * LineTest(hkbInternal::lua_State *, const hkbInternal::hks::HksClosure *, const hkbInternal::hksInstruction *, hkbInternal::HksObject * const);
    bool Assertion(hkbInternal::lua_State *, const char *);
    void Exception(hkbInternal::lua_State *, const int, const char *);
    void SendRuntimeProfileStats(hkbInternal::lua_State *);
    void FileLoadEvent(hkbInternal::lua_State *, const char *);
    void loadNamedString(hkbInternal::lua_State *, const char *, unsigned __int64, const char *, char *, unsigned __int64);
    void Tick(hkbInternal::lua_State *);
    void OnRegister(hkbInternal::lua_State *);
    int isActive() const;
    void MethodCreated(hkbInternal::lua_State *, hkbInternal::hks::Method *);
    void MethodReleased(hkbInternal::lua_State *, hkbInternal::hks::Method *);
    int DebugPrintEvent(hkbInternal::lua_State *, int);
    void Pause();
    int Evaluate(const char *, int &, const int, int);
    hkbInternal::lua_State * State() const { return m_activeState; }
    hkbInternal::lua_State * MainState() const;
    hkbInternal::hks::Debugger * GetParent() { return m_owner; }
    void SaveStateForDebugging(hkbInternal::lua_State *, const hkbInternal::hksInstruction *);
    void RestoreStateAfterDebugging(hkbInternal::lua_State *);
private:
    void SteppingCallHandler(hkbInternal::lua_State *);
    void activeState(hkbInternal::lua_State *value) { m_activeState = value; }
    void activePC(const hkbInternal::hksInstruction *apHksInstruction) { m_activePC = apHksInstruction; }
    DebugInstance(hkbInternal::hks::Debugger *, hkbInternal::lua_State *);
    ~DebugInstance();
public:
    int m_savedObjects;  // 0x0
    int m_keepAliveObjects;  // 0x4
private:
    hkbInternal::lua_State * m_activeState;  // 0x8
    hkbInternal::lua_State * m_mainState;  // 0x10
    hkbInternal::hks::Debugger * m_owner;  // 0x18
    int m_DebuggerLevel;  // 0x20
    int stored_Hook_level;  // 0x24
    bool m_clearHook;  // 0x28
    const hkbInternal::hksInstruction * stored_Hook_return_addr;  // 0x30
    int m_debugStepLastLine;  // 0x38
    hkbInternal::hks::DebugInstance * m_next;  // 0x40
    const hkbInternal::hksInstruction * m_activePC;  // 0x48
    int runtimeProfileSendBufferWritePosition;  // 0x50
    hkbInternal::hks::DebugInstance::RuntimeProfilerStats runtimeProfileSendBuffer[30];  // 0x58
};

class DebugInstance_restorePC {
public:
    DebugInstance_restorePC(hkbInternal::lua_State *);
    ~DebugInstance_restorePC() {}
    hkbInternal::lua_State * m_luaState;  // 0x0
    int m_callstackLevel;  // 0x8
    const hkbInternal::hksInstruction * m_savedPc;  // 0x10
};

}  // namespace hks

}  // namespace hkbInternal
