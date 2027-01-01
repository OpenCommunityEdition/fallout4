
#include <stddef.h>

typedef unsigned int UINT;
typedef unsigned int DWORD;
typedef unsigned __int64 SIZE_T;
typedef int BOOL;
typedef char* LPSTR;

#define WINAPI __stdcall
#define FALSE 0
#define TRUE 1
#define LMEM_ZEROINIT 0x40
#define CERT_NAME_SIMPLE_DISPLAY_TYPE 4
#define CERT_NAME_ISSUER_FLAG 1

struct _CERT_CONTEXT;

__declspec(dllimport) DWORD GetLastError(void);
__declspec(dllimport) void* LocalAlloc(UINT uFlags, SIZE_T dwBytes);
__declspec(dllimport) void* LocalFree(void* hMem);
size_t strlen(const char* psz);
int strcmp(const char* s1, const char* s2);
int _stricmp(const char* s1, const char* s2);

// @f4 0x14296c920
// CreateUnicodeStringFromAscii   nvsecureloadlibrary.c:1163
// A wide copy of an ANSI string, null for a null input
wchar_t* CreateUnicodeStringFromAscii(const char* pszString)
{
    unsigned int i;
    wchar_t* pszWideString = 0;

    if (pszString)
    {
        pszWideString = (wchar_t*)LocalAlloc(0x40, (strlen(pszString) + 1) * sizeof(wchar_t));
        if (pszWideString)
        {
            for (i = 0; i < strlen(pszString); i++)
            {
                pszWideString[i] = pszString[i];
            }
        }
    }

    return pszWideString;
}

// @f4 0x14296dbb0
// IsPeNvidiaSigned   nvsecureloadlibrary.c:1710
// the error is read into a variable of its own block on every failed call (the trace that used it is
// compiled out), which is what gives each read its own stack slot.
#define TRACE_LAST_ERROR() { DWORD dwError = GetLastError(); }

extern DWORD (WINAPI *DAT_146736078)(const struct _CERT_CONTEXT* pCertContext, DWORD dwType, DWORD dwFlags, void* pvTypePara, LPSTR pszNameString, DWORD cchNameString);

BOOL IsPeNvidiaSigned(const struct _CERT_CONTEXT* pCertContext)
{
    LPSTR validIssuers[] = { "NVIDIA Subordinate CA", "VeriSign Class 3 Code Signing 2010 CA", NULL };
    LPSTR szName = NULL;
    BOOL bReturn = FALSE;
    DWORD i;
    DWORD dwData;

    dwData = DAT_146736078(pCertContext, CERT_NAME_SIMPLE_DISPLAY_TYPE, CERT_NAME_ISSUER_FLAG, NULL, NULL, 0);
    if (dwData == 0)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    szName = (LPSTR)LocalAlloc(LMEM_ZEROINIT, dwData);
    if (szName == NULL)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    if (DAT_146736078(pCertContext, CERT_NAME_SIMPLE_DISPLAY_TYPE, CERT_NAME_ISSUER_FLAG, NULL, szName, dwData) == 0)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    // the endless condition is spelled as a comparison of two constants, as the game tests it.
    for (i = 0; 0 != 1; i++)
    {
        if (validIssuers[i] == NULL)
            goto Cleanup;
        if (strcmp(szName, validIssuers[i]) == 0)
            break;
    }

    LocalFree(szName);
    szName = NULL;
    dwData = DAT_146736078(pCertContext, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0, NULL, NULL, 0);
    if (dwData == 0)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    szName = (LPSTR)LocalAlloc(LMEM_ZEROINIT, dwData);
    if (szName == NULL)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    if (DAT_146736078(pCertContext, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0, NULL, szName, dwData) == 0)
    {
        TRACE_LAST_ERROR();
        goto Cleanup;
    }

    bReturn = _stricmp(szName, "NVIDIA Corporation") ? FALSE : TRUE;

Cleanup:
    LocalFree(szName);
    return bReturn;
}
