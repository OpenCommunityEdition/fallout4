#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140715260
// BGSProcedureWanderExecState::Init   bgsprocedurewander.cpp:531
namespace f4m_140715270 {
extern float AITimer_fTimer;

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t refCount;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->handleRef.refCount));
        }
    }

    ~NiPointer() {
        T* obj = m_pObject;
        if (obj) {
            BSHandleRefObject* ref = &obj->handleRef;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class IAIWorldLocation {};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arRef, float afRadius);
};

struct AITimeStamp {
    float fTimeStamp;

    void SetTimeStamp() {
        fTimeStamp = AITimer_fTimer;
    }
};

class BGSProcedureWanderExecState {
public:
    uint64_t unk00;
    const IAIWorldLocation* pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int32_t FramesWaitedForSuccess;
    uint32_t pad1C;
    void* spPathRequest;
    bool bPreferredOnly;

    void Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist);
};

// src: PC_PDB_2019 0x140715270
void BGSProcedureWanderExecState::Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist) {
    pLocation = BGSAIWorldLocationRefRadius::Allocate(NiPointer<TESObjectREFR>(apRef), afMaxDist);
    fDelayTimer.SetTimeStamp();
    fMinDist = afMinDist;
    bPreferredOnly = abPreferredOnly;
    FramesWaitedForSuccess = 0;
}
}   // namespace f4m_140715270

// @f4 0x140716a70
// BSTDerivedCreator<BGSProcedureWander,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_140716a80 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_140716a80
{
    UnkArray_140716a80()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_140716a80
{
    UnkList_140716a80() { unk18 = false; }

    UnkArray_140716a80 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_140716a80 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureWander : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureWander();
};

BGSProcedureBase* BSTDerivedCreator_Create()
{
    return new BGSProcedureWander();
}
}   // namespace f4m_140716a80

// @f4 0x142a62320
// `dynamic initializer for 'iFramesBetweenClosePointRequests''   bgsprocedurewander.cpp:47
namespace f4m_142a62330 {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace f4m_142a62330

// @f4 0x142bbc6d0
// `dynamic atexit destructor for 'iFramesBetweenClosePointRequests''
namespace f4m_142bbc6e0 {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace f4m_142bbc6e0
