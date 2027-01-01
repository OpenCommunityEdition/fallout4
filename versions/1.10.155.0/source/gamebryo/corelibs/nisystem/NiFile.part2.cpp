#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40650
// NiFile::CreateDirectoryRecursive   nifile.cpp:105
namespace f4m_141b40660 {
extern bool (*NiFile_ms_pfnDirExistsFunc)(const char*);
extern bool (*NiFile_ms_pfnCreateDirFunc)(const char*);
void NiPath_Standardize(char* path);
bool NiFile_CreateDirectoryRecursive(const char* path)
{
    if(NiFile_ms_pfnDirExistsFunc(path))return true;
    if(strlen(path)>0x104)return false;
    char buffer[0x104];
    strcpy_s(buffer,0x104,path);
    NiPath_Standardize(buffer);
    unsigned int start=0;
    if(buffer[1]==':')start=2;
    while(start<0x104 && (buffer[start]=='\\' || buffer[start]=='/'))++start;
    for(unsigned int i=start;i<0x104;++i)
    {
        char separator=buffer[i];
        if(separator=='/' || separator=='\\')
        {
            buffer[i]=0;
            if(!NiFile_ms_pfnDirExistsFunc(buffer))
                if(!NiFile_ms_pfnCreateDirFunc(buffer))return false;
            buffer[i]=separator;
        }
    }
    if(NiFile_ms_pfnDirExistsFunc(buffer) || NiFile_ms_pfnCreateDirFunc(buffer))return true;
    return false;
}
}   // namespace f4m_141b40660
