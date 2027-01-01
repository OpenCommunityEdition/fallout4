#pragma once
// The functions of Windows that the game calls, under names of its own. Include this only where they are needed: it brings windows.h.

#include "bscore/bscoreutils.h"
#include <intrin.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <windows.h>

#include <shellapi.h>
#include <shlobj.h>
#undef small  // the headers of Windows make it a name for char, and Havok has variables of that name

inline unsigned __int64 BSGetTickCount() { return GetTickCount64(); }
inline unsigned int BSGetCurrentThreadID() { return GetCurrentThreadId(); }
inline void BSSleep(unsigned __int64 auiMilliseconds) { Sleep(static_cast<DWORD>(auiMilliseconds)); }
inline void BSYield() { SwitchToThread(); }
inline void BSOutputDebugString(const char *apString) { OutputDebugStringA(apString); }

inline int BSsplitpath(const char *apPath, char *apDrive, size_t auiDriveSize, char *apDir, size_t auiDirSize, char *apName,
                       size_t auiNameSize, char *apExt, size_t auiExtSize) {
    return _splitpath_s(apPath, apDrive, auiDriveSize, apDir, auiDirSize, apName, auiNameSize, apExt, auiExtSize);
}

inline int BSfopen(FILE **appFile, const char *apName, const char *apMode) { return fopen_s(appFile, apName, apMode); }
inline int BSaccess(const char *apPath, int aiMode) { return _access(apPath, aiMode); }
inline int BSstat(const char *apPath, struct _stat64i32 *apStat) { return _stat64i32(apPath, apStat); }

inline int BSmakepath(char *apPath, size_t auiSize, const char *apDrive, const char *apDir, const char *apName, const char *apExt) {
    return _makepath_s(apPath, auiSize, apDrive, apDir, apName, apExt);
}

inline void BSDebugBreak() { DebugBreak(); }
inline void BSSyncMemory() { _mm_mfence(); }
inline unsigned int BSTlsAlloc() { return TlsAlloc(); }
inline void BSTlsFree(unsigned int auiIndex) { TlsFree(auiIndex); }
inline void *BSTlsGetValue(unsigned int auiIndex) { return TlsGetValue(auiIndex); }
inline void BSTlsSetValue(unsigned int auiIndex, void *apValue) { TlsSetValue(auiIndex, apValue); }

inline void BSCaptureStackBackTrace(BSCoreUtils::StackTrace &arTrace, unsigned int auiSkip, bool) {
    arTrace.uiNumFrames = RtlCaptureStackBackTrace(auiSkip, BSCoreUtils::StackTrace::GetCaptureDepth(),
                                                   reinterpret_cast<void **>(arTrace.FramesA), nullptr);
}

inline bool BSIsDebuggerPresent() { return IsDebuggerPresent() == TRUE; }

inline void BSWideToMultiByteChar(const wchar_t *apSource, char *apDest, size_t auiDestSize) {
    WideCharToMultiByte(CP_UTF8, 0, apSource, -1, apDest, static_cast<int>(auiDestSize), nullptr, nullptr);
}

inline int BSMessageBox(HWND ahWnd, const char *apText, const char *apCaption, unsigned int auiType) {
    return MessageBoxA(ahWnd, apText, apCaption, auiType);
}

inline unsigned int BSGetCurrentDirectory(unsigned int auiSize, char *apBuffer) { return GetCurrentDirectoryA(auiSize, apBuffer); }

inline BOOL BSGetFileAttributesEx(const char *apName, GET_FILEEX_INFO_LEVELS aeLevel, void *apInfo) {
    return GetFileAttributesExA(apName, aeLevel, apInfo);
}

inline BOOL BSCreateDirectory(const char *apPath, SECURITY_ATTRIBUTES *apSecurity) { return CreateDirectoryA(apPath, apSecurity); }
inline BOOL BSDeleteFile(const char *apName) { return DeleteFileA(apName); }

inline BOOL BSCopyFile(const char *apSource, const char *apDest, BOOL abFailIfExists) {
    return CopyFileA(apSource, apDest, abFailIfExists);
}

inline int BSCompareFileTime(const FILETIME &arLeft, const FILETIME &arRight) { return CompareFileTime(&arLeft, &arRight); }

inline void *BSCreateFile(const char *apName, unsigned int auiAccess, unsigned int auiShareMode, SECURITY_ATTRIBUTES *apSecurity,
                          unsigned int auiDisposition, unsigned int auiFlags, void *ahTemplate) {
    return CreateFileA(apName, auiAccess, auiShareMode, apSecurity, auiDisposition, auiFlags, ahTemplate);
}

inline DWORD BSGetModuleFileName(HMODULE ahModule, char *apBuffer, unsigned int auiSize) {
    return GetModuleFileNameA(ahModule, apBuffer, auiSize);
}

inline void *BSFindFirstFile(const char *apName, WIN32_FIND_DATAA *apData) { return FindFirstFileA(apName, apData); }
inline BOOL BSFindNextFile(void *ahFind, WIN32_FIND_DATAA *apData) { return FindNextFileA(ahFind, apData); }
inline HMODULE BSLoadLibrary(const char *apName) { return LoadLibraryA(apName); }

inline HWND BSCreateWindow(const char *apClass, const char *apName, DWORD auiStyle, int aiX, int aiY, int aiWidth, int aiHeight,
                           HWND ahParent, HMENU ahMenu, HINSTANCE ahInstance, void *apParam) {
    return CreateWindowExA(0, apClass, apName, auiStyle, aiX, aiY, aiWidth, aiHeight, ahParent, ahMenu, ahInstance, apParam);
}

inline ATOM BSRegisterClass(WNDCLASSA *apClass) { return RegisterClassA(apClass); }
inline BOOL BSUnregisterClass(const char *apClass, HINSTANCE ahInstance) { return UnregisterClassA(apClass, ahInstance); }

inline DWORD BSGetPrivateProfileString(const char *apSection, const char *apKey, const char *apDefault, char *apBuffer, DWORD auiSize,
                                       const char *apFile) {
    return GetPrivateProfileStringA(apSection, apKey, apDefault, apBuffer, auiSize, apFile);
}

inline BOOL BSSetWindowText(HWND ahWnd, const char *apText) { return SetWindowTextA(ahWnd, apText); }

inline BOOL BSGetDiskFreeSpaceEx(const char *apDirectory, ULARGE_INTEGER *apAvailable, ULARGE_INTEGER *apTotal, ULARGE_INTEGER *apFree) {
    return GetDiskFreeSpaceExA(apDirectory, apAvailable, apTotal, apFree);
}

inline void *BSCreateEvent(SECURITY_ATTRIBUTES *apSecurity, BOOL abManual, BOOL abInitialState, const char *apName) {
    return CreateEventA(apSecurity, abManual, abInitialState, apName);
}

inline void *BSOpenEvent(DWORD auiAccess, BOOL abInherit, const char *apName) { return OpenEventA(auiAccess, abInherit, apName); }

inline void *BSCreateMutex(SECURITY_ATTRIBUTES *apSecurity, BOOL abOwner, const char *apName) {
    return CreateMutexA(apSecurity, abOwner, apName);
}

inline void *BSOpenMutex(DWORD auiAccess, BOOL abInherit, const char *apName) { return OpenMutexA(auiAccess, abInherit, apName); }
inline BOOL BSGetUserName(char *apBuffer, DWORD *apSize) { return GetUserNameA(apBuffer, apSize); }
inline unsigned int BSGetDriveType(const char *apRoot) { return GetDriveTypeA(apRoot); }
inline HWND BSFindWindow(const char *apClass, const char *apName) { return FindWindowA(apClass, apName); }

inline HRESULT BSSHGetFolderPath(HWND ahWnd, int aiFolder, void *ahToken, DWORD auiFlags, char *apPath) {
    return SHGetFolderPathA(ahWnd, aiFolder, ahToken, auiFlags, apPath);
}

inline DWORD BSGetLogicalDriveStrings(DWORD auiSize, char *apBuffer) { return GetLogicalDriveStringsA(auiSize, apBuffer); }

inline HINSTANCE BSShellExecute(HWND ahWnd, const char *apOperation, const char *apFile, const char *apParameters,
                                const char *apDirectory, int aiShow) {
    return ShellExecuteA(ahWnd, apOperation, apFile, apParameters, apDirectory, aiShow);
}


// These do something only on the consoles.
inline void BSSetThreadAffinityAll(void *) {}
inline void BSSetThreadAffinityBackground(void *) {}
inline void BSSetThreadAffinityForeground() {}
inline void BSSetThreadAffinityBackground() {}

namespace BSCoreUtils {

struct BSCPUFeatures {
    BSCPUFeatures()
        : x64(false), FPU(false), MMX(false), MMXEXT(false), SSE(false), SSE2(false), SSE3(false), SSSE3(false),
          SSE41(false), SSE42(false), SSE4a(false), AVX(false), AVX2(false), AVX512(false), AVX512DQ(false), AVX512PF(false),
          AVX512ER(false), AVX512CD(false), AVX512BW(false), AVX512VL(false), AES(false), ADX(false), SHA(false), XOP(false),
          FMA3(false), FMA4(false) {}

    bool x64;
    bool FPU;
    bool MMX;
    bool MMXEXT;
    bool SSE;
    bool SSE2;
    bool SSE3;
    bool SSSE3;
    bool SSE41;
    bool SSE42;
    bool SSE4a;
    bool AVX;
    bool AVX2;
    bool AVX512;
    bool AVX512DQ;
    bool AVX512PF;
    bool AVX512ER;
    bool AVX512CD;
    bool AVX512BW;
    bool AVX512VL;
    bool AES;
    bool ADX;
    bool SHA;
    bool XOP;
    bool FMA3;
    bool FMA4;
};

}  // namespace BSCoreUtils

inline bool operator<(const FILETIME &arLeft, const FILETIME &arRight) {
    return arLeft.dwHighDateTime < arRight.dwHighDateTime ||
        (arLeft.dwHighDateTime == arRight.dwHighDateTime && arLeft.dwLowDateTime < arRight.dwLowDateTime);
}
