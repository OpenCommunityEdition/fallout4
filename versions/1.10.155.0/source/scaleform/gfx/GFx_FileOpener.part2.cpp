#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422f01c0
// Scaleform::GFx::FileOpener::GetFileModifyTime   gfx_fileopener.cpp:34
namespace f4m_1422f01d0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    String(const char* data);
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

struct FileStat
{
    __int64 ModifyTime;
    __int64 AccessTime;
    __int64 FileSize;
};

class SysFile
{
public:
    static bool GetFileStat(FileStat* pfileStats, const String& path);
};

namespace GFx {

class FileOpenerBase
{
public:
    virtual ~FileOpenerBase();
    virtual void* OpenFile(const char* purl, int flags, int mode);
    virtual __int64 GetFileModifyTime(const char* purl) = 0;
};

class FileOpener : public FileOpenerBase
{
public:
    virtual __int64 GetFileModifyTime(const char* purl);
};

// src: PC_PDB_2019 0x1422f01d0
__int64 FileOpener::GetFileModifyTime(const char* purl)
{
    FileStat fileStat;
    if (SysFile::GetFileStat(&fileStat, purl))
    {
        return fileStat.ModifyTime;
    }
    return -1;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422f01d0

// @f4 0x1422f0240
// Scaleform::GFx::FileOpener::OpenFile   gfx_fileopener.cpp:28
namespace f4m_1422f0250 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* Alloc(unsigned __int64 size, void* pinfo); // +0x50
    virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    String(const char* pdata);
    ~String() {
        DataDesc* d = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        d->Release();
    }
};

class SysFile {
public:
    char pad00[0x18];

    void* operator new(unsigned __int64 size) {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
    }

    SysFile(const String& fileName, int flags, int mode);
};

class FileOpener_1422f0250 {
public:
    SysFile* OpenFile(const char* purl, int flags, int mode);
};

SysFile* FileOpener_1422f0250::OpenFile(const char* purl, int flags, int mode) {
    return new SysFile(purl, flags, mode);
}

}
}   // namespace f4m_1422f0250

// @f4 0x1422f0300
// Scaleform::GFx::FileOpener::OpenFileEx   gfx_fileopener.cpp:45
namespace f4m_1422f0310 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_Log_LogError(uint64_t, uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

int64_t * GFx_FileOpener_OpenFileEx(int64_t *argument1,uint64_t argument2,int64_t argument3,uint32_t argument4, uint32_t argument5)
{
  int value1;
  int64_t *value2;

  value2 = (int64_t *)((Callback4R)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument4), (uint64_t)(argument5));
  if (value2 != (int64_t *)0x0) {
    value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value2 + 0x40)))((uint64_t)(value2)));
    if (value1 == 0) {
      return value2;
    }
  }
  if (argument3 != 0) {
    Scaleform_Log_LogError((uint64_t)(argument3), (uint64_t)("Loader failed to open \'%s\'"), (uint64_t)(argument2));
  }
  if (value2 != (int64_t *)0x0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value2));
  }
  return (int64_t *)0x0;
}
}   // namespace f4m_1422f0310
