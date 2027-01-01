#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c770b0
// NiPSysRadialFieldModifier::CreateClone   nipsysradialfieldmodifier.cpp:211
namespace f4m_141c770c0 {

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

class NiPSysFieldModifier : public NiObject {
protected:
    NiPSysFieldModifier();
public:
    void CopyMembers(NiPSysFieldModifier* clone, NiCloningProcess& process);
    unsigned char baseState[80-sizeof(NiObject)];
};
class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysRadialFieldModifier() { m_fRadialType = 0.0f; }
    virtual ~NiPSysRadialFieldModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fRadialType;
};
static_assert(sizeof(NiPSysRadialFieldModifier) == 88, "class layout");
// src: PC_PDB_2019 0x141c770c0
NiObject* NiPSysRadialFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysRadialFieldModifier* clone = new NiPSysRadialFieldModifier;
    CopyMembers(clone,kCloning);
    return clone;
}

}   // namespace f4m_141c770c0
