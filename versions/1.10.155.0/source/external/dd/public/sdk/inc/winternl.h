#pragma once
#include <windows.h>

struct _PEB;
struct _PEB_LDR_DATA;
struct _RTL_USER_PROCESS_PARAMETERS;

struct _UNICODE_STRING {
    unsigned short Length;  // 0x0
    unsigned short MaximumLength;  // 0x2
    unsigned short * Buffer;  // 0x8
};

struct _PEB_LDR_DATA {
    unsigned char Reserved1[8];  // 0x0
    void * Reserved2[3];  // 0x8
    _LIST_ENTRY InMemoryOrderModuleList;  // 0x20
};

struct _RTL_USER_PROCESS_PARAMETERS {
    unsigned char Reserved1[16];  // 0x0
    void * Reserved2[10];  // 0x10
    _UNICODE_STRING ImagePathName;  // 0x60
    _UNICODE_STRING CommandLine;  // 0x70
};

struct _PEB {
    unsigned char Reserved1[2];  // 0x0
    unsigned char BeingDebugged;  // 0x2
    unsigned char Reserved2[1];  // 0x3
    void * Reserved3[2];  // 0x8
    _PEB_LDR_DATA * Ldr;  // 0x18
    _RTL_USER_PROCESS_PARAMETERS * ProcessParameters;  // 0x20
    void * Reserved4[3];  // 0x28
    void * AtlThunkSListPtr;  // 0x40
    void * Reserved5;  // 0x48
    unsigned long Reserved6;  // 0x50
    void * Reserved7;  // 0x58
    unsigned long Reserved8;  // 0x60
    unsigned long AtlThunkSListPtr32;  // 0x64
    void * Reserved9[45];  // 0x68
    unsigned char Reserved10[96];  // 0x1d0
    void (*PostProcessInitRoutine)();  // 0x230
    unsigned char Reserved11[128];  // 0x238
    void * Reserved12[1];  // 0x2b8
    unsigned long SessionId;  // 0x2c0
};

struct _TEB {
    void * Reserved1[12];  // 0x0
    _PEB * ProcessEnvironmentBlock;  // 0x60
    void * Reserved2[399];  // 0x68
    unsigned char Reserved3[1952];  // 0xce0
    void * TlsSlots[64];  // 0x1480
    unsigned char Reserved4[8];  // 0x1680
    void * Reserved5[26];  // 0x1688
    void * ReservedForOle;  // 0x1758
    void * Reserved6[4];  // 0x1760
    void * TlsExpansionSlots;  // 0x1780
};
