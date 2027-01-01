#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141c1a770
// BSMultiTargetTreadTransfController::CreateObject   bsmultitargettreadtransfcontroller.cpp:66
namespace f4m_141c1a780 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiInterpController : public NiObject {
protected:
    // NiInterpController::NiInterpController  // src: PC_PDB_2019 0x141c1b820
    NiInterpController();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    BSMultiTargetTreadTransfController() : field048(0), field050(0), field058(0), field060(0) {}
    static NiObject* CreateObject();

    void* field048;  // src: reasoned (+0x48)
    uint16_t field050;  // src: reasoned (+0x50)
    uint8_t unk052;  // src: reasoned (not set by the constructor)
    uint8_t unk053;  // src: reasoned (not set by the constructor)
    uint32_t unk054;  // src: reasoned (not set by the constructor)
    void* field058;  // src: reasoned (+0x58)
    uint16_t field060;  // src: reasoned (+0x60)
    uint8_t unk062;  // src: reasoned (not set by the constructor)
    uint8_t unk063;  // src: reasoned (not set by the constructor)
    uint32_t unk064;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1a780
NiObject* BSMultiTargetTreadTransfController::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSMultiTargetTreadTransfController), 0, false);
    if (memory) {
        return new (memory) BSMultiTargetTreadTransfController;
    }
    return 0;
}
}   // namespace f4m_141c1a780

// @f4 0x141c1b230
// BSMultiTargetTreadTransfController::AllocateStorage   bsmultitargettreadtransfcontroller.cpp:139
namespace f4m_141c1b240 {
class MemoryManager {
public:
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* NiMalloc_f(unsigned __int64 stSizeInBytes);  // NiMalloc

static __forceinline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiMemObject {
public:
    static void* operator new(unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }
};
inline void* operator new[](unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};

class BSBlendTreadTransfInterpolator : public NiRefObject {
public:
    BSBlendTreadTransfInterpolator();
    char pad10[0x50 - 0x10];
};

class NiAVObject;
struct NiQuatTransform;

class NiInterpController {
public:
    virtual ~NiInterpController();
    char pad08[0x48 - 8];
};

class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    struct LinkAVObj : public NiMemObject {
        unsigned short usInterpIndex;
        NiAVObject* pTarget;
        NiQuatTransform* pTransforms;
        LinkAVObj() : usInterpIndex(0), pTarget(0), pTransforms(0) {}
    };

    BSBlendTreadTransfInterpolator* BlendInterpsA;
    unsigned short usNumInterps;
    LinkAVObj** pLinksA;
    unsigned short usNumLinks;

protected:
    void AllocateStorage(unsigned short usCount, unsigned short ausLinkCount);
};

// src: PC_PDB_2019 0x141c1b240
void BSMultiTargetTreadTransfController::AllocateStorage(unsigned short usCount, unsigned short ausLinkCount)
{
    usNumInterps = usCount;
    usNumLinks = ausLinkCount;
    if (usCount) {
        BlendInterpsA = new BSBlendTreadTransfInterpolator[usCount];
        for (unsigned short i = 0; i < usCount; ++i)
            BlendInterpsA[i].IncRefCount();
        pLinksA = static_cast<LinkAVObj**>(NiMalloc_f(sizeof(LinkAVObj*) * ausLinkCount));
        memset(pLinksA, 0, sizeof(LinkAVObj*) * ausLinkCount);
        for (unsigned short i = 0; i < ausLinkCount; ++i)
            pLinksA[i] = new LinkAVObj;
    }
}
}   // namespace f4m_141c1b240
