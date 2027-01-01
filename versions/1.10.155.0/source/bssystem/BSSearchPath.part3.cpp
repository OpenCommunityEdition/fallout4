#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67240
// BSSearchPath::GetNextSearchPath   bssearchpath.cpp:34
namespace f4m_141b67250 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

struct Lookup_141b67250 {
    void* unk00;          // 00
    int found;            // 08
    char name[0x104];     // 0c
};

// src: CRT import (strcpy_s); hands out the found name once; false when it was already taken. Name unknown.
bool BSSearchPath_GetNextSearchPath(Lookup_141b67250* lookup, char* destination)
{
    if (lookup->found != 0) {
        return false;
    }
    strcpy_s(destination, 0x104, lookup->name);
    ++lookup->found;
    return true;
}
}   // namespace f4m_141b67250

// @f4 0x141b67280
// BSSearchPath::Access   bssearchpath.cpp:64
namespace f4m_141b67290 {
class BSSearchPath;

bool BSSearchPath_Access(const BSSearchPath*)
{
    return true;
}
}   // namespace f4m_141b67290
