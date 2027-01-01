#pragma once
#include <windows.h>
#include <dbghelp.h>

namespace StackTrace {

struct STACKTRACE_MODULE {
    unsigned long SizeOfStruct;
    unsigned __int64 BaseOfImage;
    unsigned long ImageSize;
    unsigned long TimeDateStamp;
    unsigned long CheckSum;
    unsigned long NumSyms;
    SYM_TYPE SymType;
    char ModuleName[32];
    char ImageName[256];
    char LoadedImageName[256];
};

}  // namespace StackTrace
