#include "f4_common.h"


// @f4 0x141c7bd30
// NiPSysVortexFieldModifier::CreateObject   nipsysvortexfieldmodifier.cpp:238
namespace f4m_141c7bd40 {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_X
extern const NiPoint3 NiPoint3_ZERO;

class NiMemObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);
};

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiPSysFieldModifier : public NiObject
{
protected:
    NiPSysFieldModifier();

    char pad10[0x40];
};

class NiPSysVortexFieldModifier : public NiPSysFieldModifier
{
public:
    static NiObject* CreateObject();

protected:
    NiPSysVortexFieldModifier() : m_kDirection(NiPoint3_ZERO) {}

    NiPoint3 m_kDirection;
};

// Sets the thread's memory context for its lifetime.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x141c7bd40
NiObject* NiPSysVortexFieldModifier::CreateObject()
{
    MemoryContextScope kContext(0x3e);
    return new NiPSysVortexFieldModifier;
}
}   // namespace f4m_141c7bd40
