#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cfda10
// BSPSysSubTexModifier::CreateClone   bspsyssubtexmodifier.cpp:99
namespace f4m_141cfda20 {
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
    kSubTex = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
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

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSubTexModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSubTexModifier() {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};

// src: PC_PDB_2019 0x141cfda20
NiObject* BSPSysSubTexModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSubTexModifier* clone = new BSPSysSubTexModifier;
    NiPSysModifier::CopyMembers(clone, kCloning);
    clone->fStartFrame = fStartFrame;
    clone->fStartFrameFudge = fStartFrameFudge;
    clone->fEndFrame = fEndFrame;
    clone->fLoopStartFrame = fLoopStartFrame;
    clone->fLoopStartFrameFudge = fLoopStartFrameFudge;
    clone->fFrameCount = fFrameCount;
    clone->fFrameCountFudge = fFrameCountFudge;
    return clone;
}
}   // namespace f4m_141cfda20
