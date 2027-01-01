#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <stddef.h>

// @f4 0x141b3fd60
// NiSearchPath::NiSearchPath   nisearchpath.cpp:26
namespace f4m_141b3fd70 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	volatile unsigned char uc;
	char pad0d[0x103];
	volatile unsigned char u110;
};
extern void* DAT_142e0f270[];

Object* NiSearchPath_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142e0f270;
	apThis->uc = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace f4m_141b3fd70

// @f4 0x141b3fd90
// NiSearchPath::~NiSearchPath   nisearchpath.cpp:33
namespace f4m_141b3fda0 {
// The destructor of NiSearchPath: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiSearchPath {
public:
    virtual ~NiSearchPath();
};

NiSearchPath::~NiSearchPath()
{
}
}   // namespace f4m_141b3fda0

// @f4 0x141b3fdb0
// NiSearchPath::SetFilePath   nisearchpath.cpp:38
namespace f4m_141b3fdc0 {
uint64_t NiPath_Standardize(uint64_t);

void NiSearchPath_SetFilePath(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
        if (!(value1 == 0)) {
            static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg1 + 0xc), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x103) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x103)));
            NiPath_Standardize(arg1 + 0xc);
            return;
        }
        *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 0;
    return;
}
}   // namespace f4m_141b3fdc0

// @f4 0x141b3fe00
// NiSearchPath::SetReferencePath   nisearchpath.cpp:51
namespace f4m_141b3fe10 {
extern int (__cdecl *imp_strcpy_s)(char* dst, uint64_t size, const char* src);

extern char DAT_142c4bb83;
void NiFilename_ctor(void*);
void NiFilename_GetFullPath(void*, void*, int);
void NiPath_Standardize(void*);

struct Object {
    uint8_t pad0[0x110];
    char path[0x104];
};

void NiSearchPath_SetReferencePath(Object* obj, const char* name)
{
    if (name != nullptr && *name != 0)
    {
        uint8_t buf[0x410];
        NiFilename_ctor(buf);
        imp_strcpy_s((char*)buf + 0x203, 0x100, &DAT_142c4bb83);
        imp_strcpy_s((char*)buf + 0x103, 0x100, &DAT_142c4bb83);
        NiFilename_GetFullPath(buf, obj->path, 0x104);
        NiPath_Standardize(obj->path);
    }
    else
    {
        obj->path[0] = 0;
    }
}
}   // namespace f4m_141b3fe10

// @f4 0x141b3fea0
// NiSearchPath::Reset   nisearchpath.cpp:68
namespace f4m_141b3feb0 {
// NiSearchPath_Reset: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141b3feb0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void NiSearchPath_Reset();
};

void Object_141b3feb0::NiSearchPath_Reset()
{
    value = 0;
}
}   // namespace f4m_141b3feb0

// @f4 0x141b3feb0
// NiSearchPath::GetNextSearchPath   nisearchpath.cpp:73
namespace f4m_141b3fec0 {
extern const char DAT_142c4bb83[];
extern char NiSearchPath_ms_acDefPath[];

// src: PDB 1.10.155
struct NiFilename
{
    char m_acDir[256];
    char m_acDrive[3];
    char m_acExt[256];
    char m_acFname[256];
    char m_acSubDir[256];
};

// src: PDB 1.10.155
struct NiSearchPath
{
    void* vftable;
    unsigned int m_uiNextPath;
    char m_acFilePath[260];
    char m_acReferencePath[260];
};

void NiFilename_ctor(NiFilename*, const char*);
void NiFilename_GetFullPath(NiFilename*, char*, unsigned int);
void NiPath_Standardize(char*);

// NiSearchPath::GetNextSearchPath  // src: PDB 1.10.155
bool NiSearchPath_GetNextSearchPath(NiSearchPath* pThis, char* pcPath, unsigned int uiStringLen)
{
    NiFilename kFullPath;
    NiFilename inputURL;

    NiFilename_ctor(&kFullPath, pThis->m_acFilePath);

    unsigned int n = pThis->m_uiNextPath;
    switch (n)
    {
    case 0:
        break;
    case 1:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, DAT_142c4bb83);
        break;
    case 2:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        NiFilename_ctor(&inputURL, pThis->m_acFilePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, inputURL.m_acDir);
        break;
    case 3:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, DAT_142c4bb83);
        break;
    case 4:
        if (NiSearchPath_ms_acDefPath[0] != 0)
        {
            strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
            strcpy_s(kFullPath.m_acDir, 0x100, NiSearchPath_ms_acDefPath);
            break;
        }
    default:
        return false;
    }

    NiFilename_GetFullPath(&kFullPath, pcPath, uiStringLen);
    NiPath_Standardize(pcPath);
    ++pThis->m_uiNextPath;
    return true;
}
}   // namespace f4m_141b3fec0

// @f4 0x141b40040
// NiSearchPath::`scalar deleting destructor'
namespace f4m_141b40050 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiSearchPath@@)
class NiSearchPath {
public:
    virtual ~NiSearchPath() {}
};

// src: RTTI (slot 0 of NiSearchPath's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSearchPath* object, unsigned int flags)
{
    object->NiSearchPath::~NiSearchPath();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b40050
