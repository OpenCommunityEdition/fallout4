#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c5c690
// BSPSysInheritVelocityModifier::CreateClone   bspsysinheritvelocitymodifier.cpp:96
namespace f4m_141c5c6a0 {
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
class NiPSysModifier : public NiObject {
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& process);
    unsigned char modifierState[32];
};
class NiAVObject;
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    BSPSysInheritVelocityModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    NiAVObject* pEmitter;
    NiPoint3 PreviousPosition;
    NiPoint3 CurrentVelocity;
    float fPreviousUpdateTime;
    float fChanceToInherit;
    float fVelocityMultiplier;
    float fVelocityVariation;
};
static_assert(sizeof(BSPSysInheritVelocityModifier)==96,"modifier layout");
// src: PC_PDB_2019 0x141c5c6a0
NiObject* BSPSysInheritVelocityModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    BSPSysInheritVelocityModifier* clone = new BSPSysInheritVelocityModifier;
    CopyMembers(clone, kCloning);
    clone->fChanceToInherit = fChanceToInherit;
    clone->fVelocityMultiplier = fVelocityMultiplier;
    clone->fVelocityVariation = fVelocityVariation;
    return clone;
}
}   // namespace f4m_141c5c6a0
