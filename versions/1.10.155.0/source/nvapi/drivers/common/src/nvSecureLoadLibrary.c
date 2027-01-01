#include "f4_common.h"
#include <stddef.h>
#include <windows.h>
#include <shellapi.h>
#include <string.h>

// @f4 0x14296b510
// nvGetSystemModuleHandleW   nvsecureloadlibrary.c:301
namespace f4m_14296b520 {
struct HINSTANCE_14296b520;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) HINSTANCE_14296b520* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

// True when a path contains a backslash or slash
int ContainsPathSeparator_f(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* CreateSystemFilePath_f(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b520 (handle of an already loaded system-directory module)
extern "C" HINSTANCE_14296b520* __cdecl nvGetSystemModuleHandleW(const wchar_t* pszModuleName)
{
    HINSTANCE_14296b520* hModule = 0;

    SetLastError(0);

    if (ContainsPathSeparator_f(pszModuleName))
    {
        SetLastError(0xa0);
    }
    else
    {
        wchar_t* pszFullPath = CreateSystemFilePath_f(pszModuleName);

        if (!pszModuleName || pszFullPath)
        {
            hModule = GetModuleHandleW(pszFullPath);
        }

        LocalFree(pszFullPath);
    }

    return hModule;
}
}   // namespace f4m_14296b520

// @f4 0x14296b590
// nvGetSystemModuleHandleA   nvsecureloadlibrary.c:335
namespace f4m_14296b5a0 {
struct HINSTANCE_14296b5a0;

extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" HINSTANCE_14296b5a0* __cdecl nvGetSystemModuleHandleW(const wchar_t* pszModuleName);

// Converts an ANSI string to a LocalAlloc'd wide string (null for a null input or on failure)
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296b5a0 (ANSI form of nvGetSystemModuleHandleW)
extern "C" HINSTANCE_14296b5a0* __cdecl nvGetSystemModuleHandleA(const char* pszModuleName)
{
    HINSTANCE_14296b5a0* hResult = 0;
    wchar_t* pszWideFileName = CreateUnicodeStringFromAscii(pszModuleName);

    if (!pszModuleName || pszWideFileName)
    {
        hResult = nvGetSystemModuleHandleW(pszWideFileName);
    }

    LocalFree(pszWideFileName);
    return hResult;
}
}   // namespace f4m_14296b5a0

// @f4 0x14296b5f0
// nvLoadSystemLibraryExW   nvsecureloadlibrary.c:349
namespace f4m_14296b600 {
struct HINSTANCE_14296b600;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) HINSTANCE_14296b600* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);

// Does the name contain a path separator?
int ContainsPathSeparator_f(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* CreateSystemFilePath_f(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b600 (loads a module by bare name from the system directory only)
extern "C" HINSTANCE_14296b600* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags)
{
    HINSTANCE_14296b600* hResult = 0;
    wchar_t* pszWideFileName;

    SetLastError(0);

    if (ContainsPathSeparator_f(pszFileName))
    {
        SetLastError(0xa0);
    }
    else
    {
        pszWideFileName = CreateSystemFilePath_f(pszFileName);
        if (!pszFileName || pszWideFileName)
        {
            hResult = LoadLibraryExW(pszWideFileName, 0, dwFlags & 0xffffe0f7);
        }

        LocalFree(pszWideFileName);
    }

    return hResult;
}
}   // namespace f4m_14296b600

// @f4 0x14296b690
// nvLoadSystemLibraryExA   nvsecureloadlibrary.c:382
namespace f4m_14296b6a0 {
typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadSystemLibraryExW_f(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadSystemLibraryExA_f(const char* name, uint32_t flags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFilePath)
        hResult = nvLoadSystemLibraryExW_f(unicodeFilePath, flags);
    imp_LocalFree((void*)unicodeFilePath);
    return hResult;
}
}   // namespace f4m_14296b6a0

// @f4 0x14296b700
// nvLoadLibraryFromTrustedLocationExW   nvsecureloadlibrary.c:394
namespace f4m_14296b710 {
struct HINSTANCE_14296b710;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) HINSTANCE_14296b710* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);

// Checks that the module name is a full path
int ContainsAbsolutePath_f(const wchar_t* pszFileName);
// Checks that the module lies in a trusted location
int IsTrustedLocation_f(const wchar_t* pszFileName);

// src: PC_PDB_2019 0x14296b710 (loads a module only from a full path in a trusted location)
extern "C" HINSTANCE_14296b710* __cdecl nvLoadLibraryFromTrustedLocationExW(const wchar_t* pszFileName, unsigned long dwFlags)
{
    SetLastError(0);

    if (!ContainsAbsolutePath_f(pszFileName))
    {
        SetLastError(0xa0);
        return 0;
    }

    if (!IsTrustedLocation_f(pszFileName))
    {
        SetLastError(0xa1);
        return 0;
    }

    return LoadLibraryExW(pszFileName, 0, dwFlags & 0xffffe0f7);
}
}   // namespace f4m_14296b710

// @f4 0x14296b780
// nvLoadLibraryFromTrustedLocationExA   nvsecureloadlibrary.c:417
namespace f4m_14296b790 {
typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadLibraryFromTrustedLocationExW_f(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadLibraryFromTrustedLocationExA_f(const char* name, uint32_t flags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFilePath)
        hResult = nvLoadLibraryFromTrustedLocationExW_f(unicodeFilePath, flags);
    imp_LocalFree((void*)unicodeFilePath);
    return hResult;
}
}   // namespace f4m_14296b790

// @f4 0x14296b7f0
// nvLoadSignedLibraryExW   nvsecureloadlibrary.c:429
namespace f4m_14296b800 {
struct HINSTANCE_14296b800;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) HINSTANCE_14296b800* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Resolves the module name to the LocalAlloc'd full path LoadLibraryEx would load
wchar_t* ResolveLibraryPath_f(const wchar_t* pszFileName, unsigned long dwFlags);
// Opens the file so it cannot be replaced while it is checked and loaded
void* LockFileForGenericReadAccess_f(const wchar_t* pszPath);
// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure_f(const wchar_t* pszFileName, unsigned long dwError);

// src: PC_PDB_2019 0x14296b800 (loads a module only when its file is signed, optionally by NVIDIA)
extern "C" HINSTANCE_14296b800* __cdecl nvLoadSignedLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags, int bRequireNvidiaSigner)
{
    wchar_t* pszWideFileName = 0;
    void* hLockedFile = (void*)-1;
    HINSTANCE_14296b800* hResult = 0;

    SetLastError(0);

    pszWideFileName = ResolveLibraryPath_f(pszFileName, dwFlags);
    if (pszWideFileName == 0)
    {
        if (GetLastError() != 0x20)
        {
            SetLastError(0x7e);
        }
    }
    else
    {
        hLockedFile = LockFileForGenericReadAccess_f(pszWideFileName);
        if (hLockedFile == (void*)-1)
        {
            LocalFree(pszWideFileName);
            SetLastError(0x20);
        }
        else
        {
            int ret;
            int nvSigned = 0;

            ret = nvVerifyFileSignatureW(pszWideFileName, bRequireNvidiaSigner ? &nvSigned : 0);
            if (ret && bRequireNvidiaSigner && !nvSigned)
            {
                SetLastError(0x80092009);
                ret = 0;
            }

            if (ret || OverrideSignatureVerificationFailure_f(pszWideFileName, GetLastError()))
            {
                hResult = LoadLibraryExW(pszWideFileName, 0, dwFlags & 0xffffe0f7);
            }

            LocalFree(pszWideFileName);

            if (hLockedFile != 0 && hLockedFile != (void*)-1)
            {
                unsigned long dwError = GetLastError();
                CloseHandle(hLockedFile);
                hLockedFile = (void*)-1;
                SetLastError(dwError);
            }
        }
    }

    return hResult;
}
}   // namespace f4m_14296b800

// @f4 0x14296b980
// nvLoadSignedLibraryExA   nvsecureloadlibrary.c:488
namespace f4m_14296b990 {
typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char*);
HMODULE __stdcall nvLoadSignedLibraryExW_f(const wchar_t*, uint32_t, int);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

HMODULE nvLoadSignedLibraryExA_f(const char* name, uint32_t flags, int signatureFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFileName)
        hResult = nvLoadSignedLibraryExW_f(unicodeFileName, flags, signatureFlags);
    LocalFree(const_cast<wchar_t*>(unicodeFileName));
    return hResult;
}
}   // namespace f4m_14296b990

// @f4 0x14296b9f0
// nvLoadLibraryExW   nvsecureloadlibrary.c:500
namespace f4m_14296ba00 {
struct HINSTANCE_14296ba00;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) HINSTANCE_14296ba00* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Resolves the module name to the LocalAlloc'd full path LoadLibraryEx would load
wchar_t* ResolveLibraryPath_f(const wchar_t* pszFileName, unsigned long dwFlags);
// Opens the file so it cannot be replaced while it is checked and loaded
void* LockFileForGenericReadAccess_f(const wchar_t* pszPath);
// Checks that the module lies in a trusted location
int IsTrustedLocation_f(const wchar_t* pszFileName);
// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure_f(const wchar_t* pszFileName, unsigned long dwError);

// src: PC_PDB_2019 0x14296ba00 (loads a module from a trusted location, or when its file is signed)
extern "C" HINSTANCE_14296ba00* __cdecl nvLoadLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags, int bRequireNvidiaSigner)
{
    wchar_t* pszWideFileName = 0;
    void* hLockedFile = (void*)-1;
    HINSTANCE_14296ba00* hLib = 0;

    SetLastError(0);

    pszWideFileName = ResolveLibraryPath_f(pszFileName, dwFlags);
    if (pszWideFileName == 0)
    {
        if (GetLastError() != 0x20)
        {
            SetLastError(0x7e);
        }
    }
    else
    {
        hLockedFile = LockFileForGenericReadAccess_f(pszWideFileName);
        if (hLockedFile == (void*)-1)
        {
            LocalFree(pszWideFileName);
            SetLastError(0x20);
        }
        else
        {
            if (!IsTrustedLocation_f(pszWideFileName))
            {
                int ret;
                int nvSigned = 0;

                ret = nvVerifyFileSignatureW(pszWideFileName, bRequireNvidiaSigner ? &nvSigned : 0);
                if (ret && bRequireNvidiaSigner && !nvSigned)
                {
                    SetLastError(0x80092009);
                    ret = 0;
                }

                if (!ret && !OverrideSignatureVerificationFailure_f(pszWideFileName, GetLastError()))
                {
                    LocalFree(pszWideFileName);

                    if (hLockedFile != 0 && hLockedFile != (void*)-1)
                    {
                        unsigned long dwError = GetLastError();
                        CloseHandle(hLockedFile);
                        hLockedFile = (void*)-1;
                        SetLastError(dwError);
                    }
                    return 0;
                }
            }

            hLib = LoadLibraryExW(pszWideFileName, 0, dwFlags);
            LocalFree(pszWideFileName);

            if (hLockedFile != 0 && hLockedFile != (void*)-1)
            {
                unsigned long dwError = GetLastError();
                CloseHandle(hLockedFile);
                hLockedFile = (void*)-1;
                SetLastError(dwError);
            }
        }
    }

    return hLib;
}
}   // namespace f4m_14296ba00

// @f4 0x14296bbd0
// nvLoadLibraryExA   nvsecureloadlibrary.c:565
namespace f4m_14296bbe0 {
struct HINSTANCE_14296bbe0;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern "C" HINSTANCE_14296bbe0* __cdecl nvLoadLibraryExW(const wchar_t* pszFileName, int bReserved, unsigned long dwFlags);

// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296bbe0 (ANSI form of nvLoadLibraryExW)
extern "C" HINSTANCE_14296bbe0* __cdecl nvLoadLibraryExA(const char* pszFileName, int bReserved, unsigned long dwFlags)
{
    HINSTANCE_14296bbe0* hResult = 0;
    wchar_t* pszWideFileName = 0;

    if (pszFileName == 0)
    {
        SetLastError(0x57);
        return 0;
    }

    pszWideFileName = CreateUnicodeStringFromAscii(pszFileName);
    if (pszWideFileName != 0)
    {
        hResult = nvLoadLibraryExW(pszWideFileName, bReserved, dwFlags);
    }

    LocalFree(pszWideFileName);
    return hResult;
}
}   // namespace f4m_14296bbe0

// @f4 0x14296bc60
// nvCreateProcessW   nvsecureloadlibrary.c:710
namespace f4m_14296bc70 {
struct SECURITY_ATTRIBUTES_14296bc70;
struct STARTUPINFOW_14296bc70;
struct PROCESS_INFORMATION_14296bc70;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) int __stdcall CreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bc70* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bc70* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296bc70* lpStartupInfo, PROCESS_INFORMATION_14296bc70* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

// src: PC_PDB_2019 0x14296bc70 (CreateProcessW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bc70* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bc70* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296bc70* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296bc70* lpProcessInformation)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters_f(lpApplicationName, lpCommandLine, dwSecureFlags))
    {
        return 0;
    }

    return CreateProcessW(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
}   // namespace f4m_14296bc70

// @f4 0x14296bd10
// ValidateCreateProcessParameters   nvsecureloadlibrary.c:607
namespace f4m_14296bd20 {
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t cb);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" wchar_t* __cdecl wcstok(wchar_t* psz, const wchar_t* pszDelimiters);   // the statically linked CRT copy

int StartsWithChar(const wchar_t* psz, wchar_t ch);
// Is the module name a full path?
int ContainsAbsolutePath_f(const wchar_t* pszFileName);
// Does the module lie in a trusted location?
int IsTrustedLocation_f(const wchar_t* pszFileName);
// Is the file signed (optionally by NVIDIA)?
int VerifySignature_f(const wchar_t* pszFileName, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc1c0[];   // L"\""
extern const wchar_t DAT_1438cc1c4[];   // L" "

// src: reasoned name (nvapi secure-load helpers: may the executable named by these process arguments be started?)
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags)
{
    wchar_t* cmdLine = 0;
    wchar_t* pszExecutable = 0;
    int ret = 0;
    unsigned long error = 0;
    size_t cbSize = 0;

    SetLastError(0);

    pszExecutable = (wchar_t*)lpApplicationName;
    if (lpApplicationName == 0)
    {
        if (lpCommandLine == 0)
        {
            SetLastError(0x57);
            return ret;
        }

        cbSize = (wcslen(lpCommandLine) + 1) * sizeof(wchar_t);
        cmdLine = (wchar_t*)LocalAlloc(0x40, cbSize);
        if (cmdLine == 0)
        {
            return ret;
        }

        memcpy(cmdLine, lpCommandLine, cbSize);
        if (StartsWithChar(cmdLine, 0x22))
        {
            pszExecutable = wcstok(cmdLine, DAT_1438cc1c0);
        }
        else
        {
            pszExecutable = wcstok(cmdLine, DAT_1438cc1c4);
        }
    }

    if (pszExecutable == 0)
    {
        LocalFree(cmdLine);
        SetLastError(0x57);
        return ret;
    }

    if (!ContainsAbsolutePath_f(pszExecutable))
    {
        LocalFree(cmdLine);
        SetLastError(0xa0);
        return ret;
    }

    if (IsTrustedLocation_f(pszExecutable))
    {
        LocalFree(cmdLine);
        return 1;
    }

    ret = VerifySignature_f(pszExecutable, dwSecureFlags);
    if (!ret)
    {
        error = GetLastError();
    }

    LocalFree(cmdLine);

    if (!ret)
    {
        SetLastError(error);
    }

    return ret;
}
}   // namespace f4m_14296bd20

// @f4 0x14296bef0
// VerifySignature   nvsecureloadlibrary.c:583
namespace f4m_14296bf00 {
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure_f(const wchar_t* pszFileName, unsigned long dwError);

// src: reasoned name (nvapi secure-load helpers: is the file signed, optionally by NVIDIA?)
int VerifySignature_f(const wchar_t* pszFileName, int bRequireNvidiaSigner)
{
    int ret;
    int nvSigned;

    nvSigned = 0;
    ret = 0;

    ret = nvVerifyFileSignatureW(pszFileName, bRequireNvidiaSigner ? &nvSigned : 0);
    if (ret && bRequireNvidiaSigner && !nvSigned)
    {
        SetLastError(0x80092009);
        ret = 0;
    }

    if (!ret && !OverrideSignatureVerificationFailure_f(pszFileName, GetLastError()))
    {
        return 0;
    }
    return 1;
}
}   // namespace f4m_14296bf00

// @f4 0x14296bfa0
// nvCreateProcessA   nvsecureloadlibrary.c:737
namespace f4m_14296bfb0 {
struct SECURITY_ATTRIBUTES_14296bfb0;
struct STARTUPINFOA_14296bfb0;
struct PROCESS_INFORMATION_14296bfb0;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bfb0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bfb0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296bfb0* lpStartupInfo, PROCESS_INFORMATION_14296bfb0* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296bfb0 (CreateProcessA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessA(const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bfb0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bfb0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296bfb0* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296bfb0* lpProcessInformation)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpApplicationName)
    {
        pszWideApplicationName = CreateUnicodeStringFromAscii(lpApplicationName);
    }
    if (lpCommandLine)
    {
        pszWideCommandLine = CreateUnicodeStringFromAscii(lpCommandLine);
    }

    if (!ValidateCreateProcessParameters_f(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    return CreateProcessA(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
}   // namespace f4m_14296bfb0

// @f4 0x14296c0d0
// nvCreateProcessAsUserW   nvsecureloadlibrary.c:783
namespace f4m_14296c0e0 {
struct HINSTANCE_14296c0e0;
struct SECURITY_ATTRIBUTES_14296c0e0;
struct STARTUPINFOW_14296c0e0;
struct PROCESS_INFORMATION_14296c0e0;

typedef int (__stdcall* CreateProcessAsUserW_14296c0e0)(void* hToken, const wchar_t* lpApplicationName,
    wchar_t* lpCommandLine, SECURITY_ATTRIBUTES_14296c0e0* lpProcessAttributes,
    SECURITY_ATTRIBUTES_14296c0e0* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const wchar_t* lpCurrentDirectory, STARTUPINFOW_14296c0e0* lpStartupInfo,
    PROCESS_INFORMATION_14296c0e0* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c0e0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c0e0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc1c8[];                       // L"advapi32.dll"
extern HINSTANCE_14296c0e0* DAT_146736088;                  // advapi32, loaded on first use
extern CreateProcessAsUserW_14296c0e0 DAT_1467360b8;        // its CreateProcessAsUserW

// src: PC_PDB_2019 0x14296c0e0 (CreateProcessAsUserW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserW(void* hToken, const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296c0e0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296c0e0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296c0e0* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296c0e0* lpProcessInformation)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters_f(lpApplicationName, lpCommandLine, dwSecureFlags))
    {
        return 0;
    }

    if (DAT_146736088 == 0)
    {
        DAT_146736088 = nvLoadSystemLibraryExW(DAT_1438cc1c8, 0);
        if (DAT_146736088 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360b8 == 0)
    {
        DAT_1467360b8 = (CreateProcessAsUserW_14296c0e0)GetProcAddress(DAT_146736088, "CreateProcessAsUserW");
        if (DAT_1467360b8 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360b8(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
}   // namespace f4m_14296c0e0

// @f4 0x14296c200
// nvCreateProcessAsUserA   nvsecureloadlibrary.c:829
namespace f4m_14296c210 {
struct HINSTANCE_14296c210;
struct SECURITY_ATTRIBUTES_14296c210;
struct STARTUPINFOA_14296c210;
struct PROCESS_INFORMATION_14296c210;

typedef int (__stdcall* CreateProcessAsUserA_14296c210)(void* hToken, const char* lpApplicationName,
    char* lpCommandLine, SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes,
    SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const char* lpCurrentDirectory, STARTUPINFOA_14296c210* lpStartupInfo,
    PROCESS_INFORMATION_14296c210* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c210* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c210* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t DAT_1438cc200[];                       // L"advapi32.dll"
extern HINSTANCE_14296c210* DAT_146736088;                  // advapi32, loaded on first use
extern CreateProcessAsUserA_14296c210 DAT_1467360c0;        // its CreateProcessAsUserA

// src: PC_PDB_2019 0x14296c210 (CreateProcessAsUserA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserA(void* hToken, const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes, SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296c210* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296c210* lpProcessInformation)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpApplicationName)
    {
        pszWideApplicationName = CreateUnicodeStringFromAscii(lpApplicationName);
    }
    if (lpCommandLine)
    {
        pszWideCommandLine = CreateUnicodeStringFromAscii(lpCommandLine);
    }

    if (!ValidateCreateProcessParameters_f(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (DAT_146736088 == 0)
    {
        DAT_146736088 = nvLoadSystemLibraryExW(DAT_1438cc200, 0);
        if (DAT_146736088 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360c0 == 0)
    {
        DAT_1467360c0 = (CreateProcessAsUserA_14296c210)GetProcAddress(DAT_146736088, "CreateProcessAsUserA");
        if (DAT_1467360c0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360c0(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
}   // namespace f4m_14296c210

// @f4 0x14296c3b0
// nvShellExecuteA   nvsecureloadlibrary.c:886
namespace f4m_14296c3c0 {
struct HINSTANCE_14296c3c0;
struct HWND_14296c3c0;

typedef HINSTANCE_14296c3c0* (__stdcall* ShellExecuteA_14296c3c0)(HWND_14296c3c0* hwnd, const char* lpOperation,
    const char* lpFile, const char* lpParameters, const char* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c3c0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c3c0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t DAT_1438cc238[];                    // L"shell32.dll"
extern HINSTANCE_14296c3c0* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteA_14296c3c0 DAT_1467360c8;            // its ShellExecuteA

// src: PC_PDB_2019 0x14296c3c0 (ShellExecuteA after the secure-load checks)
extern "C" HINSTANCE_14296c3c0* __cdecl nvShellExecuteA(HWND_14296c3c0* hwnd, const char* lpOperation, const char* lpFile,
    const char* lpParameters, const char* lpDirectory, int nShowCmd, unsigned long dwSecureFlags)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpFile)
    {
        pszWideApplicationName = CreateUnicodeStringFromAscii(lpFile);
    }
    if (lpParameters)
    {
        pszWideCommandLine = CreateUnicodeStringFromAscii(lpParameters);
    }

    if (!ValidateCreateProcessParameters_f(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc238, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360c8 == 0)
    {
        DAT_1467360c8 = (ShellExecuteA_14296c3c0)GetProcAddress(DAT_146736018, "ShellExecuteA");
        if (DAT_1467360c8 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360c8(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
}   // namespace f4m_14296c3c0

// @f4 0x14296c500
// nvShellExecuteW   nvsecureloadlibrary.c:943
namespace f4m_14296c510 {
struct HINSTANCE_14296c510;
struct HWND_14296c510;

typedef HINSTANCE_14296c510* (__stdcall* ShellExecuteW_14296c510)(HWND_14296c510* hwnd, const wchar_t* lpOperation,
    const wchar_t* lpFile, const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c510* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c510* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc260[];                    // L"shell32.dll"
extern HINSTANCE_14296c510* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteW_14296c510 DAT_1467360d0;            // its ShellExecuteW

// src: PC_PDB_2019 0x14296c510 (ShellExecuteW after the secure-load checks)
extern "C" HINSTANCE_14296c510* __cdecl nvShellExecuteW(HWND_14296c510* hwnd, const wchar_t* lpOperation, const wchar_t* lpFile,
    const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd, unsigned long dwSecureFlags)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters_f(lpFile, lpParameters, dwSecureFlags))
    {
        return 0;
    }

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc260, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360d0 == 0)
    {
        DAT_1467360d0 = (ShellExecuteW_14296c510)GetProcAddress(DAT_146736018, "ShellExecuteW");
        if (DAT_1467360d0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360d0(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
}   // namespace f4m_14296c510

// @f4 0x14296c5e0
// nvShellExecuteExA   nvsecureloadlibrary.c:977
namespace f4m_14296c5f0 {
typedef BOOL (WINAPI *ShellExecuteExAFn)(SHELLEXECUTEINFOA*);

extern HMODULE DAT_146736018;
extern ShellExecuteExAFn DAT_1467360d8;
extern const wchar_t DAT_1438cc288[];
extern const char DAT_1438cc2a0[];

extern "C" wchar_t* CreateUnicodeStringFromAscii(const char* text);
extern "C" BOOL ValidateCreateProcessParameters_f(const wchar_t* commandLine, const wchar_t* applicationName, uint32_t checkSignature);
extern "C" HMODULE nvLoadSystemLibraryExW_f(const wchar_t* libraryName, void* unused);

// src: PC_PDB_2019 0x14296c5f0
extern "C" BOOL nvShellExecuteExA(SHELLEXECUTEINFOA* pExecInfo, BOOL checkForNvidiaSignature)
{
    wchar_t* unicodeApplicationName = 0;
    wchar_t* unicodeCommandLine = 0;

    SetLastError(0);
    if (pExecInfo == 0)
    {
        SetLastError(0xa0);
        return FALSE;
    }

    if (pExecInfo->lpFile != 0)
        unicodeApplicationName = CreateUnicodeStringFromAscii(pExecInfo->lpFile);

    if (pExecInfo->lpParameters != 0)
        unicodeCommandLine = CreateUnicodeStringFromAscii(pExecInfo->lpParameters);

    if (!ValidateCreateProcessParameters_f(unicodeApplicationName, unicodeCommandLine, checkForNvidiaSignature))
    {
        LocalFree(unicodeApplicationName);
        LocalFree(unicodeCommandLine);
        return FALSE;
    }

    LocalFree(unicodeApplicationName);
    LocalFree(unicodeCommandLine);

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW_f(DAT_1438cc288, 0);
        if (DAT_146736018 == 0)
            return FALSE;
    }

    if (DAT_1467360d8 == 0)
    {
        DAT_1467360d8 = (ShellExecuteExAFn)GetProcAddress(DAT_146736018, DAT_1438cc2a0);
        if (DAT_1467360d8 == 0)
            return FALSE;
    }

    return DAT_1467360d8(pExecInfo);
}
}   // namespace f4m_14296c5f0

// @f4 0x14296c720
// nvShellExecuteExW   nvsecureloadlibrary.c:1034
namespace f4m_14296c730 {
struct HINSTANCE_14296c730;

struct SHELLEXECUTEINFOW_14296c730 {
    unsigned long cbSize;
    unsigned long fMask;
    void* hwnd;
    const wchar_t* lpVerb;
    const wchar_t* lpFile;          // 0x18
    const wchar_t* lpParameters;    // 0x20
};

typedef int (__stdcall* ShellExecuteExW_14296c730)(SHELLEXECUTEINFOW_14296c730* pExecInfo);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c730* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c730* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters_f(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc2b0[];                    // L"shell32.dll"
extern HINSTANCE_14296c730* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteExW_14296c730 DAT_1467360e0;          // its ShellExecuteExW

// src: PC_PDB_2019 0x14296c730 (ShellExecuteExW after the secure-load checks)
extern "C" int __cdecl nvShellExecuteExW(SHELLEXECUTEINFOW_14296c730* pExecInfo, unsigned long dwSecureFlags)
{
    SetLastError(0);

    if (pExecInfo == 0)
    {
        SetLastError(0xa0);
        return 0;
    }

    if (!ValidateCreateProcessParameters_f(pExecInfo->lpFile, pExecInfo->lpParameters, dwSecureFlags))
    {
        return 0;
    }

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc2b0, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360e0 == 0)
    {
        DAT_1467360e0 = (ShellExecuteExW_14296c730)GetProcAddress(DAT_146736018, "ShellExecuteExW");
        if (DAT_1467360e0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360e0(pExecInfo);
}
}   // namespace f4m_14296c730

// @f4 0x14296c7f0
// CreateSystemFilePath   nvsecureloadlibrary.c:1074
namespace f4m_14296c800 {
extern "C" __declspec(dllimport) unsigned int __stdcall GetSystemDirectoryW(wchar_t* lpBuffer, unsigned int uSize);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);

// src: reasoned name (nvapi secure-load helpers: LocalAlloc'd full path of a module in the system directory)
wchar_t* CreateSystemFilePath_f(const wchar_t* pszModuleName)
{
    unsigned int i;
    wchar_t* pszFullPath = 0;
    unsigned int cchSystemDir;

    if (pszModuleName)
    {
        cchSystemDir = GetSystemDirectoryW(pszFullPath, 0);
        pszFullPath = (wchar_t*)LocalAlloc(0x40, (cchSystemDir + 1 + wcslen(pszModuleName)) * sizeof(wchar_t));
        if (pszFullPath == 0)
        {
            return 0;
        }

        cchSystemDir = GetSystemDirectoryW(pszFullPath, cchSystemDir);
        if (pszFullPath[cchSystemDir - 1] != 0x5c)
        {
            pszFullPath[cchSystemDir] = 0x5c;
            cchSystemDir++;
        }

        for (i = 0; i < wcslen(pszModuleName); i++)
        {
            pszFullPath[cchSystemDir + i] = pszModuleName[i];
        }
    }

    return pszFullPath;
}
}   // namespace f4m_14296c800

// @f4 0x14296c9e0
// ContainsPathSeparator   nvsecureloadlibrary.c:1180
namespace f4m_14296c9f0 {
// src: reasoned name unknown; kept as the placeholder (true when a path contains a backslash or slash)
int ContainsPathSeparator_f(const wchar_t* pszPath)
{
    if (pszPath)
    {
        for (unsigned int i = 0; i < wcslen(pszPath); i++)
        {
            if (pszPath[i] == L'\\' || pszPath[i] == L'/')
                return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14296c9f0

// @f4 0x14296ca60
// ContainsAbsolutePath   nvsecureloadlibrary.c:1195
namespace f4m_14296ca70 {
extern "C" int __cdecl isalpha(int c);   // the statically linked CRT copy

// src: reasoned name (nvapi secure-load helpers: is the module name a full path?)
int ContainsAbsolutePath_f(const wchar_t* pszFileName)
{
    if (pszFileName == 0)
    {
        return 0;
    }

    if (pszFileName[0] == 0x5c || pszFileName[0] == 0x2f)
    {
        return 1;
    }

    if (isalpha(pszFileName[0]) && pszFileName[1] == 0x3a && (pszFileName[2] == 0x5c || pszFileName[2] == 0x2f))
    {
        return 1;
    }

    return 0;
}
}   // namespace f4m_14296ca70

// @f4 0x14296caf0
// StartsWithChar   nvsecureloadlibrary.c:1212
namespace f4m_14296cb00 {
// src: PC_PDB_2019 0x14296cb00
int StartsWithChar(const wchar_t* text, wchar_t character)
{
    if (text && *text == character)
        return 1;
    return 0;
}
}   // namespace f4m_14296cb00

// @f4 0x14296cb30
// LockFileForGenericReadAccess   nvsecureloadlibrary.c:1231
namespace f4m_14296cb40 {
struct SECURITY_ATTRIBUTES_14296cb40;

extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess,
    unsigned long dwShareMode, SECURITY_ATTRIBUTES_14296cb40* lpSecurityAttributes, unsigned long dwCreationDisposition,
    unsigned long dwFlagsAndAttributes, void* hTemplateFile);

// src: reasoned name unknown; kept as the placeholder (opens an existing file for shared reading)
void* LockFileForGenericReadAccess_f(const wchar_t* pszFileName)
{
    return CreateFileW(pszFileName, 0x80000000, 1, 0, 3, 0, 0);
}
}   // namespace f4m_14296cb40

// @f4 0x14296cb80
// IsTrustedLocation   nvsecureloadlibrary.c:1257
namespace f4m_14296cb90 {
struct OSVERSIONINFOEXW_14296cb90 {
    unsigned long dwOSVersionInfoSize;
    unsigned long dwMajorVersion;
    unsigned long dwMinorVersion;
    unsigned long dwBuildNumber;
    unsigned long dwPlatformId;
    wchar_t szCSDVersion[128];
    unsigned short wServicePackMajor;
    unsigned short wServicePackMinor;
    unsigned short wSuiteMask;
    unsigned char wProductType;
    unsigned char wReserved;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall VerSetConditionMask(unsigned __int64 ConditionMask, unsigned long TypeMask, unsigned char Condition);
extern "C" __declspec(dllimport) int __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW_14296cb90* lpVersionInformation, unsigned long dwTypeMask, unsigned __int64 dwlConditionMask);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFullPathNameW(const wchar_t* lpFileName, unsigned long nBufferLength, wchar_t* lpBuffer, wchar_t** lpFilePart);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" int __cdecl _wcsnicmp(const wchar_t* psz1, const wchar_t* psz2, size_t cch);   // the statically linked CRT copy

// The LocalAlloc'd path of a shell folder (by CSIDL), using the shell32 entry points cached in apCache
wchar_t* CreateSHFolderFilePath_f(int nFolder, void* apCache);

extern OSVERSIONINFOEXW_14296cb90 DAT_1467360f0;   // Windows 7 SP0, filled on first use
extern int DAT_1438cc308;                          // 1 when the system is older than Windows 7
extern void* DAT_1467360e8;                        // shell32 entry points for CreateSHFolderFilePath_f

// src: reasoned name (nvapi secure-load helpers: does the file lie under the Windows or Program Files folders?)
int IsTrustedLocation_f(const wchar_t* pszFileName)
{
    unsigned long cchFullPath = 0;
    unsigned long cchRet = 0;
    wchar_t* pszExpanded = 0;
    wchar_t* pszDir = 0;
    int bIsTrusted = 0;
    int rgFolders[3] = { 0x24, 0x26, 0x2a };
    int nFolders = 3;
    int i = 0;

    if (DAT_1467360f0.dwOSVersionInfoSize == 0)
    {
        unsigned __int64 dwlConditionMask = VerSetConditionMask(VerSetConditionMask(VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
        DAT_1467360f0.dwOSVersionInfoSize = sizeof(DAT_1467360f0);
        DAT_1467360f0.dwMajorVersion = 6;
        DAT_1467360f0.dwMinorVersion = 1;
        DAT_1467360f0.wServicePackMajor = 0;
        DAT_1438cc308 = VerifyVersionInfoW(&DAT_1467360f0, 0x23, dwlConditionMask) ? 0 : 1;
    }

    if (DAT_1438cc308)
    {
        return 1;
    }

    if (pszFileName == 0)
    {
        // nothing to check
    }
    else
    {
        cchFullPath = GetFullPathNameW(pszFileName, 0, 0, 0);
        if (cchFullPath == 0)
        {
            // the path cannot be resolved
        }
        else
        {
            pszExpanded = (wchar_t*)LocalAlloc(0x40, cchFullPath * sizeof(wchar_t));
            if (pszExpanded == 0)
            {
                // out of memory
            }
            else
            {
                cchRet = GetFullPathNameW(pszFileName, cchFullPath, pszExpanded, 0);
                if (cchFullPath <= cchRet)
                {
                    // the path changed between the two calls
                }
                else
                {
                    for (i = 0; i < nFolders; i++)
                    {
                        pszDir = CreateSHFolderFilePath_f(rgFolders[i], &DAT_1467360e8);
                        if (pszDir == 0)
                        {
                            break;
                        }

                        bIsTrusted = _wcsnicmp(pszExpanded, pszDir, wcslen(pszDir)) ? 0 : 1;
                        if (bIsTrusted)
                        {
                            break;
                        }

                        LocalFree(pszDir);
                        pszDir = 0;
                    }
                }
            }
        }
    }


    LocalFree(pszDir);
    LocalFree(pszExpanded);
    return bIsTrusted;
}
}   // namespace f4m_14296cb90

// @f4 0x14296cdf0
// CreateSHFolderFilePath   nvsecureloadlibrary.c:1113
namespace f4m_14296ce00 {
// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.


struct HINSTANCE__;
struct HWND__;

typedef long HRESULT;
typedef HRESULT (__stdcall* SHGetFolderPathWFunc)(HWND__* owner, int folder, void* token, unsigned long flags,
                                                  wchar_t* path);
typedef __int64 (__stdcall* FARPROC)();

extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int flags, unsigned __int64 bytes);

extern "C" HINSTANCE__* nvLoadSystemLibraryExW(const wchar_t* fileName, unsigned long dwFlags);
extern "C" HRESULT StringCchCopyW(unsigned short* pszDest, unsigned __int64 cchDest, const wchar_t* pszSrc);
extern "C" HRESULT StringCchCatW(unsigned short* pszDest, unsigned __int64 cchDest, const wchar_t* pszSrc);

extern HINSTANCE__* DAT_146736018;            // Shell32.dll, loaded once
extern SHGetFolderPathWFunc DAT_146736020;    // its SHGetFolderPathW, looked up once

// CreateSHFolderFilePath (src: PC_PDB_2019 0x14296ce00, function, parameter and local names): file-static in the
// original; the shared map does not name it, so it is defined under its placeholder with external linkage (RULING 27.1)
unsigned short* CreateSHFolderFilePath_f(int nFolderId, const wchar_t* szFilePath)
{
    unsigned short* pResult = 0;
    if (szFilePath != 0)
    {
        wchar_t szKnownFolderPath[261];
        HRESULT hGetFolderPathResult;
        memset(szKnownFolderPath, 0, sizeof(szKnownFolderPath));
        if (DAT_146736018 == 0)
        {
            DAT_146736018 = nvLoadSystemLibraryExW(L"Shell32.dll", 0);
            if (DAT_146736018 != 0)
                DAT_146736020 = (SHGetFolderPathWFunc)GetProcAddress(DAT_146736018, "SHGetFolderPathW");
        }
        if (DAT_146736020 == 0)
            return 0;
        // the folder's path (nFolderId is a CSIDL), then a backslash and the file path after it
        hGetFolderPathResult = DAT_146736020(0, nFolderId, 0, 0, szKnownFolderPath);
        if (hGetFolderPathResult == 0)
        {
            const unsigned __int64 pResultChars = wcslen(szKnownFolderPath) + wcslen(szFilePath) + 2;
            pResult = (unsigned short*)LocalAlloc(0x40, pResultChars * sizeof(wchar_t));
            if (pResult == 0)
                return 0;
            StringCchCopyW(pResult, pResultChars, szKnownFolderPath);
            StringCchCatW(pResult, pResultChars, L"\\");
            StringCchCatW(pResult, pResultChars, szFilePath);
        }
    }
    return pResult;
}
}   // namespace f4m_14296ce00

// @f4 0x14296cfa0
// StringValidateDestW   strsafe.h:8769
namespace f4m_14296cfb0 {
// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestW: checks a destination buffer size)
long StringValidateDestW_f(const wchar_t* pszDest, size_t cchDest, size_t cchMax)
{
    long hr = 0;

    if ((cchDest == 0) || (cchDest > cchMax))
    {
        hr = (long)0x80070057L;
    }

    return hr;
}
}   // namespace f4m_14296cfb0

// @f4 0x14296cff0
// StringValidateDestAndLengthW   strsafe.h:8791
namespace f4m_14296d000 {
// strsafe.h StringValidateDestW
long StringValidateDestW_f(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringLengthWorkerW
long StringLengthWorkerW_f(const wchar_t* psz, size_t cchMax, size_t* pcchLength);

// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestAndLengthW)
long StringValidateDestAndLengthW_f(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax)
{
    long hr;

    hr = StringValidateDestW_f(pszDest, cchDest, cchMax);

    if (hr >= 0)
    {
        hr = StringLengthWorkerW_f(pszDest, cchDest, pcchDestLength);
    }
    else
    {
        *pcchDestLength = 0;
    }

    return hr;
}
}   // namespace f4m_14296d000

// @f4 0x14296d060
// StringLengthWorkerW   strsafe.h:8585
namespace f4m_14296d070 {
// src: reasoned name: the Windows SDK strsafe.h worker StringLengthWorkerW, compiled into nvapi.lib
long StringLengthWorkerW_f(const wchar_t* psz, size_t cchMax, size_t* pcchLength)
{
    long hr = 0;
    size_t cchOriginalMax = cchMax;

    while (cchMax && (*psz != L'\0'))
    {
        psz++;
        cchMax--;
    }

    if (cchMax == 0)
    {
        // the string is longer than cchMax
        hr = (long)0x80070057;
    }

    if (pcchLength)
    {
        if (hr >= 0)
        {
            *pcchLength = cchOriginalMax - cchMax;
        }
        else
        {
            *pcchLength = 0;
        }
    }

    return hr;
}
}   // namespace f4m_14296d070

// @f4 0x14296d110
// StringCopyWorkerW   strsafe.h:8988
namespace f4m_14296d120 {
// src: reasoned name: the Windows SDK strsafe.h worker StringCopyWorkerW, compiled into nvapi.lib
long StringCopyWorkerW_f(wchar_t* pszDest, size_t cchDest, size_t* pcchNewDestLength, const wchar_t* pszSrc, size_t cchToCopy)
{
    long hr = 0;
    size_t cchNewDestLength = 0;

    while (cchDest && cchToCopy && (*pszSrc != L'\0'))
    {
        *pszDest++ = *pszSrc++;
        cchDest--;
        cchToCopy--;

        cchNewDestLength++;
    }

    if (cchDest == 0)
    {
        // we are going to truncate pszDest
        pszDest--;
        cchNewDestLength--;

        hr = (long)0x8007007a;
    }

    *pszDest = L'\0';

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }

    return hr;
}
}   // namespace f4m_14296d120

// @f4 0x14296d210
// ResolveLibraryPath   nvsecureloadlibrary.c:1397
namespace f4m_14296d220 {
struct HINSTANCE_14296d220;

typedef long (__stdcall* LdrLockLoaderLock_14296d220)(unsigned long Flags, unsigned long* Disposition, unsigned __int64* Cookie);
typedef long (__stdcall* LdrUnlockLoaderLock_14296d220)(unsigned long Flags, unsigned __int64 Cookie);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296d220* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) HINSTANCE_14296d220* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE_14296d220* hLibModule);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HINSTANCE_14296d220* hModule, wchar_t* lpFilename, unsigned long nSize);
extern "C" HINSTANCE_14296d220* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const wchar_t DAT_1438cc310[];                        // L"ntdll.dll"
extern HINSTANCE_14296d220* DAT_146736028;                   // ntdll, loaded on first use
extern LdrLockLoaderLock_14296d220 DAT_146736030;            // its LdrLockLoaderLock
extern LdrUnlockLoaderLock_14296d220 DAT_146736038;          // its LdrUnlockLoaderLock

// src: reasoned name (nvapi secure-load helpers: the LocalAlloc'd full path LoadLibraryEx would load for a module name)
wchar_t* ResolveLibraryPath_f(const wchar_t* pszFileName, unsigned long dwFlags)
{
    unsigned __int64 ulCookie = 0;
    HINSTANCE_14296d220* hModule = 0;
    wchar_t* pszPath = 0;
    long status;

    if (DAT_146736028 == 0)
    {
        DAT_146736028 = nvLoadSystemLibraryExW(DAT_1438cc310, 0);
        if (DAT_146736028 != 0)
        {
            DAT_146736030 = (LdrLockLoaderLock_14296d220)GetProcAddress(DAT_146736028, "LdrLockLoaderLock");
            DAT_146736038 = (LdrUnlockLoaderLock_14296d220)GetProcAddress(DAT_146736028, "LdrUnlockLoaderLock");
        }
    }

    if (DAT_146736030 == 0 || DAT_146736038 == 0)
    {
        return 0;
    }

    status = DAT_146736030(0, 0, &ulCookie);
    if (status == 0)
    {
        hModule = LoadLibraryExW(pszFileName, 0, dwFlags | 1);
        if (hModule != 0)
        {
            unsigned int cchMax = 0x1000;
            unsigned int cch = 0x80;

            while (pszPath == 0 && cch < cchMax)
            {
                unsigned int cchCopied;

                cch <<= 1;
                pszPath = (wchar_t*)LocalAlloc(0x40, cch * sizeof(wchar_t));
                if (pszPath == 0)
                {
                    break;
                }

                cchCopied = GetModuleFileNameW(hModule, pszPath, cch);
                if (cchCopied == cch || GetLastError() == 0x7a)
                {
                    SetLastError(0);
                    LocalFree(pszPath);
                    pszPath = 0;
                }
            }

            FreeLibrary(hModule);
        }

        status = DAT_146736038(0, ulCookie);
    }

    return pszPath;
}
}   // namespace f4m_14296d220

// @f4 0x14296d3d0
// nvVerifyFileSignatureW   nvsecureloadlibrary.c:1474
namespace f4m_14296d3e0 {
struct HINSTANCE_14296d3e0;

struct CRYPT_BLOB_14296d3e0 {
    unsigned long cbData;
    unsigned char* pbData;
};

struct CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 {
    char* pszObjId;
    CRYPT_BLOB_14296d3e0 Parameters;
};

struct CRYPT_BIT_BLOB_14296d3e0 {
    unsigned long cbData;
    unsigned char* pbData;
    unsigned long cUnusedBits;
};

struct CERT_PUBLIC_KEY_INFO_14296d3e0 {
    CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 Algorithm;
    CRYPT_BIT_BLOB_14296d3e0 PublicKey;
};

struct FILETIME_14296d3e0 {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct CERT_INFO_14296d3e0 {
    unsigned long dwVersion;
    CRYPT_BLOB_14296d3e0 SerialNumber;
    CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 SignatureAlgorithm;
    CRYPT_BLOB_14296d3e0 Issuer;
    FILETIME_14296d3e0 NotBefore;
    FILETIME_14296d3e0 NotAfter;
    CRYPT_BLOB_14296d3e0 Subject;
    CERT_PUBLIC_KEY_INFO_14296d3e0 SubjectPublicKeyInfo;
    CRYPT_BIT_BLOB_14296d3e0 IssuerUniqueId;
    CRYPT_BIT_BLOB_14296d3e0 SubjectUniqueId;
    unsigned long cExtension;
    void* rgExtension;
};

// The leading members of CMSG_SIGNER_INFO
struct CMSG_SIGNER_INFO_14296d3e0 {
    unsigned long dwVersion;
    CRYPT_BLOB_14296d3e0 Issuer;
    CRYPT_BLOB_14296d3e0 SerialNumber;
};

struct CERT_CONTEXT_14296d3e0;

typedef int (__stdcall* CryptMsgClose_14296d3e0)(void* hCryptMsg);
typedef int (__stdcall* CertCloseStore_14296d3e0)(void* hCertStore, unsigned long dwFlags);
typedef int (__stdcall* CertFreeCertificateContext_14296d3e0)(const CERT_CONTEXT_14296d3e0* pCertContext);
typedef const CERT_CONTEXT_14296d3e0* (__stdcall* CertFindCertificateInStore_14296d3e0)(void* hCertStore, unsigned long dwCertEncodingType,
    unsigned long dwFindFlags, unsigned long dwFindType, const void* pvFindPara, const CERT_CONTEXT_14296d3e0* pPrevCertContext);
typedef int (__stdcall* CryptMsgGetParam_14296d3e0)(void* hCryptMsg, unsigned long dwParamType, unsigned long dwIndex, void* pvData, unsigned long* pcbData);
typedef int (__stdcall* CryptQueryObject_14296d3e0)(unsigned long dwObjectType, const void* pvObject, unsigned long dwExpectedContentTypeFlags,
    unsigned long dwExpectedFormatTypeFlags, unsigned long dwFlags, unsigned long* pdwMsgAndCertEncodingType, unsigned long* pdwContentType,
    unsigned long* pdwFormatType, void** phCertStore, void** phMsg, const void** ppvContext);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296d3e0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296d3e0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

int FileExists(const wchar_t* pszFileName);
// Checks the signer certificate (uses CertGetNameStringA / CryptDecodeObject)
unsigned long IsPeNvidiaSigned(const CERT_CONTEXT_14296d3e0* pCertContext);
// Gets the timestamp counter-signer of a signer (LocalAlloc'd)
int GetTimeStampSignerInfo_f(CMSG_SIGNER_INFO_14296d3e0* pInfo, CMSG_SIGNER_INFO_14296d3e0** ppCounterSignerInfo);

extern const wchar_t DAT_1438cc358[];   // the crypt32 module name
extern HINSTANCE_14296d3e0* DAT_146736040;
extern CryptMsgClose_14296d3e0 DAT_146736048;
extern CertCloseStore_14296d3e0 DAT_146736050;
extern CertFreeCertificateContext_14296d3e0 DAT_146736058;
extern CertFindCertificateInStore_14296d3e0 DAT_146736060;
extern CryptMsgGetParam_14296d3e0 DAT_146736068;
extern CryptQueryObject_14296d3e0 DAT_146736070;
extern void* DAT_146736078;   // CertGetNameStringA
extern void* DAT_146736080;   // CryptDecodeObject

// src: PC_PDB_2019 0x14296d3e0 (verifies the Authenticode signature of a file and its timestamp signer)
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, unsigned long* pdwSignerResult)
{
    void* hFile = 0;
    void* hStore = 0;
    void* hCryptMsg = 0;
    CMSG_SIGNER_INFO_14296d3e0* pInfo = 0;
    const CERT_CONTEXT_14296d3e0* pCertContext = 0;
    CMSG_SIGNER_INFO_14296d3e0* pCountersignerInfo = 0;
    int bResult = 0;
    unsigned long dwCertEncoding;
    unsigned long dwContentType;
    unsigned long dwFormatType;
    unsigned long dwSignerInfo;
    CERT_INFO_14296d3e0 CertificateInfo;

    SetLastError(0);

    if (!FileExists(pszFileName))
    {
        SetLastError(0x7e);
    }
    else
    {
        if (DAT_146736040 == 0)
        {
            DAT_146736040 = nvLoadSystemLibraryExW(DAT_1438cc358, 0);
            if (DAT_146736040 != 0)
            {
                DAT_146736048 = (CryptMsgClose_14296d3e0)GetProcAddress(DAT_146736040, "CryptMsgClose");
                DAT_146736050 = (CertCloseStore_14296d3e0)GetProcAddress(DAT_146736040, "CertCloseStore");
                DAT_146736058 = (CertFreeCertificateContext_14296d3e0)GetProcAddress(DAT_146736040, "CertFreeCertificateContext");
                DAT_146736060 = (CertFindCertificateInStore_14296d3e0)GetProcAddress(DAT_146736040, "CertFindCertificateInStore");
                DAT_146736068 = (CryptMsgGetParam_14296d3e0)GetProcAddress(DAT_146736040, "CryptMsgGetParam");
                DAT_146736070 = (CryptQueryObject_14296d3e0)GetProcAddress(DAT_146736040, "CryptQueryObject");
                DAT_146736078 = GetProcAddress(DAT_146736040, "CertGetNameStringA");
                DAT_146736080 = GetProcAddress(DAT_146736040, "CryptDecodeObject");
            }
        }

        if (!DAT_146736048 || !DAT_146736050 || !DAT_146736058 || !DAT_146736060 ||
            !DAT_146736068 || !DAT_146736070 || !DAT_146736078 || !DAT_146736080)
        {
            return 0;
        }

        // The signed message embedded in the file
        bResult = DAT_146736070(1, pszFileName, 0x400, 2, 0, &dwCertEncoding, &dwContentType, &dwFormatType, &hStore, &hCryptMsg, 0);
        if (!bResult)
        {
            unsigned long dwLastError = GetLastError();
        }
        else
        {
            bResult = DAT_146736068(hCryptMsg, 6, 0, 0, &dwSignerInfo);
            if (!bResult)
            {
                unsigned long dwLastError = GetLastError();
            }
            else
            {
                pInfo = (CMSG_SIGNER_INFO_14296d3e0*)LocalAlloc(0x40, dwSignerInfo);
                if (!pInfo)
                {
                    unsigned long dwLastError = GetLastError();
                }
                else
                {
                    bResult = DAT_146736068(hCryptMsg, 6, 0, pInfo, &dwSignerInfo);
                    if (!bResult)
                    {
                        unsigned long dwLastError = GetLastError();
                    }
                    else
                    {
                        // The signer's certificate
                        CertificateInfo.Issuer = pInfo->Issuer;
                        CertificateInfo.SerialNumber = pInfo->SerialNumber;
                        pCertContext = DAT_146736060(hStore, 0x10001, 0, 0xb0000, &CertificateInfo, 0);
                        if (!pCertContext)
                        {
                            unsigned long dwLastError = GetLastError();
                        }
                        else
                        {
                            unsigned long dwSignerError;
                            if (pdwSignerResult && (*pdwSignerResult = IsPeNvidiaSigned(pCertContext), (dwSignerError = GetLastError()) != 0))
                            {
                                // the signer check failed
                            }
                            else if (!GetTimeStampSignerInfo_f(pInfo, &pCountersignerInfo))
                            {
                                // no timestamp signer
                            }
                            else
                            {
                                // The timestamp signer's certificate
                                CertificateInfo.Issuer = pCountersignerInfo->Issuer;
                                CertificateInfo.SerialNumber = pCountersignerInfo->SerialNumber;
                                pCertContext = DAT_146736060(hStore, 0x10001, 0, 0xb0000, &CertificateInfo, 0);
                                if (!pCertContext)
                                {
                                    unsigned long dwLastError = GetLastError();
                                }
                                else
                                {
                                    bResult = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    LocalFree(pInfo);
    LocalFree(pCountersignerInfo);

    if (pCertContext)
    {
        DAT_146736058(pCertContext);
    }

    if (hStore)
    {
        DAT_146736050(hStore, 0);
    }

    if (hCryptMsg)
    {
        DAT_146736048(hCryptMsg);
    }

    return bResult;
}
}   // namespace f4m_14296d3e0

// @f4 0x14296d940
// FileExists   nvsecureloadlibrary.c:1224
namespace f4m_14296d950 {
// src: PC_PDB_2019 0x14296d950
BOOL FileExists(const wchar_t* szFileName) {
    DWORD fileAttributes = GetFileAttributesW(szFileName);
    DWORD nonFileAttributes = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_DEVICE;
    return fileAttributes != INVALID_FILE_ATTRIBUTES && (fileAttributes & nonFileAttributes) == 0;
}
}   // namespace f4m_14296d950

// @f4 0x14296d9a0
// nvVerifyFileSignatureA   nvsecureloadlibrary.c:1638
namespace f4m_14296d9b0 {
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, void* pSignerInfo);

// Converts an ANSI string to a LocalAlloc'd wide string (null for a null input or on failure)
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296d9b0 (verifies a file's signature, ANSI name)
extern "C" int __cdecl nvVerifyFileSignatureA(const char* pszFileName, void* pSignerInfo)
{
    int bResult = 0;
    wchar_t* pszWideFileName = CreateUnicodeStringFromAscii(pszFileName);

    if (!pszFileName || pszWideFileName)
    {
        bResult = nvVerifyFileSignatureW(pszWideFileName, pSignerInfo);
    }

    LocalFree(pszWideFileName);
    return bResult;
}
}   // namespace f4m_14296d9b0

// @f4 0x14296da10
// nvReleaseSecureLoadLibraryResources   nvsecureloadlibrary.c:1654
namespace f4m_14296da20 {
struct HINSTANCE_14296da20;

extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE_14296da20* hLibModule);

// The system modules the secure-load wrappers load on first use, and the entry points cached from each
extern HINSTANCE_14296da20* DAT_146736018;   // shell32
extern void* DAT_146736020;
extern void* DAT_1467360c8;
extern void* DAT_1467360d0;
extern void* DAT_1467360d8;
extern void* DAT_1467360e0;
extern HINSTANCE_14296da20* DAT_146736028;
extern void* DAT_146736038;
extern void* DAT_146736030;
extern HINSTANCE_14296da20* DAT_146736088;   // advapi32
extern void* DAT_146736090;
extern void* DAT_146736098;
extern void* DAT_1467360a0;
extern void* DAT_1467360b8;
extern void* DAT_1467360c0;
extern HINSTANCE_14296da20* DAT_1467360a8;
extern void* DAT_1467360b0;
extern HINSTANCE_14296da20* DAT_146736040;
extern void* DAT_146736048;
extern void* DAT_146736050;
extern void* DAT_146736058;
extern void* DAT_146736060;
extern void* DAT_146736068;
extern void* DAT_146736070;
extern void* DAT_146736078;
extern void* DAT_146736080;

// src: PC_PDB_2019 0x14296da20 (frees the modules and cached entry points of the secure-load wrappers)
extern "C" void __cdecl nvReleaseSecureLoadLibraryResources()
{
    if (DAT_146736018 != 0)
    {
        DAT_146736020 = 0;
        DAT_1467360c8 = 0;
        DAT_1467360d0 = 0;
        DAT_1467360d8 = 0;
        DAT_1467360e0 = 0;
        FreeLibrary(DAT_146736018);
        DAT_146736018 = 0;
    }

    if (DAT_146736028 != 0)
    {
        DAT_146736038 = 0;
        DAT_146736030 = 0;
        FreeLibrary(DAT_146736028);
        DAT_146736028 = 0;
    }

    if (DAT_146736088 != 0)
    {
        DAT_146736090 = 0;
        DAT_146736098 = 0;
        DAT_1467360a0 = 0;
        DAT_1467360b8 = 0;
        DAT_1467360c0 = 0;
        FreeLibrary(DAT_146736088);
        DAT_146736088 = 0;
    }

    if (DAT_1467360a8 != 0)
    {
        DAT_1467360b0 = 0;
        FreeLibrary(DAT_1467360a8);
        DAT_1467360a8 = 0;
    }

    if (DAT_146736040 != 0)
    {
        DAT_146736048 = 0;
        DAT_146736050 = 0;
        DAT_146736058 = 0;
        DAT_146736060 = 0;
        DAT_146736068 = 0;
        DAT_146736070 = 0;
        DAT_146736078 = 0;
        DAT_146736080 = 0;
        FreeLibrary(DAT_146736040);
        DAT_146736040 = 0;
    }
}
}   // namespace f4m_14296da20

// @f4 0x14296de10
// GetTimeStampSignerInfo   nvsecureloadlibrary.c:1817
namespace f4m_14296de20 {
// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

// The Windows CryptoAPI structures this function reads (their public layout, x64)
struct _CRYPTOAPI_BLOB
{
    unsigned long cbData;
    unsigned char* pbData;
};

struct _CRYPT_ALGORITHM_IDENTIFIER
{
    char* pszObjId;
    _CRYPTOAPI_BLOB Parameters;
};

struct _CRYPT_ATTRIBUTE
{
    char* pszObjId;
    unsigned long cValue;
    _CRYPTOAPI_BLOB* rgValue;
};

struct _CRYPT_ATTRIBUTES
{
    unsigned long cAttr;
    _CRYPT_ATTRIBUTE* rgAttr;
};

struct _CMSG_SIGNER_INFO
{
    unsigned long dwVersion;
    _CRYPTOAPI_BLOB Issuer;
    _CRYPTOAPI_BLOB SerialNumber;
    _CRYPT_ALGORITHM_IDENTIFIER HashAlgorithm;
    _CRYPT_ALGORITHM_IDENTIFIER HashEncryptionAlgorithm;
    _CRYPTOAPI_BLOB EncryptedHash;
    _CRYPT_ATTRIBUTES AuthAttrs;
    _CRYPT_ATTRIBUTES UnauthAttrs;
};

typedef int (__stdcall* CryptDecodeObjectFunc)(unsigned long certEncodingType, const char* structType,
                                               const unsigned char* encoded, unsigned long encodedSize,
                                               unsigned long flags, void* structInfo, unsigned long* structInfoSize);

extern "C" __declspec(dllimport) int __stdcall lstrcmpA(const char* string1, const char* string2);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int flags, unsigned __int64 bytes);

extern CryptDecodeObjectFunc DAT_146736080;   // Crypt32's CryptDecodeObject, looked up by this unit

// GetTimeStampSignerInfo (src: PC_PDB_2019 0x14296de20, function, parameter and local names): file-static in the
// original; the shared map does not name it, so it is defined under its placeholder with external linkage (RULING 27.1)
int GetTimeStampSignerInfo_f(_CMSG_SIGNER_INFO* pSignerInfo, _CMSG_SIGNER_INFO** pCounterSignerInfo)
{
    int bResult;
    int bReturn = 0;
    unsigned long n;
    unsigned long dwSize;
    *pCounterSignerInfo = 0;
    // the counter-signature (the timestamp's signer) is the unauthenticated attribute szOID_RSA_counterSign; it is
    // decoded as a PKCS7_SIGNER_INFO (500) with X509_ASN_ENCODING | PKCS_7_ASN_ENCODING (0x10001)
    for (n = 0; n < pSignerInfo->UnauthAttrs.cAttr && !bReturn; n++)
    {
        if (lstrcmpA(pSignerInfo->UnauthAttrs.rgAttr[n].pszObjId, "1.2.840.113549.1.9.6") != 0)
            continue;
        bResult = DAT_146736080(0x10001, (const char*)500, pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].pbData,
                                pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].cbData, 0, 0, &dwSize);
        if (!bResult)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        *pCounterSignerInfo = (_CMSG_SIGNER_INFO*)LocalAlloc(0x40, dwSize);
        if (*pCounterSignerInfo == 0)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        bResult = DAT_146736080(0x10001, (const char*)500, pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].pbData,
                                pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].cbData, 0, *pCounterSignerInfo,
                                &dwSize);
        if (!bResult)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        bReturn = 1;
    }
    return bReturn;
}
}   // namespace f4m_14296de20

// @f4 0x14296dfe0
// OverrideSignatureVerificationFailure   nvsecureloadlibrary.c:1883
namespace f4m_14296dff0 {
struct HINSTANCE_14296dff0;
struct HKEY_14296dff0;

// The "0x00000000" + newline template the error code is written into
struct ErrorText_14296dff0 {
    wchar_t sz[12];
};

struct GUID_14296dff0 {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

typedef long (__stdcall* RegOpenKeyExW_14296dff0)(HKEY_14296dff0* hKey, const wchar_t* lpSubKey, unsigned long ulOptions, unsigned long samDesired,
    HKEY_14296dff0** phkResult);
typedef long (__stdcall* RegEnumValueW_14296dff0)(HKEY_14296dff0* hKey, unsigned long dwIndex, wchar_t* lpValueName, unsigned long* lpcchValueName,
    unsigned long* lpReserved, unsigned long* lpType, unsigned char* lpData, unsigned long* lpcbData);
typedef long (__stdcall* RegCloseKey_14296dff0)(HKEY_14296dff0* hKey);
typedef int (__stdcall* StringFromGUID2_14296dff0)(const GUID_14296dff0* rguid, wchar_t* lpsz, int cchMax);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* lpOutputString);
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296dff0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296dff0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const ErrorText_14296dff0 DAT_1438cc4e0;   // the error text template
extern int DAT_1438cc30c;   // 1 until the registry override has been looked up
extern int DAT_1438cc324;   // 1: break into an attached debugger when a signature check fails
extern int DAT_14673620c;   // the cached registry override
extern HINSTANCE_14296dff0* DAT_146736088;   // Advapi32.dll
extern RegOpenKeyExW_14296dff0 DAT_146736090;
extern RegEnumValueW_14296dff0 DAT_146736098;
extern RegCloseKey_14296dff0 DAT_1467360a0;
extern HINSTANCE_14296dff0* DAT_1467360a8;   // Ole32.dll
extern StringFromGUID2_14296dff0 DAT_1467360b0;

// src: reasoned name (nvapi secure-load helpers: reports a failed signature check; returns 1 when the registry overrides it)
int OverrideSignatureVerificationFailure_f(const wchar_t* pszFileName, unsigned long dwError)
{
    int bOverride = DAT_14673620c;
    ErrorText_14296dff0 szErr = DAT_1438cc4e0;
    int i;

    OutputDebugStringW(L"*** WARNING - PE SIGNATURE VERIFICATION FAILED !!!\n*** Filename: ");
    OutputDebugStringW(pszFileName);
    OutputDebugStringW(L"\n*** Error: ");

    for (i = 0; i < 8; i++)
    {
        szErr.sz[i + 2] = (wchar_t)((dwError >> ((7 - i) * 4)) & 0xf);
        szErr.sz[i + 2] += (szErr.sz[i + 2] < 10) ? 0x30 : 0x37;
    }

    OutputDebugStringW(szErr.sz);

    if (!bOverride && DAT_1438cc30c)
    {
        unsigned short rgViews[] = { 0x100, 0x200, 0 };   // KEY_WOW64_64KEY, KEY_WOW64_32KEY
        GUID_14296dff0 guid = { 0x41fcc608, 0x8496, 0x4def, { 0xb4, 0x3e, 0x7d, 0x9b, 0xd6, 0x75, 0xa6, 0xff } };
        wchar_t szGuid[39];

        DAT_1438cc30c = 0;

        if (DAT_146736088 == 0)
        {
            DAT_146736088 = nvLoadSystemLibraryExW(L"Advapi32.dll", 0);
            if (DAT_146736088 != 0)
            {
                DAT_146736090 = (RegOpenKeyExW_14296dff0)GetProcAddress(DAT_146736088, "RegOpenKeyExW");
                DAT_146736098 = (RegEnumValueW_14296dff0)GetProcAddress(DAT_146736088, "RegEnumValueW");
                DAT_1467360a0 = (RegCloseKey_14296dff0)GetProcAddress(DAT_146736088, "RegCloseKey");
            }
        }

        if (!DAT_146736090 || !DAT_146736098 || !DAT_1467360a0)
        {
            return 0;
        }

        if (DAT_1467360a8 == 0)
        {
            DAT_1467360a8 = nvLoadSystemLibraryExW(L"Ole32.dll", 0);
            if (DAT_1467360a8 != 0)
            {
                DAT_1467360b0 = (StringFromGUID2_14296dff0)GetProcAddress(DAT_1467360a8, "StringFromGUID2");
            }
        }

        if (!DAT_1467360b0)
        {
            return 0;
        }

        memset(szGuid, 0, sizeof(szGuid));
        if (DAT_1467360b0(&guid, szGuid, sizeof(szGuid) / sizeof(szGuid[0])) != sizeof(szGuid) / sizeof(szGuid[0]))
        {
            return 0;
        }

        for (i = 0; !bOverride && rgViews[i]; i++)
        {
            HKEY_14296dff0* hKey = 0;
            long lResult = DAT_146736090((HKEY_14296dff0*)(long long)(long)0x80000002, L"SOFTWARE\\NVIDIA Corporation\\Global", 0,
                                         rgViews[i] | 0x20019, &hKey);
            if (lResult == 0)
            {
                unsigned long dwIndex = 0;
                unsigned long fFound = 0;

                do
                {
                    unsigned long cchValueName = 0x80;
                    unsigned long dwSize = 4;
                    wchar_t szValue[128];
                    unsigned long dwValue;

                    memset(szValue, 0, sizeof(szValue));
                    lResult = DAT_146736098(hKey, dwIndex++, szValue, &cchValueName, 0, 0, (unsigned char*)&dwValue, &dwSize);
                    if (lResult == 0 && wcslen(szGuid) == cchValueName && wcscmp(szGuid, szValue) == 0)
                    {
                        fFound |= dwValue ? 1 : 0;
                    }
                } while (lResult != 0x103);   // ERROR_NO_MORE_ITEMS

                DAT_1467360a0(hKey);
                DAT_14673620c = fFound ? 1 : 0;
                bOverride = DAT_14673620c;
            }
        }
    }

    if (!bOverride && DAT_1438cc324 && IsDebuggerPresent())
    {
        __debugbreak();
    }

    if (bOverride || DAT_14673620c)
    {
        OutputDebugStringW(L"*** Signature override detected...\n");
        dwError = 0;
        SetLastError(dwError);
        return 1;
    }

    SetLastError(dwError);
    return 0;
}
}   // namespace f4m_14296dff0

// @f4 0x14296e560
// StringCchCopyW   strsafe.h:485
namespace f4m_14296e570 {
// strsafe.h StringValidateDestW
long StringValidateDestW_f(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringCopyWorkerW
long StringCopyWorkerW_f(wchar_t* pszDest, size_t cchDest, size_t* pcchNewDestLength, const wchar_t* pszSrc, size_t cchToCopy);

// src: PC_PDB_2019 0x14296e570 (strsafe.h: copies a string into a sized buffer)
extern "C" long __stdcall StringCchCopyW(wchar_t* pszDest, size_t cchDest, const wchar_t* pszSrc)
{
    long hr;

    hr = StringValidateDestW_f(pszDest, cchDest, 2147483647);

    if (hr >= 0)
    {
        hr = StringCopyWorkerW_f(pszDest, cchDest, 0, pszSrc, 2147483646);
    }

    return hr;
}
}   // namespace f4m_14296e570

// @f4 0x14296e5c0
// StringCchCatW   strsafe.h:2355
namespace f4m_14296e5d0 {
// strsafe.h StringValidateDestAndLengthW
long StringValidateDestAndLengthW_f(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax);
// strsafe.h StringCopyWorkerW
long StringCopyWorkerW_f(wchar_t* pszDest, size_t cchDest, size_t* pcchNewDestLength, const wchar_t* pszSrc, size_t cchToCopy);

// src: PC_PDB_2019 0x14296e5d0 (strsafe.h: appends a string to a sized buffer)
extern "C" long __stdcall StringCchCatW(wchar_t* pszDest, size_t cchDest, const wchar_t* pszSrc)
{
    long hr;
    size_t cchDestLength;

    hr = StringValidateDestAndLengthW_f(pszDest, cchDest, &cchDestLength, 2147483647);

    if (hr >= 0)
    {
        hr = StringCopyWorkerW_f(pszDest + cchDestLength, cchDest - cchDestLength, 0, pszSrc, 2147483647);
    }

    return hr;
}
}   // namespace f4m_14296e5d0
