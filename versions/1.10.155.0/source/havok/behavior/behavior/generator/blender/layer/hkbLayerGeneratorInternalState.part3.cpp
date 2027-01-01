#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd4a0
// hkbLayerGenerator::createInternalState   hkblayergeneratorinternalstate.cpp:16
namespace f4m_141fcd4b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

struct hkbLayerGenerator_LayerInternalState;

struct hkLayerInternalStates
{
    hkbLayerGenerator_LayerInternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkLayerInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    hkbLayerGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkLayerInternalStates m_layerInternalStates;
    unsigned char m_padding28_30[0x30 - 0x28];
};

class hkbLayerGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcd4b0
hkReferencedObject* hkbLayerGenerator::createInternalState()
{
    hkbLayerGeneratorInternalState* state = new hkbLayerGeneratorInternalState();
    return state;
}
}   // namespace f4m_141fcd4b0

// @f4 0x141fcd500
// hkbLayerGenerator::getInternalState   hkblayergeneratorinternalstate.cpp:21
namespace f4m_141fcd510 {
class Allocator;

class Allocator_141fcd510 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* size);
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141fcd510 {
    uint32_t a; 
    uint32_t b; 
    uint32_t c; 
    uint32_t d; 
};

struct Source_141fcd510 {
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
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint32_t unk98; 
    uint32_t unk9c; 
    void* data;     
    int32_t count;  
    uint32_t unkac; 
    uint8_t flag;   
};

struct Dest_141fcd510 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    void* data;       
    int32_t count;    
    int32_t capacity; 
    uint8_t flag;     
};

extern Allocator hkContainerHeapAllocator_s_alloc;

static inline Allocator_141fcd510* GlobalAllocator_141fcd510()
{
    return reinterpret_cast<Allocator_141fcd510*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkbLayerGenerator_getInternalState(Source_141fcd510* source, Dest_141fcd510* dest)
{
    dest->unk10 = source->unk9c;

    int32_t capacity = dest->capacity;
    int32_t masked = capacity & 0x3fffffff;
    if (masked < source->count) {
        if (capacity >= 0)
            GlobalAllocator_141fcd510()->unk20(dest->data, (uint32_t)masked * 16);

        int32_t bytes = source->count * 16;
        dest->data = GlobalAllocator_141fcd510()->unk18(&bytes);
        dest->capacity = bytes / 16;
    }

    int32_t count = source->count;
    dest->count = count;
    Item_141fcd510* dst = (Item_141fcd510*)dest->data;
    Item_141fcd510* src = (Item_141fcd510*)source->data;
    for (int32_t i = 0; i < count; ++i)
        dst[i] = src[i];
    dest->flag = source->flag;
}
}   // namespace f4m_141fcd510
