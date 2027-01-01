#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14002abc0
// IAIWorldLocationSaveLoadUtils::LoadGame   iaiworldlocation.cpp:44
namespace f4m_14002abc0 {
// src: PC_PDB_2019 0x14002abc0
// IAIWorldLocationSaveLoadUtils::LoadGame (Shared/AI/IAIWorldLocation.cpp): reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class BGSSaveFormBuffer;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void Unk_03() = 0;                                           // 03
    virtual void Unk_04() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void Unk_06() = 0;                                           // 06
    virtual void Unk_07() = 0;                                           // 07
    virtual void Unk_08() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void Unk_0B() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void Unk_0E() = 0;                                           // 0e
    virtual void Unk_0F() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void Unk_11() = 0;                                           // 11
    virtual void Unk_12() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void Unk_14() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void Unk_16();                                               // 16
    virtual void Unk_17() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* find(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.data, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->next)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const Key& akKey, const Creator*& arValue) const
    {
        Entry* pEntry = find(akKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation);
}

void IAIWorldLocationSaveLoadUtils::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation) throw()
{
    bool bhasLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        apLocation = pLocation;
    }
}
}   // namespace f4m_14002abc0
