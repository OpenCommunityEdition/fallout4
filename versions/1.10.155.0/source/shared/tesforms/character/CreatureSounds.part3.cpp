#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a1ad0
// CreatureSounds::PickCreatureSound   creaturesounds.cpp:150
namespace f4m_1405a1ae0 {
class BGSKeyword;
class BGSSoundDescriptorForm;

namespace BSStringPool {
    struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

extern BSFixedString awakeTagC_f;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

struct CREATURE_SOUND {
    const BGSSoundDescriptorForm* pSound;
    const BGSKeyword* pKeyword;
};

class CreatureSounds {
public:
    const BGSSoundDescriptorForm* PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const;

    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1ae0
const BGSSoundDescriptorForm* CreatureSounds::PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const
{
    const BGSSoundDescriptorForm* pFilteredSound = 0;
    const BGSSoundDescriptorForm* pDefaultSound = 0;

    if (arTag == awakeTagC_f) {
        const CREATURE_SOUND* pIter = ConsciousLoopsA.begin();
        const CREATURE_SOUND* pEnd = ConsciousLoopsA.end();

        if (pIter != pEnd) {
            do {
            const BGSKeyword* pKeyword = pIter->pKeyword;
            if (pKeyword == apFilterKeyword) {
                pFilteredSound = pIter->pSound;
                break;
            }
            if (!pDefaultSound && !pKeyword) {
                pDefaultSound = pIter->pSound;
            }
            ++pIter;
        } while (pIter != pEnd);
        }
    }

    return pFilteredSound ? pFilteredSound : pDefaultSound;
}
}   // namespace f4m_1405a1ae0

// @f4 0x1405a1b30
// CreatureSounds::QAwakeTag   creaturesounds.cpp:178
namespace f4m_1405a1b40 {
extern void* awakeTagC_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459dabe0.
void* CreatureSounds_QAwakeTag()
{
    return &awakeTagC_f;
}
}   // namespace f4m_1405a1b40
