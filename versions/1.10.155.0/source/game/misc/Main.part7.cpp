#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140d40770
// `anonymous namespace'::ShaderError   main.cpp:2675
namespace f4m_140d40780 {
extern "C" void* TESObjectREFR_FindReferenceFor3D(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dest, size_t size, const char* src);

struct Obj_140d40780 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140d40780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void ShaderError_f(char* buffer, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    Obj_140d40780* obj = static_cast<Obj_140d40780*>(TESObjectREFR_FindReferenceFor3D(arg));
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(obj);
        if (s1 != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(obj);
            const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(obj);
            char local[0x100];
            BSsprintf(local, 0xff, "%s :: %s", s2, buffer);
            strcat_s(local, 0xff, buffer);
        }
        RefCounted_140d40780* rc = reinterpret_cast<RefCounted_140d40780*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rc);
        }
    }
}
}   // namespace f4m_140d40780

// @f4 0x140d40da0
// PositionPlayerJob::Run   main.cpp:3762
namespace f4m_140d40db0 {
// src: Windows SDK (winuser.h), declared by hand: the build has no SDK headers
struct HWND__;
typedef HWND__* HWND;

struct tagPOINT
{
    long x;
    long y;
};

struct tagMSG
{
    HWND hwnd;
    unsigned int message;
    unsigned __int64 wParam;
    __int64 lParam;
    unsigned long time;
    tagPOINT pt;
    unsigned long lPrivate;
};
typedef tagMSG MSG;

enum { PM_REMOVE = 0x0001 };

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(MSG* lpMsg, HWND hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const MSG* lpMsg);
extern "C" __declspec(dllimport) __int64 __stdcall DispatchMessageA(const MSG* lpMsg);

// src: PC_PDB_2019 (BSJobs::JobList, only the functions used here)
namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void (*apJob)(void*), void* apData, const char* apName);
        void Submit(JobList* apWaitFor, bool abHighPriority);
        bool TryWait();
    };
}

// src: PC_PDB_2019 (BSJobs::JobList::Reset; not bound in the shared symbol map yet)
void BSJobs_JobList_Reset(BSJobs::JobList* apList);

// the job list that positions the player
extern BSJobs::JobList PositionPlayerJob_JList;

// src: PC_PDB_2019 0x140d40db0 (Game/Misc/Main.cpp)
// Runs the player-positioning job and pumps the window messages until it is done; returns the job's result.
namespace PositionPlayerJob
{
    void JobFn(void* apData);
    bool Run();

    bool Run()
    {
        bool bResult = false;
        PositionPlayerJob_JList.AddJob(JobFn, &bResult, 0);
        PositionPlayerJob_JList.Submit(0, false);
        while (!PositionPlayerJob_JList.TryWait())
        {
            MSG kMsg;
            memset(&kMsg, 0, sizeof(kMsg));
            while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&kMsg);
                DispatchMessageA(&kMsg);
            }
        }
        BSJobs_JobList_Reset(&PositionPlayerJob_JList);
        return bResult;
    }
}
}   // namespace f4m_140d40db0
