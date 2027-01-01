#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <cfloat>

// @f4 0x141c36aa0
// NiBSplineCompColorInterpolator::CreateClone   nibsplinecompcolorinterpolator.cpp:128
namespace f4m_141c36ab0 {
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

class NiBSplineData;
class NiBSplineBasisData;
class NiBSplineColorInterpolator : public NiObject {
public:
    NiBSplineColorInterpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplineColorInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator {
public:
    NiBSplineCompColorInterpolator() : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr) { 
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompColorInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompColorInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c36ab0
NiObject* NiBSplineCompColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompColorInterpolator* clone = new NiBSplineCompColorInterpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
}   // namespace f4m_141c36ab0
