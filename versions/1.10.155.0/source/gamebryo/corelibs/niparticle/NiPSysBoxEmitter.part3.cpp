#include "f4_common.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141c6c980
// NiPSysBoxEmitter::CreateClone   nipsysboxemitter.cpp:63
namespace f4m_141c6c990 {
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
    void Deallocate(void* memory, bool aligned);
protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int { kParticle = 0x3e };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }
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
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class NiPSysVolumeEmitter : public NiObject
{
protected:
    __declspec(nothrow) NiPSysVolumeEmitter();

public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& kCloning);

protected:
    char emitterData[104];
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter() : m_fEmitterWidth(0.0f), m_fEmitterHeight(0.0f), m_fEmitterDepth(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6c990
NiObject* NiPSysBoxEmitter::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysBoxEmitter* clone = new NiPSysBoxEmitter;
    CopyMembers(clone, kCloning);
    clone->m_fEmitterWidth = m_fEmitterWidth;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    clone->m_fEmitterDepth = m_fEmitterDepth;
    return clone;
}
}   // namespace f4m_141c6c990
