#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c33800
// NiBoolData::~NiBoolData   nibooldata.cpp:24
namespace f4m_141c33810 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    __forceinline virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    volatile long refCount;
};

// src: RTTI
class NiBoolData : public NiRefObject {
public:
    __forceinline virtual ~NiBoolData() {
        if (keys) {
            void* block = reinterpret_cast<uint8_t*>(keys) - 4;
            GetMemoryManager()->Deallocate(block, false);
        }
    }

    uint64_t unk10;
    uint8_t* keys;
};

// Destroys the bool data (non-deleting).
void NiBoolData_dtor(NiBoolData* data) {
    data->NiBoolData::~NiBoolData();
}
}   // namespace f4m_141c33810
