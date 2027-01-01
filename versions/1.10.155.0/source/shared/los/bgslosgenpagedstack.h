#pragma once
#include <windows.h>

// A stack for the generator of the line of sight data, which only the beta has. What does not fit into the buffer goes into a file.
template <class T>
class BGSLOSGenPagedStack {
public:
    BGSLOSGenPagedStack(unsigned int auiBufferCount);
    ~BGSLOSGenPagedStack();
    void Push(const T &arElement);
    bool Pop(T &arElement);

protected:
    void PageBuffer();
    void LoadBuffer();
    void GetFileName(char *apFileName);

    T *pBuffer;
    unsigned int uiBufferCount;
    unsigned int uiCurrentCount;
    unsigned int uiTotalCount;
    void *hFile;
};

#include "shared/los/bgslosgenpagedstack.inl"
