#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMemoryExceptionTestingUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMemoryExceptionTestingUtil);
    hkMemoryExceptionTestingUtil();
    ~hkMemoryExceptionTestingUtil();
    static void create();
    static void destroy();
    static hkMemoryExceptionTestingUtil &getInstance();
    static void startNewDemo();
    static void startFrame();
    static void endFrame();
    static void allowMemoryExceptions(bool);
    static bool isMemoryAvailable(int);
    void startNewDemoImpl();
    void startFrameImpl();
    void endFrameImpl();
    void allowMemoryExceptionsImpl(bool);
    bool isMemoryAvailableImpl(int);
    static hkMemoryExceptionTestingUtil *s_instance;
    bool m_outOfMemory;
    int m_frameCounter;
    bool m_allowMemoryExceptions;
    bool m_wasCheckIdThrown[50];
};
