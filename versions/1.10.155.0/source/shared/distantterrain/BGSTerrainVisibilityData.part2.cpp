#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407cb390
// BGSTerrainVisibilityData::Load   bgsterrainvisibilitydata.cpp:76
namespace f4m_1407cb3a0 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
class BSBitFieldHeapAllocator {
public:
    unsigned* allocation;
    void Allocate(unsigned words);
    BSBitFieldHeapAllocator() : allocation(0) {}
};
template<class Allocator> class BSBitField : public Allocator {
    union { unsigned* heap; unsigned local; };
    unsigned words;
public:
    static void* operator new(size_t bytes) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(bytes, 0, false);
    }
    explicit BSBitField(unsigned bits) : heap(0), words((bits + 31) / 32) {
        if (words > 1) {
            Allocate(words);
            heap = allocation;
        }
    }
    void BSBitField_scalar_deleting_destructor(unsigned flags);
    unsigned* Data() { return words > 1 ? heap : &local; }
};
class TESFile {
public:
    char fileState[0x2b8];
    unsigned chunkSize;
    bool GetChunkData(void*, unsigned);
};
class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* field;
public:
    void Load(TESFile*);
};
void BGSTerrainVisibilityData::Load(TESFile* file) {
    if (file) {
        unsigned bytes = file->chunkSize;
        if (bytes) {
            if (field) field->BSBitField_scalar_deleting_destructor(1);
            field = new BSBitField<BSBitFieldHeapAllocator>(bytes * 8);
            file->GetChunkData(field->Data(), bytes / 4 * 4);
        }
    }
}
}   // namespace f4m_1407cb3a0
