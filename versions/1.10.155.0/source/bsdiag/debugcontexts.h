#pragma once

class DebugContextTracker;
struct DebugContext;

enum DEBUG_CONTEXT {
    DEBUG_CONTEXT_NONE,
    DEBUG_CONTEXT_SYSTEM,
    DEBUG_CONTEXT_SYS_MEM,
    DEBUG_CONTEXT_SYS_DEBUG,
    DEBUG_CONTEXT_SYS_IO,
    DEBUG_CONTEXT_SYS_OTHER,
    DEBUG_CONTEXT_RENDERER,
    DEBUG_CONTEXT_REN_GENERAL,
    DEBUG_CONTEXT_REN_SHADERS,
    DEBUG_CONTEXT_HAVOK,
    DEBUG_CONTEXT_OTHER,
    DEBUG_CONTEXT_INTERNAL_COUNT,
    DEBUG_CONTEXT_USER_0,
    DEBUG_CONTEXT_USER_255 = 267,
    DEBUG_CONTEXT_MAX,
};

struct DebugContext {
    const char * pcName;  // 0x0
    DEBUG_CONTEXT iId;  // 0x8
    DEBUG_CONTEXT iParentId;  // 0xc
};

class DebugContextTracker {
public:
    static DebugContextTracker & Instance() { return s_Instance; }
    int GetThreadIndexByThreadID(unsigned int aiThreadID) const;
    int GetCurrentThreadIndex() const;
    void SetDebugContext(unsigned int aiThreadID, DEBUG_CONTEXT context);
    void SetDebugContext(DEBUG_CONTEXT context);
    void SetDebugContextByThreadIndex(unsigned int auiThreadIndex, DEBUG_CONTEXT aeContext);
    DEBUG_CONTEXT GetDebugContext(unsigned int aiThreadID) const;
    DEBUG_CONTEXT GetDebugContext() const;
    DEBUG_CONTEXT GetDebugContextByThreadIndex(unsigned int auiThreadIndex) const {
        if (auiThreadIndex < 32)
            return pDebugContextA[auiThreadIndex];
        return DEBUG_CONTEXT_NONE;
    }
    static DebugContext GetContextInfo(DEBUG_CONTEXT);
    static DebugContext GetInternalContextInfo(DEBUG_CONTEXT);
    static DebugContext GetUserContextInfo(DEBUG_CONTEXT aeUserContext);
private:
    DebugContextTracker();
    void SetupDebugContexts();
    int CleanUpThreadMap();
    static const unsigned int uiMaxThreadsC;
    static DebugContextTracker s_Instance;
    static DebugContext pInternalContextsA[11];
    DEBUG_CONTEXT pDebugContextA[32];  // 0x0
    unsigned int pThreadMapA[32];  // 0x80
};

#ifdef BETAVERSION
class AutoDebugContext {
public:
    AutoDebugContext(DEBUG_CONTEXT aeContext);
    ~AutoDebugContext();
    void Enter(DEBUG_CONTEXT aeContext);
    void Leave();
private:
    DEBUG_CONTEXT eOldContext;
    DEBUG_CONTEXT eNewContext;
    unsigned int iThreadIndex;
};
#endif
