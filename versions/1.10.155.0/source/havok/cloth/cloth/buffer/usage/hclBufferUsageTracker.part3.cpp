#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stddef.h>

// @f4 0x141fb0340
// hclBufferUsageTracker::trackClothDataBufferUsage   hclbufferusagetracker.cpp:16
namespace f4m_141fb0350 {
struct Element_141fb0350
{
    uint8_t unk00[0x128];                
};

struct BuildContext_141fb0350
{
    uint64_t unk00;                      
    Element_141fb0350* elements;         
    int32_t count;                       
    int32_t selection;                   
};

struct Object_141fb0350
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(BuildContext_141fb0350* context);
};

struct Record_141fb0350
{
    int32_t id;                          
    uint8_t unk04[0x0c];                 
};

struct Item_141fb0350
{
    uint8_t unk00[0x18];                 
    int32_t* indices;                    
    int32_t indexCount;                  
    uint8_t unk24[4];                    
    Record_141fb0350* records;           
    int32_t recordCount;                 
};

struct Root_141fb0350
{
    uint8_t unk00[0x48];                 
    Object_141fb0350** objects;          
    uint8_t unk50[8];                    
    Item_141fb0350** items;              
    int32_t count;                       
};

struct Database_141fb0350
{
    void (**unk00)(Database_141fb0350*, Element_141fb0350*, int32_t); 
};

extern Database_141fb0350 hkContainerHeapAllocator_s_alloc;

void hclBufferUsageTracker_ctor(BuildContext_141fb0350* context, Root_141fb0350* root);
void hclBufferUsageTracker_getBufferUsageResult(BuildContext_141fb0350* context, int32_t id, void* data);
void hclBufferUsageTracker_BufferTracker_dtor(Element_141fb0350* element);

void hclBufferUsageTracker_trackClothDataBufferUsage(Root_141fb0350* root)
{
    for (int32_t index = 0; index < root->count; ++index)
    {
        Item_141fb0350* item = root->items[index];
        BuildContext_141fb0350 context;
        hclBufferUsageTracker_ctor(&context, root);

        for (int32_t i = 0; i < item->indexCount; ++i)
        {
            int32_t objectIndex = item->indices[i];
            Object_141fb0350* object = root->objects[objectIndex];
            object->unk38(&context);
        }

        for (int32_t i = 0; i < item->recordCount; ++i)
        {
            Record_141fb0350* record = &item->records[i];
            hclBufferUsageTracker_getBufferUsageResult(&context, record->id, &record->unk04);
        }

        int32_t remaining = context.count - 1;
        if (remaining >= 0)
        {
            Element_141fb0350* element = &context.elements[remaining];
            do
            {
                hclBufferUsageTracker_BufferTracker_dtor(element);
                --element;
                --remaining;
            } while (remaining >= 0);
        }

        int32_t selection = context.selection;
        context.count = 0;
        if (selection >= 0)
            hkContainerHeapAllocator_s_alloc.unk00[4](&hkContainerHeapAllocator_s_alloc, context.elements, (selection & 0x3fffffff) * static_cast<int32_t>(sizeof(Element_141fb0350)));
    }
}
}   // namespace f4m_141fb0350

// @f4 0x141fb04a0
// hclBufferUsageTracker::BufferTracker::setNumberOfVertices   hclbufferusagetracker.cpp:49
namespace f4m_141fb04b0 {
struct LayerState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkBitFieldBase_setSizeAndFill(LayerState* state, void* unused1, uint32_t mode, void* unused2);

struct LayerGrid {
    void hclBufferUsageTracker_BufferTracker_setNumberOfVertices(uint32_t mode);

    LayerState first[4];
    LayerState second[4];
    LayerState third[4];
    bool dirty;
};

// Resets every layer to mode and clears the dirty flag.
void LayerGrid::hclBufferUsageTracker_BufferTracker_setNumberOfVertices(uint32_t mode) {
    for (uint32_t i = 0; i < 4; ++i) {
        hkBitFieldBase_setSizeAndFill(&first[i], 0, mode, 0);
        hkBitFieldBase_setSizeAndFill(&second[i], 0, mode, 0);
        hkBitFieldBase_setSizeAndFill(&third[i], 0, mode, 0);
    }
    dirty = false;
}
}   // namespace f4m_141fb04b0

// @f4 0x141fb0530
// hclBufferUsageTracker::flagAllVerticesRead   hclbufferusagetracker.cpp:75
namespace f4m_141fb0540 {
struct hkBitField
{
    uint32_t* m_words;
    int32_t m_wordCount;
    int32_t m_wordCapacity;
    int32_t m_numBits;
    int32_t m_padding;

    void set(int index) { m_words[index >> 5] |= (1 << (index & 0x1f)); }
    bool get(int index) const { return ((m_words[index >> 5] >> (index & 31)) & 1) != 0; }
};

struct hclClothData;

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_POSITION,
    COMPONENT_NORMAL,
    COMPONENT_TANGENT,
    COMPONENT_BITANGENT
};
}

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        hkBitField m_verticesRead[4];
        hkBitField m_verticesReadBeforeWrite[4];
        hkBitField m_verticesWritten[4];
        uint8_t m_trailing[0x8];
    };

    void flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTracker* m_bufferUsage;
    int32_t m_bufferUsageSize;
    int32_t m_bufferUsageCapacity;
};

// src: PC_PDB_2019 0x141fb0540
void hclBufferUsageTracker::flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component)
{
    BufferTracker& tracker = m_bufferUsage[(int)buffer];
    const int numVertices = tracker.m_verticesReadBeforeWrite[component].m_numBits;
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        tracker.m_verticesRead[component].set(vertex);
        if (!tracker.m_verticesWritten[component].get(vertex))
        {
            tracker.m_verticesReadBeforeWrite[component].set(vertex);
        }
    }
}
}   // namespace f4m_141fb0540

// @f4 0x141fb05f0
// hclBufferUsageTracker::flagAllVerticesWritten   hclbufferusagetracker.cpp:91
namespace f4m_141fb0600 {
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    void assignAll(int value)
    {
        hkString::memSet4(m_storage.m_words.begin(), -value, m_storage.m_words.getSize());
    }

private:
    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > hkBitField;

struct hclBufferUsage
{
    enum Component : int;
    enum { NUM_COMPONENTS = 4 };
};

class hclClothData;

class hclBufferUsageTracker
{
public:
    void flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component);

private:
    struct BufferTracker
    {
        hkBitField m_verticesRead[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesReadBeforeWrite[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesWritten[hclBufferUsage::NUM_COMPONENTS];
        hkBool m_trianglesRead;
    };

    const hclClothData* m_clothData;
    hkArray<BufferTracker> m_bufferTrackers;
};

// src: PC_PDB_2019 0x141fb0600
void hclBufferUsageTracker::flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component)
{
    m_bufferTrackers[bufferIndex].m_verticesWritten[component].assignAll(1);
}
}   // namespace f4m_141fb0600

// @f4 0x141fb0640
// hclBufferUsageTracker::flagVertexRead   hclbufferusagetracker.cpp:105
namespace f4m_141fb0650 {
namespace hclBufferUsage
{
    enum Component
    {
        COMPONENT_0 = 0
    };
}

struct hclClothData;

struct BitField_141fb0650
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
    int m_pad14;
};

struct BufferTracker_141fb0650
{
    BitField_141fb0650 m_flagsA[4];
    BitField_141fb0650 m_flagsB[4];
    BitField_141fb0650 m_flagsC[4];
    uint64_t m_unk120;
};

struct BufferTrackerArray_141fb0650
{
    BufferTracker_141fb0650* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclBufferUsageTracker
{
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTrackerArray_141fb0650 m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0650
void hclBufferUsageTracker::flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    BufferTracker_141fb0650& tracker = m_bufferUsage.m_data[(int)buffer];
    int64_t wordIdx = (int64_t)(int)vertex >> 5;
    tracker.m_flagsA[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    if (!((tracker.m_flagsC[component].m_data[wordIdx] >> (vertex & 0x1f)) & 1))
    {
        tracker.m_flagsB[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    }
}
}   // namespace f4m_141fb0650

// @f4 0x141fb06b0
// hclBufferUsageTracker::flagVertexWritten   hclbufferusagetracker.cpp:116
namespace f4m_141fb06c0 {
namespace hclBufferUsage
{
enum Component : int
{
};
}

struct hclClothData;

struct hclBufferUsageTracker
{
    const hclClothData* m_clothData;
    void* m_bufferUsage;
    uint8_t pad10[8];

    // src: PC_PDB_2019 0x141fb06c0
    void flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

void hclBufferUsageTracker::flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    __int64 index = (__int64)component + 8;
    index = index * 3;
    __int64 offset = (__int64)buffer * 0x128 + index * 8;
    uint8_t* usage = (uint8_t*)m_bufferUsage + offset;
    __int64 wordIndex = (__int64)(int)vertex >> 5;
    unsigned int bitIndex = (unsigned int)vertex & 0x1f;
    unsigned int* flags = (unsigned int*)(*(uint8_t**)usage + wordIndex * 4);
    *flags |= 1u << bitIndex;
}
}   // namespace f4m_141fb06c0

// @f4 0x141fb0700
// hclBufferUsageTracker::flagTrianglesRead   hclbufferusagetracker.cpp:98
namespace f4m_141fb0710 {
struct Item_141fb0710 {
    char unused0[0x120];
    bool dirty;
    char unused121[7];
};

// Marks item `index` of the object's 0x128-byte item table (+0x8) as dirty.
void hclBufferUsageTracker_flagTrianglesRead(const char* object, int index)
{
    (*reinterpret_cast<Item_141fb0710* const*>(object + 8))[index].dirty = true;
}
}   // namespace f4m_141fb0710

// @f4 0x141fb0720
// hclBufferUsageTracker::getClothData   hclbufferusagetracker.cpp:70
namespace f4m_141fb0730 {
struct Object_141fb0730
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hclBufferUsageTracker_getClothData(const Object_141fb0730* object)
{
    return object->value;
}
}   // namespace f4m_141fb0730

// @f4 0x141fb0860
// hclBufferUsageTracker::getBufferUsageResult   hclbufferusagetracker.cpp:184
namespace f4m_141fb0870 {
struct DisplayModeTable;
extern "C" bool* hclBufferUsageTracker_isRead(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isReadBeforeWrite(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isWritten(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isFullyWritten(DisplayModeTable*, bool*, int, int);
extern "C" uint8_t* hclBufferUsageTracker_areTrianglesRead(DisplayModeTable*, bool*, int);

void hclBufferUsageTracker_getBufferUsageResult(DisplayModeTable* table, int mode, uint8_t* output)
{
    uint8_t* entry = output;
    bool first;
    for (int index = 0; index < 4; ++index, ++entry) {
        bool second, fourth, third;
        uint8_t flags = 0;
        if (*hclBufferUsageTracker_isRead(table, &first, mode, index))
            flags |= 1;
        if (*hclBufferUsageTracker_isWritten(table, &second, mode, index))
            flags |= 2;
        if (*hclBufferUsageTracker_isReadBeforeWrite(table, &fourth, mode, index))
            flags |= 8;
        if (*hclBufferUsageTracker_isFullyWritten(table, &third, mode, index))
            flags |= 4;
        *entry = flags;
    }

    output[4] = *hclBufferUsageTracker_areTrianglesRead(table, &first, mode);
}
}   // namespace f4m_141fb0870

// @f4 0x141fb0940
// hclBufferUsageTracker::isRead   hclbufferusagetracker.cpp:123
namespace f4m_141fb0950 {
class hkBool
{
public:
    char m_bool;
};

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_0 = 0
};
}

class hclClothData;

class hclBufferUsageTracker
{
public:
    hkBool isRead(unsigned int buffer, hclBufferUsage::Component component) const;

    const hclClothData* m_clothData;
    char* m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0950
hkBool hclBufferUsageTracker::isRead(unsigned int buffer, hclBufferUsage::Component component) const
{
    hkBool result;
    int index = (int)component;
    char* tracker = m_bufferUsage + (long long)(int)buffer * 0x128;
    int count = *(int*)(tracker + index * 24 + 0x10);
    int i = 0;
    if (count > 0)
    {
        unsigned int* bits = *(unsigned int**)(tracker + index * 24);
        for (; i < count; i++)
        {
            unsigned int value = bits[i >> 5] >> (i & 0x1f);
            if ((value & 1) != 0)
            {
                result.m_bool = 1;
                return result;
            }
        }
    }
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_141fb0950

// @f4 0x141fb09b0
// hclBufferUsageTracker::isReadBeforeWrite   hclbufferusagetracker.cpp:137
namespace f4m_141fb09c0 {
// hclBufferUsageTracker_isReadBeforeWrite: reports whether any bit is set in the bit field of sub-entry a_subIndex of entry
// a_index.

struct hkBool
{
    hkBool(bool a_value) : value(a_value) {}

    char value;
};

struct BitField
{
    uint32_t* words;
    unsigned char pad08[8];
    int numBits;
    int pad14;
};

struct SubEntry
{
    BitField bits;
};

struct Entry128
{
    unsigned char pad000[0x60];
    SubEntry subEntries[8];
    unsigned char pad120[0x8];
};

struct BitTable
{
    hkBool hclBufferUsageTracker_isReadBeforeWrite(int a_index, int a_subIndex) const;

    void* unk00;
    Entry128* entries;
};

hkBool BitTable::hclBufferUsageTracker_isReadBeforeWrite(int a_index, int a_subIndex) const
{
    const Entry128* entry = &entries[a_index];
    int numBits = entry->subEntries[a_subIndex].bits.numBits;
    for (int i = 0; i < numBits; ++i) {
        if ((entry->subEntries[a_subIndex].bits.words[i >> 5] >> (i & 0x1f)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141fb09c0

// @f4 0x141fb0a20
// hclBufferUsageTracker::isWritten   hclbufferusagetracker.cpp:151
namespace f4m_141fb0a30 {
struct BitArray
{
    const uint32_t* words;
    uint64_t storageInfo;
    int32_t bitCount;
};

struct BitArrayGroup
{
    uint8_t groupData[0xc0];
    BitArray masks[3];
    uint8_t groupState[0x20];
};

struct BitArrayCollection
{
    uint64_t groupStorageInfo;
    const BitArrayGroup* groups;
};

bool* hclBufferUsageTracker_isWritten(const BitArrayCollection* collection, bool* result,
                   int32_t groupIndex, int32_t maskIndex)
{
    const BitArrayGroup& group = collection->groups[groupIndex];
    int32_t count = group.masks[maskIndex].bitCount;
    int32_t index = 0;
    if (count > 0)
    {
        const uint32_t* words = group.masks[maskIndex].words;
        do
        {
            bool isSet = (words[static_cast<int64_t>(index) >> 5] >> (index & 31)) & 1;
            if (isSet)
            {
                *result = true;
                return result;
            }
        } while (++index < count);
    }
    *result = false;
    return result;
}
}   // namespace f4m_141fb0a30

// @f4 0x141fb0aa0
// hclBufferUsageTracker::isFullyWritten   hclbufferusagetracker.cpp:165
namespace f4m_141fb0ab0 {
struct Cls_141fb0ab0 {
    uint8_t unk00[8];
    uint8_t* base;
};

extern "C" uint8_t* hclBufferUsageTracker_isFullyWritten(Cls_141fb0ab0* self, uint8_t* out, int32_t a3, int32_t a4)
{
    int64_t r11 = static_cast<int64_t>(a3) * 0x128;
    r11 += reinterpret_cast<int64_t>(self->base);
    int64_t rcx = static_cast<int64_t>(a4);
    int64_t rax = rcx + rcx * 2;
    int32_t r9d = *reinterpret_cast<int32_t*>(r11 + rax * 8 + 0xd0);
    int32_t eax = 0;
    if (r9d > 0) {
        int64_t rcx2 = rcx + rcx * 2;
        uint32_t* r11b = *reinterpret_cast<uint32_t**>(r11 + rcx2 * 8 + 0xc0);
        do {
            int64_t rdx = static_cast<int64_t>(eax);
            uint32_t ecx = static_cast<uint32_t>(eax);
            rdx >>= 5;
            ecx &= 0x1f;
            uint32_t r8d = r11b[rdx];
            r8d >>= ecx;
            if ((r8d & 1) == 0) {
                out[0] = 0;
                return out;
            }
            ++eax;
        } while (eax < r9d);
    }
    out[0] = 1;
    return out;
}
}   // namespace f4m_141fb0ab0

// @f4 0x141fb0b20
// hclBufferUsageTracker::areTrianglesRead   hclbufferusagetracker.cpp:179
namespace f4m_141fb0b30 {
struct Bool_141fb0b30 {
    char value;
    Bool_141fb0b30(char b) : value(b) {}
};

struct Item_141fb0b30 {
    char unused0[0x120];
    char dirty;
    char unused121[7];
};

struct Table_141fb0b30 {
    void* unused0;
    Item_141fb0b30* items;
    Bool_141fb0b30 hclBufferUsageTracker_areTrianglesRead(int index) const;
};

// Returns, as a one-byte boolean by value, the dirty flag of item `index` of the 0x128-byte item table.
Bool_141fb0b30 Table_141fb0b30::hclBufferUsageTracker_areTrianglesRead(int index) const
{
    return Bool_141fb0b30(items[index].dirty);
}
}   // namespace f4m_141fb0b30

// @f4 0x141fb0c60
// hclBufferUsageTracker::BufferTracker::BufferTracker
namespace f4m_141fb0c70 {
struct Range_141fb0c70
{
    uint64_t unk00;         
    uint32_t unk08;         
    uint32_t unk0c;         
    uint32_t unk10;         
};

struct Group_141fb0c70
{
    Range_141fb0c70 ranges[4];  
};

Group_141fb0c70* hclBufferUsageTracker_BufferTracker_ctor(Group_141fb0c70* groups)
{
    int count = 3;
    int index1;
    Range_141fb0c70* range = groups[0].ranges;
    index1 = count;
    do
    {
        --index1;
        range->unk00 = 0;
        range->unk08 = 0;
        range->unk0c = 0x80000000;
        range->unk10 = 0;
        ++range;
    } while (index1 >= 0);

    int index2 = count;
    uint8_t* p = (uint8_t*)&groups[1].ranges[0].unk0c;
    do
    {
        --index2;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (index2 >= 0);

    p = (uint8_t*)&groups[2].ranges[0].unk0c;
    do
    {
        --count;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (count >= 0);

    return groups;
}
}   // namespace f4m_141fb0c70

// @f4 0x141fb0ec0
// hclBufferUsageTracker::~hclBufferUsageTracker
namespace f4m_141fb0ed0 {
class hclClothData;

// src: PC_PDB_2019 0x141fb0ed0
class hclBufferUsageTracker
{
    // src: Reasoned from the component read and write tracking methods.
    struct VertexMask
    {
        hkArray<hkUint32> m_words;
        int m_numBits;
    };

    struct ComponentTracker
    {
        VertexMask m_read;
        VertexMask m_written;
        VertexMask m_readBeforeWrite;
    };

    // src: PC_PDB_2019 0x141fb0da0
    struct BufferTracker
    {
        ~BufferTracker();

        // src: Reasoned from per-component vertex usage and the element stride.
        ComponentTracker m_components[4];
        unsigned int m_numVertices;
        unsigned int m_componentMask;
    };

public:
    ~hclBufferUsageTracker();

private:
    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0ed0
hclBufferUsageTracker::~hclBufferUsageTracker()
{
}
}   // namespace f4m_141fb0ed0
