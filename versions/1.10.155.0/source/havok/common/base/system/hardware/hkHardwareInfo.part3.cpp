#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x141891a00
// hkHardwareInfo::calcNumHardwareThreads   hkhardwareinfo.cpp:164
namespace f4m_141891a10 {
// Windows system info types (the kit has no windows.h)
struct _SYSTEM_INFO
{
    unsigned long dwOemId;
    unsigned long dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned long dwNumberOfProcessors;
    unsigned long dwProcessorType;
    unsigned long dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};

enum _LOGICAL_PROCESSOR_RELATIONSHIP
{
    RelationProcessorCore,
    RelationNumaNode,
    RelationCache,
    RelationProcessorPackage,
    RelationGroup,
    RelationAll = 0xffff
};

enum _PROCESSOR_CACHE_TYPE
{
    CacheUnified,
    CacheInstruction,
    CacheData,
    CacheTrace
};

struct _CACHE_DESCRIPTOR
{
    unsigned char Level;
    unsigned char Associativity;
    unsigned short LineSize;
    unsigned long Size;
    _PROCESSOR_CACHE_TYPE Type;
};

struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION
{
    unsigned __int64 ProcessorMask;
    _LOGICAL_PROCESSOR_RELATIONSHIP Relationship;
    union
    {
        struct
        {
            unsigned char Flags;
        } ProcessorCore;
        struct
        {
            unsigned long NodeNumber;
        } NumaNode;
        _CACHE_DESCRIPTOR Cache;
        unsigned __int64 Reserved[2];
    };
};

struct HINSTANCE__;
typedef int (__stdcall* FARPROC)();
typedef int (__stdcall* GetLogicalProcessorInformationFunc)(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION* buffer, unsigned long* returnedLength);

extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(_SYSTEM_INFO* systemInfo);
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryA(const char* fileName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

// Havok 2014.1 hkHardwareInfo.h
class hkHardwareInfo
{
public:
    static int calcNumHardwareThreads();
};

// src: PC_PDB_2019 0x141891a10
int hkHardwareInfo::calcNumHardwareThreads()
{
    _SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    int numThreads = (int)sysInfo.dwNumberOfProcessors < 12 ? (int)sysInfo.dwNumberOfProcessors : 12;

    HINSTANCE__* kernel = LoadLibraryA("kernel32.dll");
    if (kernel)
    {
        GetLogicalProcessorInformationFunc getInfo = (GetLogicalProcessorInformationFunc)GetProcAddress(kernel, "GetLogicalProcessorInformation");
        if (getInfo)
        {
            _SYSTEM_LOGICAL_PROCESSOR_INFORMATION buffer[128];
            unsigned long length = 0;
            getInfo(0, &length);
            if (length <= sizeof(buffer))
            {
                getInfo(buffer, &length);
                numThreads = 0;
                _SYSTEM_LOGICAL_PROCESSOR_INFORMATION* info = buffer;
                for (unsigned long offset = 0; offset < length; offset += sizeof(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION))
                {
                    if (info->Relationship == RelationProcessorCore)
                    {
                        numThreads++;
                    }
                    info++;
                }
            }
        }
        FreeLibrary(kernel);
    }
    return numThreads;
}
}   // namespace f4m_141891a10

// @f4 0x141891af0
// hkHardwareInfocreate   hkhardwareinfo.cpp:37
namespace f4m_141891b00 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Provider1b00_141891b00 {
    virtual void unk00();
    virtual void* unk08(uint32_t index);
};

struct ThreadData1b00_141891b00 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Provider1b00_141891b00* provider;
};

void* hkHardwareInfo_ctor(void* value);

void* hkHardwareInfocreate_f()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadData1b00_141891b00* threadData = (ThreadData1b00_141891b00*)((uint8_t*)tls + 0x58);
    Provider1b00_141891b00* provider = *(Provider1b00_141891b00**)threadData;
    void* result = provider->unk08(0x18);
    if (result != 0)
        return hkHardwareInfo_ctor(result);
    return 0;
}
}   // namespace f4m_141891b00

// @f4 0x141891b30
// __get_cpuid   hkhardwareinfo.cpp:43
namespace f4m_141891b40 {
int get_cpuid(int leaf, unsigned int* eaxOut, unsigned int* ebxOut, unsigned int* ecxOut, unsigned int* edxOut)
{
    int cpuInfo[4];
    memset(cpuInfo, 0, sizeof(cpuInfo));
    __cpuid(cpuInfo, leaf);
    *eaxOut = cpuInfo[0];
    *ebxOut = cpuInfo[1];
    *ecxOut = cpuInfo[2];
    *edxOut = cpuInfo[3];
    return cpuInfo[0];
}
}   // namespace f4m_141891b40

// @f4 0x142ae2180
// `dynamic initializer for 'hkSingletonRegisterhkHardwareInfo''   hkhardwareinfo.cpp:37
namespace f4m_142ae2190 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143831bc0;
    extern float hkSingletonRegisterhkHardwareInfo_f;
}

void init_hkSingletonRegisterhkHardwareInfo() {
    void* temp = hkSingletonInitList_f;
    DAT_143831bc0 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkHardwareInfo_f;
}
}   // namespace f4m_142ae2190
