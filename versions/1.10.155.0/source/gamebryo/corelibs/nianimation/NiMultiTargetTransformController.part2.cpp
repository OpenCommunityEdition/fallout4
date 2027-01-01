#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141c1c0d0
// NiMultiTargetTransformController::CreateClone   nimultitargettransformcontroller.cpp:276
namespace f4m_141c1c0e0 {
// src: PC_PDB_2019 0x141c1c0e0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, enumerators)
class NiCloningProcess;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GB_ANIMATION = 0x74
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the virtual destructor)
// src: PDB 1.10.155 (base, the protected constructor)
class NiInterpController : public NiObject
{
protected:
    NiInterpController();

    uint8_t unknown010[0x38];
};

class NiBlendTransformInterpolator;
class NiAVObject;

// src: PDB 1.10.155 (base, members, the constructor, CreateClone, CopyMembers and their parameters)
class NiMultiTargetTransformController : public NiInterpController
{
public:
    NiMultiTargetTransformController() : m_pkBlendInterps(0), m_ppkTargets(0), m_usNumInterps(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiMultiTargetTransformController* pkDest, NiCloningProcess& kCloning);

private:
    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

// A new controller with this one's members, made under the animation memory context.
NiObject* NiMultiTargetTransformController::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext memContext(MC_GB_ANIMATION, false, __FILE__, __LINE__);

    NiMultiTargetTransformController* pkObject = new NiMultiTargetTransformController;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}
}   // namespace f4m_141c1c0e0

// @f4 0x141c1c490
// NiMultiTargetTransformController::CreateObject   nimultitargettransformcontroller.cpp:318
namespace f4m_141c1c4a0 {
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
class NiMultiTargetTransformController : public NiInterpController {
public:
    NiMultiTargetTransformController() : field048(0), field050(0), field058(0) {}
    static NiObject* CreateObject();

    void* field048;  // src: reasoned (+0x48)
    void* field050;  // src: reasoned (+0x50)
    uint16_t field058;  // src: reasoned (+0x58)
    uint8_t unk05a;  // src: reasoned (not set by the constructor)
    uint8_t unk05b;  // src: reasoned (not set by the constructor)
    uint32_t unk05c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1c4a0
NiObject* NiMultiTargetTransformController::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiMultiTargetTransformController), 0, false);
    if (memory) {
        return new (memory) NiMultiTargetTransformController;
    }
    return 0;
}
}   // namespace f4m_141c1c4a0

// @f4 0x141c1c9f0
// NiMultiTargetTransformController::ClearInterpolators   nimultitargettransformcontroller.cpp:414
namespace f4m_141c1ca00 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);

class NiBlendTransformInterpolator {
    long m_uiRefCount;
    char interpolatorState[60];
public:
    NiBlendTransformInterpolator();
    virtual ~NiBlendTransformInterpolator();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};
extern void op_delete_array(void *apPtr);
inline void operator delete[](void *apPtr) { op_delete_array(apPtr); }
inline void *operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class NiInterpController {
    char controllerState[72];
};
class NiMultiTargetTransformController : public NiInterpController {
    NiBlendTransformInterpolator *m_pkBlendInterps;
    NiAVObject **m_ppkTargets;
    unsigned short m_usNumInterps;
public:
    void ClearInterpolators();
};

// src: PC_PDB_2019 0x141c1ca00
void NiMultiTargetTransformController::ClearInterpolators() {
    if (!m_usNumInterps || !m_pkBlendInterps)
        return;
    delete[] m_pkBlendInterps;
    m_pkBlendInterps = new NiBlendTransformInterpolator[m_usNumInterps];
    for (unsigned short us = 0; us < m_usNumInterps; ++us)
        m_pkBlendInterps[us].IncRefCount();
    memset(m_ppkTargets, 0, m_usNumInterps * sizeof(*m_ppkTargets));
}
}   // namespace f4m_141c1ca00

// @f4 0x141c1cf90
// NiMultiTargetTransformController::AllocateStorage   nimultitargettransformcontroller.cpp:162
namespace f4m_141c1cfa0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void*, uint32_t*);
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint32_t);
void NiBlendTransformInterpolator_ctor(void*);
void* NiMalloc(size_t);

struct BlendTransform
{
    uint64_t mVtable;
    long mRefCount;
    uint8_t padC[0x3C];

    BlendTransform()
    {
        NiBlendTransformInterpolator_ctor(this);
    }
    ~BlendTransform() {}

    static void* operator new[](size_t aSize)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, aSize, 0, 0);
    }
};

struct NiMultiTargetTransformController
{
    uint8_t pad0[0x48];
    BlendTransform* mTransforms;
    void** mTargets;
    uint16_t mCount;

    void AllocateStorage(uint16_t usCount);
};

// src: PC_PDB_2019 0x141c1cfa0
void NiMultiTargetTransformController::AllocateStorage(uint16_t usCount)
{
    mCount = usCount;
    if (usCount != 0)
    {
        mTransforms = new BlendTransform[usCount];
        for (uint16_t i = 0; i < usCount; ++i)
        {
            _InterlockedIncrement(&mTransforms[i].mRefCount);
        }
        size_t bytes = (size_t)usCount * 8;
        mTargets = (void**)NiMalloc(bytes);
        memset(mTargets, 0, bytes);
    }
}
}   // namespace f4m_141c1cfa0
