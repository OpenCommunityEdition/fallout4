#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141c37690
// NiBSplineCompPoint3Interpolator::CreateClone   nibsplinecomppoint3interpolator.cpp:127
namespace f4m_141c376a0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiBSplineData;
class NiBSplineBasisData;
class NiBSplinePoint3Interpolator : public NiObject {
public:
    NiBSplinePoint3Interpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplinePoint3Interpolator* clone, NiCloningProcess& process);
    unsigned char baseState[64-sizeof(NiObject)];
};
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator {
public:
    NiBSplineCompPoint3Interpolator() : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr) { 
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompPoint3Interpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 72, "class layout");
// src: PC_PDB_2019 0x141c376a0
NiObject* NiBSplineCompPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompPoint3Interpolator* clone = new NiBSplineCompPoint3Interpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
}   // namespace f4m_141c376a0
