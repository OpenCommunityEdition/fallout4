#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>

// @f4 0x141bd1260
// NiFloatExtraData::CreateClone   nifloatextradata.cpp:25
namespace f4m_141bd1270 {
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

enum MEM_CONTEXT : int
{
    kExtraData = 0x3c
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

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class NiExtraData : public NiObject
{
public:
    __declspec(nothrow) NiExtraData();
    void CopyMembers(NiExtraData* clone, NiCloningProcess& kCloning);

private:
    char extraData[8];
};

class NiFloatExtraData : public NiExtraData
{
public:
    NiFloatExtraData() : m_fValue(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fValue;
};

// src: PC_PDB_2019 0x141bd1270
NiObject* NiFloatExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kExtraData);
    NiFloatExtraData* clone = new NiFloatExtraData;
    CopyMembers(clone, kCloning);
    clone->m_fValue = m_fValue;
    return clone;
}
}   // namespace f4m_141bd1270
