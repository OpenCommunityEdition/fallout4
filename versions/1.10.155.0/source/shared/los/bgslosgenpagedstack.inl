#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\los\\BGSLOSGenPagedStack.inl"

template <class T>
BGSLOSGenPagedStack<T>::BGSLOSGenPagedStack(unsigned int auiBufferCount) : uiBufferCount(auiBufferCount), uiCurrentCount(0), uiTotalCount(0) {
    pBuffer = new T[uiBufferCount];
    hFile = INVALID_HANDLE_VALUE;
}

template <class T>
BGSLOSGenPagedStack<T>::~BGSLOSGenPagedStack() {
    if (hFile != INVALID_HANDLE_VALUE) {
        CloseHandle(hFile);

        char pfileName[MAX_PATH];
        GetFileName(pfileName);
        BSDeleteFile(pfileName);
    }

    delete[] pBuffer;
}

template <class T>
void BGSLOSGenPagedStack<T>::Push(const T &arElement) {
    pBuffer[uiCurrentCount] = arElement;
    ++uiCurrentCount;
    ++uiTotalCount;
    if (uiCurrentCount == uiBufferCount)
        PageBuffer();
}

template <class T>
bool BGSLOSGenPagedStack<T>::Pop(T &arElement) {
    if (uiTotalCount == 0)
        return false;

    if (uiCurrentCount == 0)
        LoadBuffer();

    --uiCurrentCount;
    --uiTotalCount;
    arElement = pBuffer[uiCurrentCount];
    return true;
}

template <class T>
void BGSLOSGenPagedStack<T>::PageBuffer() {
    if (hFile == INVALID_HANDLE_VALUE) {
        char pfileName[MAX_PATH];
        GetFileName(pfileName);
        hFile = BSCreateFile(pfileName, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    }

    unsigned int uisize = uiBufferCount * sizeof(T);
    DWORD uisizeWritten = 0;
    WriteFile(hFile, pBuffer, uisize, &uisizeWritten, 0);
    BSASSERT(92, uisize == uisizeWritten, "Error writing to file");
    uiCurrentCount = 0;
}

template <class T>
void BGSLOSGenPagedStack<T>::LoadBuffer() {
    BSASSERT(105, hFile != INVALID_HANDLE_VALUE, "Invalid file when calling LoadBuffer()");

    int isize = uiBufferCount * sizeof(T);
    DWORD uisizeRead = 0;
    SetFilePointer(hFile, -isize, 0, FILE_CURRENT);
    BOOL bresult = ReadFile(hFile, pBuffer, isize, &uisizeRead, 0);
    BSASSERT(115, bresult && isize == uisizeRead, "Error reading from file");
    uiCurrentCount = uiBufferCount;

    // The file ends where this page began.
    SetFilePointer(hFile, -isize, 0, FILE_CURRENT);
    SetEndOfFile(hFile);
}

template <class T>
void BGSLOSGenPagedStack<T>::GetFileName(char *apFileName) {
    BSsprintf(apFileName, MAX_PATH, "%p.dat", this);
}
