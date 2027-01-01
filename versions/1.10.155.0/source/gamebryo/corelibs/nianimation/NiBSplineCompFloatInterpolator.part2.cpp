#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141c370c0
// NiBSplineCompFloatInterpolator::CreateClone   nibsplinecompfloatinterpolator.cpp:125
namespace f4m_141c370d0 {
extern __declspec(thread) int32_t etMemContextS;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class MemoryManager
{
protected:
    static void __cdecl UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool aAligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class NiCloningProcess;
class NiBSplineData;
class NiBSplineBasisData;

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiBSplineFloatInterpolator : public NiObject
{
public:
    NiBSplineFloatInterpolator(NiBSplineData* pkData, unsigned int uiFloatCP, NiBSplineBasisData* pkBasisData);
    void CopyMembers(NiBSplineFloatInterpolator* pkDest, NiCloningProcess& kCloning);

    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    NiBSplineCompFloatInterpolator()
        : NiBSplineFloatInterpolator(0, 0xFFFF, 0)
    {
        for (unsigned int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBSplineCompFloatInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        NiBSplineFloatInterpolator::CopyMembers(pkDest, kCloning);
        pkDest->m_afCompScalars[0] = m_afCompScalars[0];
        pkDest->m_afCompScalars[1] = m_afCompScalars[1];
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c370d0
NiObject* NiBSplineCompFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AllocContext context;
    context.Enter(0x74);
    NiBSplineCompFloatInterpolator* pkClone = new NiBSplineCompFloatInterpolator();
    CopyMembers(pkClone, kCloning);
    context.Leave();
    return pkClone;
}
}   // namespace f4m_141c370d0

// @f4 0x141c37320
// NiBSplineCompFloatInterpolator::CreateObject   nibsplinecompfloatinterpolator.cpp:143
namespace f4m_141c37330 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned int etMemContextS;
class MemoryManager {
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980,&DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t size,unsigned int alignment,bool aligned);
protected:
    static void UpdateInitState(char*,unsigned int*);
};
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned int value) : saved(etMemContextS) { etMemContextS=value; }
    ~ScopedMemoryContext() { etMemContextS=saved; }
    unsigned int saved;
};
class NiObject { public: virtual ~NiObject(); uint64_t refCount; };
class NiInterpolator : public NiObject { public: float lastTime; };
class NiBSplineData;
class NiBSplineBasisData;
class NiBSplineInterpolator : public NiInterpolator {
public:
    float startTime,endTime;
    NiBSplineData* splineData;
    NiBSplineBasisData* basisData;
};
class NiBSplineFloatInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineFloatInterpolator(NiBSplineData*,unsigned int,NiBSplineBasisData*);
    float floatValue;
    unsigned int floatHandle;
};
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator {
public:
    NiBSplineCompFloatInterpolator() : NiBSplineFloatInterpolator(0,0xffff,0) {
        for (unsigned int i=0; i<2; ++i) m_afCompScalars[i]=FLT_MAX;
    }
    static NiObject* CreateObject();
    float m_afCompScalars[2];
};
// src: PC_PDB_2019 0x141c37330
NiObject* NiBSplineCompFloatInterpolator::CreateObject() {
    ScopedMemoryContext context(0x74);
    void* storage=MemoryManager::GetInstance()->Allocate(sizeof(NiBSplineCompFloatInterpolator),0,false);
    return storage ? new(storage) NiBSplineCompFloatInterpolator : 0;
}
}   // namespace f4m_141c37330
