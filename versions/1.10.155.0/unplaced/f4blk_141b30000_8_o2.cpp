#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <string>


// 1.10.163: 0x141b38620
namespace f4m_141b38620 {
// src: PDB 1.10.155 (_termPadLibrary)

extern uint8_t DAT_145b65d40;
extern uint8_t DAT_145b65d42;
extern uint8_t DAT_145b65d43;
extern uint8_t DAT_145b65d44;
extern HANDLE DAT_145b65d48;
extern HANDLE DAT_145b65d50;
extern HANDLE DAT_145b66ca0[];
extern HANDLE DAT_145b66ce0[];
extern HANDLE DAT_145b66d40;
extern uint64_t DAT_145b67280;
extern uint64_t DAT_145b67288;

uint64_t FUN_141b35040();
void FUN_141b35350();
void FUN_141b35870();

bool TerminatePadLibrary_141b38620()
{
    if (DAT_145b65d40 == 1)
    {
        FUN_141b35350();
        DAT_145b65d43 = 0;
        DWORD exitCode = 0x103;
        if (DAT_145b65d48 != 0)
        {
            uint64_t start = FUN_141b35040();
            uint64_t now;
            do {
                GetExitCodeThread(DAT_145b65d48, &exitCode);
                Sleep(100);
                now = FUN_141b35040();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(DAT_145b65d48, 0);
            DAT_145b65d48 = 0;
        }
        DAT_145b65d42 = 0;

        HANDLE* thread = DAT_145b66ca0;
        HANDLE* end = DAT_145b66ce0;
        do
        {
            exitCode = 0x103;
            if (*thread != 0)
            {
                uint64_t start = FUN_141b35040();
                uint64_t now;
                do {
                    GetExitCodeThread(*thread, &exitCode);
                    Sleep(100);
                    now = FUN_141b35040();
                } while (exitCode == 0x103 && now - start < 5000000);
                if (exitCode == 0x103)
                    TerminateThread(*thread, 0);
                *thread = 0;
            }
            ++thread;
        } while ((int64_t)thread < (int64_t)end);

        DAT_145b65d44 = 0;
        ReleaseSemaphore(DAT_145b66d40, 1, 0);

        exitCode = 0x103;
        if (DAT_145b65d50 != 0)
        {
            uint64_t start = FUN_141b35040();
            uint64_t now;
            do {
                GetExitCodeThread(DAT_145b65d50, &exitCode);
                Sleep(100);
                now = FUN_141b35040();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(DAT_145b65d50, 0);
            DAT_145b65d50 = 0;
        }
        FUN_141b35870();
        DAT_145b65d40 = 0;
    }
    DAT_145b67288 = 0;
    DAT_145b67280 = 0;
    return true;
}
}   // namespace f4m_141b38620
