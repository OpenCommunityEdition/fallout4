#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <new>

// @f4 0x141cf9ca0
// BSMasterParticleSystem::CreateClone   bsmasterparticlesystem.cpp:434
namespace f4m_141cf9cb0 {
// src: PC_PDB_2019 0x141cf9cb0
extern __declspec(thread) int etMemContextS;
struct MemoryCategory{int old;MemoryCategory():old(etMemContextS){etMemContextS=0x3b;}~MemoryCategory(){etMemContextS=old;}};
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
inline void*operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,16,true);}
class NiCloningProcess;
class NiObject{public:virtual void slot0();unsigned references;unsigned unk0c;void NiNode_CopyMembers(NiObject*,NiCloningProcess&);};
class BSMasterParticleSystem:public NiObject{public:
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    unsigned short usActiveEmitterObjCount,usMaxEmitterObj,usMaxParticlesPerFrame;bool bDestroyWhenNotInUse;
    BSMasterParticleSystem();virtual NiObject*CreateClone(NiCloningProcess&);
};
NiObject*BSMasterParticleSystem::CreateClone(NiCloningProcess&kCloning){MemoryCategory category;BSMasterParticleSystem*result=new BSMasterParticleSystem;NiNode_CopyMembers(result,kCloning);result->usMaxEmitterObj=usMaxEmitterObj;return result;}
}   // namespace f4m_141cf9cb0

// @f4 0x141cf9fd0
// BSMasterParticleSystem::CreateObject   bsmasterparticlesystem.cpp:451
namespace f4m_141cf9fe0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSMasterParticleSystem : public NiObject {
public:
    // BSMasterParticleSystem::BSMasterParticleSystem  // src: modding community (Buffout 4 PDB)
    BSMasterParticleSystem* BSMasterParticleSystem_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSMasterParticleSystem::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x180, 0x10, true);  // sizeof(BSMasterParticleSystem)
    if (memory) {
        return static_cast<BSMasterParticleSystem*>(memory)->BSMasterParticleSystem_ctor();
    }
    return 0;
}
}   // namespace f4m_141cf9fe0

// @f4 0x141cfa170
// BSMasterParticleSystem::UpdateDownwardPass   bsmasterparticlesystem.cpp:360
namespace f4m_141cfa180 {
class NiCamera;
class NiAVObject;
class NiParticles;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
};

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The condition the emitter list is pruned with.
struct EmitterObjectExpired {
};

void BSTArray_ConditionalRemove(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, const EmitterObjectExpired& arCondition,
                   bool abPreserveOrder);

template <class T>
inline T NiMin(T a, T b) {
    return a < b ? a : b;
}

class BSMasterParticleSystem : public NiNode {
public:
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

protected:
    bool ChildHasActiveParticles() const;

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;
    BSTArray<NiParticles*, BSTArrayHeapAllocator> ChildParticles;
    unsigned int uiIndex;
    float fMasterPSysTime;
    unsigned short usActiveEmitterObjCount;
    unsigned short usMaxEmitterObj;
    unsigned short usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

// src: PC_PDB_2019 0x141cfa180
void BSMasterParticleSystem::UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags) {
    MemoryContextScope kContext(62);
    EmitterObjectExpired kCondition;
    BSTArray_ConditionalRemove(&lEmitterObjList, kCondition, true);

    usActiveEmitterObjCount = NiMin<unsigned short>(static_cast<unsigned short>(lEmitterObjList.GetSize()), usMaxEmitterObj);

    if (usActiveEmitterObjCount || ChildHasActiveParticles()) {
        fMasterPSysTime += UpdateData.fTime;
        float fSavedTime = UpdateData.fTime;
        UpdateData.fTime = fMasterPSysTime;
        NiNode::UpdateDownwardPass(UpdateData, uFlags);
        UpdateData.fTime = fSavedTime;
    }
}
}   // namespace f4m_141cfa180
