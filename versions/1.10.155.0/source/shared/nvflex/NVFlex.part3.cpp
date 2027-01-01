#include "f4_common.h"


// @f4 0x1402680b0
// NVFlex::BeginFrame   nvflex.cpp:524
namespace f4m_1402680c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long count, long* previous);

class hknpBSWorld;

extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern char NVFlex_critSec;
extern float DAT_142c67c3c;
extern float BSTimer_fGlobalTimeMultiplier;
extern float NVFlex_lastGlobalTimeMultiplier;
extern float NVFlex_frameDt;
extern bool NVFlex_smoothReset;
extern int DAT_1458e1248;

struct SolverSync_1402680c0
{
    char pad0[0x51];
    bool pending;       // 0x51
    char pad1[6];
    void* semaphore;    // 0x58
};
extern SolverSync_1402680c0* NVFlex_flexThread;

namespace NVFlex
{
    namespace timer { class CPU; }

    template <class T>
    class Timer
    {
    public:
        Timer(const char* name) throw();
        ~Timer() throw();
        char data[0x20];
    };

    const hknpBSWorld* getHavokWorld() throw();

    // src: PC_PDB_2019 0x1402680c0
    void BeginFrame(float dt)
    {
        if (DAT_1436de368 && !NVFlex_disabled)
        {
            EnterCriticalSection(&NVFlex_critSec);
            {
            Timer<timer::CPU> t("NVFlex::BeginFrame");
            if (dt > DAT_142c67c3c)
                dt = DAT_142c67c3c;
            NVFlex_frameDt = dt;
            NVFlex_smoothReset = true;
            if (NVFlex_lastGlobalTimeMultiplier == BSTimer_fGlobalTimeMultiplier)
                NVFlex_smoothReset = false;
            NVFlex_lastGlobalTimeMultiplier = BSTimer_fGlobalTimeMultiplier;
            if (DAT_1458e1248 && getHavokWorld())
            {
                ReleaseSemaphore(NVFlex_flexThread->semaphore, 1, 0);
                NVFlex_flexThread->pending = true;
            }
            }
            LeaveCriticalSection(&NVFlex_critSec);
        }
    }
}
}   // namespace f4m_1402680c0
