#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c5cf50
// NiPSysEmitterCtlr::CreateClone   nipsysemitterctlr.cpp:875
namespace f4m_141c5cf60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;
class NiInterpolator;

class NiPSysModifierCtlr : public NiObject
{
protected:
    __declspec(nothrow) NiPSysModifierCtlr();

    unsigned char m_padding00_60[0x60 - 0x10];
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    __declspec(nothrow) NiPSysEmitterCtlr()
        : NiPSysModifierCtlr()
        , m_spEmitterActiveInterpolator(nullptr)
        , m_pkLastBirthRateInterpolator(nullptr)
        , m_fLastScaledTime(-FLT_MAX)
        , fFracParticle(0.0f)
        , m_bLastActive(false)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiPSysEmitterCtlr* clone, NiCloningProcess& kCloning);

    NiInterpolator* m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    volatile float m_fLastScaledTime;
    float fFracParticle;
    bool m_bLastActive;
};

// src: PC_PDB_2019 0x141c5cf60
NiObject* NiPSysEmitterCtlr::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysEmitterCtlr* clone = new NiPSysEmitterCtlr;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c5cf60
