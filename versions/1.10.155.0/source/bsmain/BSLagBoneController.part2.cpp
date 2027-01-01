#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cfe840
// BSLagBoneController::CreateClone   bslagbonecontroller.cpp:47
namespace f4m_141cfe850 {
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
    kAnimationController = 0x74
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

class NiTimeController : public NiObject
{
private:
    char controllerState[56];
};

struct NiQuaternion
{
    float w, x, y, z;
};

class BSLagBoneController : public NiTimeController
{
public:
    __declspec(nothrow) BSLagBoneController();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLagBoneController* clone, NiCloningProcess& arCloneData);

private:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe850
NiObject* BSLagBoneController::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kAnimationController);
    BSLagBoneController* clone = new BSLagBoneController;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace f4m_141cfe850
