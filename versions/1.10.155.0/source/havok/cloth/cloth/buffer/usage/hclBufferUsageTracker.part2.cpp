#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fb0730
// hclBufferUsageTracker::hclBufferUsageTracker   hclbufferusagetracker.cpp:60
namespace f4m_141fb0740 {
// src: PC_PDB_2019 0x141fb0740

class hclClothData
{
public:
    struct BufferDefinition
    {
        unsigned char m_padding[0x20];
        int m_numVertices;
    };

    unsigned char m_padding00[0x28];
    hkArray<const BufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
    unsigned char m_padding38[0x48];
};

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        unsigned char m_padding[0x128];

        BufferTracker();
        ~BufferTracker();
        void setNumberOfVertices(unsigned int numVertices);
    };

protected:
    hclBufferUsageTracker(const hclClothData* clothData);

    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

hclBufferUsageTracker::hclBufferUsageTracker(const hclClothData* clothData)
    : m_clothData(clothData)
{
    m_bufferUsage.setSize(clothData->m_bufferDefinitions.getSize());

    for (int i = 0; i < clothData->m_bufferDefinitions.getSize(); ++i)
    {
        m_bufferUsage[i].setNumberOfVertices(
            clothData->m_bufferDefinitions[i]->m_numVertices);
    }
}
}   // namespace f4m_141fb0740

// @f4 0x141fb0b40
// hkArrayUtil::construct<hclBufferUsageTracker::BufferTracker>   hkarrayutil.inl:15
namespace f4m_141fb0b50 {
// src: Havok 2014 hkBitField.h:52 / hkBitField.inl:13,68
template<class Storage> class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() : m_storage() {}
    inline ~hkBitFieldBase() {}
    Storage m_storage;
};
struct hkBitFieldStorageA
{
    __forceinline hkBitFieldStorageA() : m_words(0), m_numBits(0) {}
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;
    int m_numBits;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorageA>
{
public:
    __forceinline hkBitField() : hkBitFieldBase<hkBitFieldStorageA>() {}
};
struct BufferTracker
{
    hkBitField m_componentRead[4];
    hkBitField m_componentReadBeforeWrite[4];
    hkBitField m_componentWritten[4];
    hkBool m_trianglesRead;
};
void hkArrayUtil_construct(BufferTracker* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) BufferTracker;
    }
}
}   // namespace f4m_141fb0b50
