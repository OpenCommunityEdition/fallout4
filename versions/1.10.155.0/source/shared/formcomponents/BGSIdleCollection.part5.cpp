#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include "TESObjectREFR.h"
#include <new>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <intrin.h>

// @f4 0x140140aa0
// LoadBGSIdleCollectionHelper::LoadIdleArray   bgsidlecollection.cpp:36
namespace f4m_140140ab0 {
class TESIdleForm;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment) throw();
        ~AutoScrapBuffer() throw();

        void* GetBuffer() const throw() { return buffer; }

    private:
        void* buffer;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    char pad00[0x2b8];
    uint32_t m_actualChunkSize;     // 0x2b8
};

namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray);
}

// src: PC_PDB_2019 0x140140ab0
void LoadBGSIdleCollectionHelper::LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray)
{
    if (!arpIdleArray)
        return;
    MemoryManager::AutoScrapBuffer buf((size_t)acIdleCountC * 4, 8);
    uint32_t* ids = (uint32_t*)buf.GetBuffer();
    if (apFile->m_actualChunkSize == (uint32_t)acIdleCountC * 4)
    {
        apFile->GetChunkData(ids, (uint32_t)acIdleCountC * 4);
        for (uint32_t i = 0; i < acIdleCountC; ++i)
            arpIdleArray[i] = (TESIdleForm*)(uint64_t)ids[i];
    }
}
}   // namespace f4m_140140ab0
