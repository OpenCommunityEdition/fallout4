#include "f4_common.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141c62180
// NiPSysCylinderEmitter::CreateClone   nipsyscylinderemitter.cpp:68
namespace f4m_141c62190 {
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
class NiPSysVolumeEmitter : public NiObject {
protected:
    NiPSysVolumeEmitter();
public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& process);
    unsigned char volumeState[104];
};
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysCylinderEmitter() : m_fEmitterRadius(0), m_fEmitterHeight(0) {}
    virtual ~NiPSysCylinderEmitter();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};
static_assert(sizeof(NiPSysCylinderEmitter)==128,"emitter layout");
// src: PC_PDB_2019 0x141c62190
NiObject* NiPSysCylinderEmitter::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    NiPSysCylinderEmitter* clone = new NiPSysCylinderEmitter;
    CopyMembers(clone,kCloning);
    clone->m_fEmitterRadius = m_fEmitterRadius;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    return clone;
}
}   // namespace f4m_141c62190
