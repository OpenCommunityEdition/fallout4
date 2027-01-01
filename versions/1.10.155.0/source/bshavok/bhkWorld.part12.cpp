// @f4 0x141d6fe40
// bhkWorld::InitSystem   bhkworld.cpp:959
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class NiObject;

class NiStream {
public:
    static int RegisterLoader(const char* apName, NiObject* (*apCreate)());
};

NiObject* CreateNS_bhkNPCollisionObject_Create();
NiObject* CreateNS_bhkPhysicsSystem_Create();
NiObject* CreateNS_bhkRagdollSystem_Create();
NiObject* CreateNS_BSClothExtraData_Create();

int BSprintf(const char* apFormat, ...);

class hkMemoryRouter;

class hkMemorySystem {
public:
    enum FlagBits { FLAG_PERSISTENT = 1, FLAG_TEMPORARY = 2, FLAG_ALL = 3 };
    typedef hkFlags<FlagBits, int> Flags;

    struct FrameInfo {
        FrameInfo(int aiSolverBufferSize);
        int m_solverBufferSize;
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, Flags aFlags = FLAG_ALL);
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
};

void hkMemorySystem_replaceInstance(hkMemorySystem* apSystem);

class bhkMemorySystem : public hkMemorySystem {
public:
    bhkMemorySystem();
};

namespace hkBaseSystem {
    hkResult init(hkMemoryRouter* apRouter, void (*apErrorReport)(const char*, void*), void* apErrorReportObject);
}

class bhkThreadMemoryRouter {
public:
    static void SetMainInit();
};

namespace bhkVisualDebugger {
    void AddThread();
}

namespace bhkCollisionQuery {
    void InitSDM();
}

namespace BSConnectPoint {
    void RegisterLoaders();
}

class bhkCharacterController {
public:
    static void InitSDM();
};

class bhkMultithreadedSystem {
public:
    bhkMultithreadedSystem();
};

class bhkBipedOrientationController {
public:
    bhkBipedOrientationController();
};

class bhkCollisionFilter {
public:
    bhkCollisionFilter();
};

class hknpShapeCodec : public hkReferencedObject {
};

class hknpBSShapeCodec : public hknpShapeCodec {
public:
    hknpBSShapeCodec() : cType(3) {}
    virtual void Unk_10();

    uint8_t cType;
};

class hknpModifier {
public:
    virtual ~hknpModifier();
};

class hknpBackfaceCollisionModifier : public hknpModifier {
public:
    virtual void Unk_08();
};

template <int N>
class bhkBlockStreamAllocator : public hkReferencedObject {
public:
    bhkBlockStreamAllocator();

    char cData[0x28];
};

class hclBSClothParameterizedWindAction : public hkReferencedObject {
public:
    hclBSClothParameterizedWindAction(const hkVector4f& arDirection);
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void SetWeight(float afWeight);

    char cData[0x50];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return ((T*)Allocator::data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

extern const char DAT_142e3d8d8[21];   // "bhkNPCollisionObject"
extern const char DAT_142e3d8f0[21];   // "bhknpCollisionObject"
extern const char DAT_142e3d908[17];   // "bhkPhysicsSystem"
extern const char DAT_142e3d920[17];   // "bhkRagdollSystem"
extern const char DAT_142e3d938[17];   // "BSClothExtraData"
extern bool hkBaseSystemIsInitialized;
extern int iSolverBufferSizeSC;
extern hkMemorySystem* pmemSysS;
extern char memSysBuffAS[];
extern bhkMultithreadedSystem* DAT_1459db6b0;
extern char DAT_146543c80[];
extern bhkBipedOrientationController* DAT_1465434b0;
extern char DAT_146543c70[];
extern bhkCollisionFilter* DAT_1458e0ad8;
extern char DAT_1465434c0[];
extern hknpBSShapeCodec* DAT_1465434b8;
extern char DAT_146543ce0[];
extern hknpBackfaceCollisionModifier* DAT_1459d6e00;
extern char DAT_146543cd0[];
extern bhkBlockStreamAllocator<2048>* DAT_146542bf8;
extern bhkBlockStreamAllocator<2048>* DAT_146542bf0;
extern bhkCollisionFilter* bhkWorld_pFilter;
extern uint32_t bhkWorld_uiactionPoolSize;
extern BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator> bhkWorld_WindActionPoolA;
extern float DAT_143851fd0;
extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 (bhkWorld::InitSystem, BSHavok/bhkWorld.cpp)
class bhkWorld {
public:
    static void InitSystem();
};

void bhkWorld::InitSystem()
{
    MemoryContextScope scope(0x33);
    bool bInit = !hkBaseSystemIsInitialized;
    if (!bInit)
        return;

    _mm_setcsr(_mm_getcsr() | 0x8000);

    pmemSysS = new (memSysBuffAS) bhkMemorySystem();
    hkMemorySystem_replaceInstance(pmemSysS);

    hkMemorySystem::FrameInfo frameInfo(iSolverBufferSizeSC);
    hkMemoryRouter* pRouter = pmemSysS->mainInit(frameInfo, hkMemorySystem::FLAG_ALL);
    bhkThreadMemoryRouter::SetMainInit();
    hkBaseSystem::init(pRouter, (void (*)(const char*, void*))BSprintf, 0);
    bhkVisualDebugger::AddThread();

    NiStream::RegisterLoader(DAT_142e3d8d8, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(DAT_142e3d8f0, CreateNS_bhkNPCollisionObject_Create);
    NiStream::RegisterLoader(DAT_142e3d908, CreateNS_bhkPhysicsSystem_Create);
    NiStream::RegisterLoader(DAT_142e3d920, CreateNS_bhkRagdollSystem_Create);
    NiStream::RegisterLoader(DAT_142e3d938, CreateNS_BSClothExtraData_Create);

    if (!DAT_1459db6b0)
        DAT_1459db6b0 = new (DAT_146543c80) bhkMultithreadedSystem();
    if (!DAT_1465434b0)
        DAT_1465434b0 = new (DAT_146543c70) bhkBipedOrientationController();
    if (!DAT_1458e0ad8)
        DAT_1458e0ad8 = new (DAT_1465434c0) bhkCollisionFilter();

    bhkCharacterController::InitSDM();
    bhkCollisionQuery::InitSDM();
    BSConnectPoint::RegisterLoaders();

    if (!DAT_1465434b8)
        DAT_1465434b8 = new (DAT_146543ce0) hknpBSShapeCodec();
    if (!DAT_1459d6e00)
        DAT_1459d6e00 = new (DAT_146543cd0) hknpBackfaceCollisionModifier();

    DAT_146542bf8 = new bhkBlockStreamAllocator<2048>();
    DAT_146542bf0 = new bhkBlockStreamAllocator<2048>();

    bhkWorld_pFilter = DAT_1458e0ad8;
    if (pmemSysS && hkMemoryRouter::getInstancePtr())
        pmemSysS->Unk_70();

    bhkWorld_uiactionPoolSize = 10;
    bhkWorld_WindActionPoolA.SetSize(bhkWorld_uiactionPoolSize);

    float fStep = DAT_143851fd0 / (float)bhkWorld_uiactionPoolSize;
    for (uint32_t i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
        bhkWorld_WindActionPoolA[i].setAndDontIncrementRefCount(new hclBSClothParameterizedWindAction(DAT_143828470));
        bhkWorld_WindActionPoolA[i]->SetWeight((float)i * fStep);
    }
}
