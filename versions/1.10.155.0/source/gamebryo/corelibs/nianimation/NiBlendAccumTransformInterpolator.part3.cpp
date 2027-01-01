#include "f4_common.h"
#include "NiObject.h"

// @f4 0x141c27be0
// NiBlendAccumTransformInterpolator::CreateObject   niblendaccumtransforminterpolator.cpp:646
namespace f4m_141c27bf0 {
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
class NiBlendAccumTransformInterpolator : public NiObject {
public:
    // NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator  // src: modding community (Buffout 4 PDB)
    NiBlendAccumTransformInterpolator* NiBlendAccumTransformInterpolator_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiBlendAccumTransformInterpolator::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x78, 0, false);  // sizeof(NiBlendAccumTransformInterpolator)
    if (memory) {
        return static_cast<NiBlendAccumTransformInterpolator*>(memory)->NiBlendAccumTransformInterpolator_ctor();
    }
    return 0;
}
}   // namespace f4m_141c27bf0

// @f4 0x141c289c0
// NiBlendAccumTransformInterpolator::ReallocateArrays   niblendaccumtransforminterpolator.cpp:370
namespace f4m_141c289d0 {
// Grows the accumulated-transform array to the new blend array size, keeping the old items.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Base of Gamebryo objects that use the engine heap.  src: Gamebryo
class NiMemObject {
public:
    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

// src: PC_PDB_2019 (class name)
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();

protected:
    // src: PC_PDB_2019 0x141c2ab00
    virtual bool ReallocateArrays();

    uint64_t unk08;
    uint64_t unk10;
    uint8_t flags;          // 18
    uint8_t arraySize;      // 19  src: Gamebryo (m_ucArraySize)
};

// src: RTTI
class NiBlendTransformInterpolator : public NiBlendInterpolator {
};

// src: RTTI
class NiBlendAccumTransformInterpolator : public NiBlendTransformInterpolator {
public:
    // src: PC_PDB_2019 (class name)
    class AccumArrayItem : public NiMemObject {
    public:
        // src: PC_PDB_2019 0x141c26890
        AccumArrayItem();
        // src: PC_PDB_2019 0x141c29720
        AccumArrayItem& operator=(const AccumArrayItem& other);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
    };

protected:
    virtual bool ReallocateArrays();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    AccumArrayItem* accumArray;   // 68  src: Gamebryo (m_pkAccumArray)
};

// src: PC_PDB_2019 0x141c289d0
bool NiBlendAccumTransformInterpolator::ReallocateArrays()
{
    uint8_t oldArraySize = arraySize;
    bool reallocated = NiBlendInterpolator::ReallocateArrays();
    if (reallocated) {
        AccumArrayItem* newAccumArray = new AccumArrayItem[arraySize];
        for (uint8_t i = 0; i < oldArraySize; i++) {
            newAccumArray[i] = accumArray[i];
        }
        delete[] accumArray;
        accumArray = newAccumArray;
    }
    return reallocated;
}
}   // namespace f4m_141c289d0
