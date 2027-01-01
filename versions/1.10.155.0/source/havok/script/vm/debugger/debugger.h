#pragma once
#include "havok/script/vm/debugger/breakpoint.h"
#include "havok/script/vm/debugger/debuginstance.h"

namespace hkbInternal { struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace hks { class Breakpoint; struct Method; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class Debugger {
    friend class DebugInstance;
    friend class Debugger_manageEntryPC;
public:
    enum CallBackActions {
        ACTION_CONTINUE,
        ACTION_STEP_IN,
        ACTION_STEP_OUT,
        ACTION_STEP_OVER,
    };
    enum RunMode {
        RUN_CONTINUE,
        RUN_STEP_IN,
        RUN_STEP_OUT,
        RUN_STEP_OVER,
    };
private:
    virtual void OnRegisterCallBack(hkbInternal::hks::DebugInstance *) = 0;
    virtual void OnUnRegisterCallBack(hkbInternal::hks::DebugInstance *) = 0;
    virtual bool OnPollCallback(hkbInternal::hks::DebugInstance *);
    virtual void OnTick(hkbInternal::hks::DebugInstance *);
    virtual void OnFileLoadCallback(hkbInternal::hks::DebugInstance *, const char *) = 0;
    virtual void OnLoadNamedStringCallback(hkbInternal::hks::DebugInstance *, const char *, unsigned __int64, const char *, char *, unsigned __int64) = 0;
    virtual bool OnPrintCallBack(hkbInternal::hks::DebugInstance *, int) = 0;
    virtual hkbInternal::hks::Debugger::CallBackActions OnPausedCallBack(hkbInternal::hks::DebugInstance *, const char *, int) = 0;
    virtual hkbInternal::hks::Debugger::CallBackActions OnSteppingCallBack(hkbInternal::hks::DebugInstance *, const char *, int) = 0;
    virtual bool OnCFunctionCallBack(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::cclosure *) = 0;
    virtual hkbInternal::hks::Debugger::CallBackActions OnBreakpointCallBack(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::Breakpoint *) = 0;
    virtual hkbInternal::hks::Debugger::CallBackActions OnLuaExceptionCallBack(hkbInternal::hks::DebugInstance *, const char *, int, const int, const char *) = 0;
    virtual void OnRuntimeProfileStatsCallBack(hkbInternal::hks::DebugInstance *, hkbInternal::hks::DebugInstance::RuntimeProfilerStats *) = 0;
    virtual void OnMethodCreated(hkbInternal::hks::DebugInstance *, hkbInternal::lua_State *, hkbInternal::hks::Method *) = 0;
    virtual void OnMethodReleased(hkbInternal::hks::DebugInstance *, hkbInternal::lua_State *, hkbInternal::hks::Method *) = 0;
    virtual hkbInternal::hks::Debugger::CallBackActions OnLuaAssertionCallBack(hkbInternal::hks::DebugInstance *, const char *, int, const char *) = 0;
public:
    virtual void SendValidateBreakpoint(hkbInternal::hks::Breakpoint *, bool);
protected:
    virtual void Release();
    virtual ~Debugger();
public:
    virtual int isActive() const;
    void Init(void * (*)(void *, void *, unsigned __int64, unsigned __int64), void *);
    void Register(hkbInternal::lua_State *);
    void UnRegister(hkbInternal::hks::DebugInstance *);
    void SetProfilerState(hkbInternal::lua_State *);
    void AddBreakpoint(hkbInternal::hks::Breakpoint *);
    void RemoveBreakpoint(hkbInternal::hks::Breakpoint *);
    void EnableBreakpoint(hkbInternal::hks::Breakpoint *);
    void DisableBreakpoint(hkbInternal::hks::Breakpoint *);
    hkbInternal::hks::Breakpoint * FindBreakpoint(const char *, int);
    void RemoveAllBreakpoints();
    int CountRegisteredStates() const;
    static void pushBuildInfo(hkbInternal::lua_State *);
    void * Allocate(void *, unsigned __int64, unsigned __int64);
    hkbInternal::hks::Debugger::RunMode GetRunMode() const;
protected:
    Debugger();
private:
    void OnLoadNamedString(hkbInternal::hks::DebugInstance *, const char *, unsigned __int64, const char *, char *, unsigned __int64);
    void OnFileLoad(hkbInternal::hks::DebugInstance *, const char *);
    int OnPrint(hkbInternal::hks::DebugInstance *, int);
    int OnPoll(hkbInternal::hks::DebugInstance *);
    int OnCFunctionCall(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::cclosure *);
    void OnPaused(hkbInternal::hks::DebugInstance *);
    void OnStepping(hkbInternal::hks::DebugInstance *);
    int OnBreakpoint(hkbInternal::hks::DebugInstance *, hkbInternal::hks::Breakpoint *);
    void OnLuaException(hkbInternal::hks::DebugInstance *, const int, const char *);
    void OnRuntimeProfileStats(hkbInternal::hks::DebugInstance *, hkbInternal::hks::DebugInstance::RuntimeProfilerStats *);
    void OnLuaAssertion(hkbInternal::hks::DebugInstance *, const char *);
    void HandleCallBackAction(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::Debugger::CallBackActions);
public:
    int & getStackLevelLineNum(int level) { return m_stackLevelLineNumTracking[level % 64]; }
protected:
    const hkbInternal::hksInstruction * m_entryPC;  // 0x8
private:
    hkbInternal::hks::Debugger::RunMode m_runMode;  // 0x10
    int m_targetCallstackLevel;  // 0x14
    hkbInternal::lua_State * m_targetState;  // 0x18
    int m_stackLevelLineNumTracking[64];  // 0x20
    void * (*m_allocatorFunction)(void *, void *, unsigned __int64, unsigned __int64);  // 0x120
    void * m_allocatorUserData;  // 0x128
    unsigned __int64 m_allocated;  // 0x130
protected:
    hkbInternal::hks::BreakpointList m_breakpoints;  // 0x138
    hkbInternal::hks::DebugInstance * m_head;  // 0x548
    hkbInternal::lua_State * m_profilerState;  // 0x550
public:
    unsigned __int64 m_lastTime;  // 0x558
    int m_ToggleProfile;  // 0x560
};

}  // namespace hks

}  // namespace hkbInternal
