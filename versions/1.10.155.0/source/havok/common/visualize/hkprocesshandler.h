#pragma once

class hkProcess;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class Allocator> class hkArray;

class hkProcessHandler {
public:
    virtual ~hkProcessHandler() {}
    virtual hkResult registerProcess(const char *, int) = 0;
    virtual int getProcessId(const char *) = 0;
    virtual const char *getProcessName(int) = 0;
    virtual hkProcess *getProcessByName(const char *) = 0;
    virtual void getProcessesByType(int, hkArray<hkProcess *, hkContainerHeapAllocator> &) = 0;
    virtual hkResult selectProcess(int) = 0;
    virtual hkResult createProcess(int) = 0;
    virtual hkResult deleteProcess(int) = 0;
};
