#include "f4_common.h"


// @f4 0x141b94af0
// NiObject::Clone   niobject.cpp:130
namespace f4m_141b94b00 {

void BSTScatterTableBase_dtor(void* map);
void BSTScatterTableBase_dtor_2(void* map);

extern uint32_t DAT_1436d8ca8;
extern uint32_t DAT_1436d8cac;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern float NiPoint3_UNIT_ALL;
extern float DAT_1438487d4;
extern float DAT_1438487d8;

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor.
struct HashTableA
{
    HashTableA() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436d8ca8), entries(0) {}
    ~HashTableA() { BSTScatterTableBase_dtor(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_2.
struct HashTableB
{
    HashTableB() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436d8cac), entries(0) {}
    ~HashTableB() { BSTScatterTableBase_dtor_2(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

struct RequestData
{
    RequestData()
        : unk60(NiObjectNET_ms_eCopyType), unk64(NiObjectNET_ms_cAppendCharacter), unk68(NiPoint3_UNIT_ALL), unk6C(DAT_1438487d4),
          unk70(DAT_1438487d8)
    {
    }

    uint64_t unk00;
    HashTableA unk08;
    uint64_t unk30;
    HashTableB unk38;
    uint32_t unk60;
    uint8_t unk64;
    float unk68;
    float unk6C;
    float unk70;
};

struct RequestTarget
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void* Unk1A(RequestData& data);
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20(RequestData& data);
};

void* NiObject_Clone(RequestTarget* target)
{
    RequestData data;
    void* result = target->Unk1A(data);
    target->Unk20(data);
    return result;
}
}   // namespace f4m_141b94b00

// @f4 0x141b95760
// NiTNewInterface<NiPointer<NiObject> >::Allocate   nitcollection.h:40
namespace f4m_141b95770 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* allocator, int* state);
void* MemoryManager_Allocate(void* allocator, size_t size, uint32_t alignment, bool flag);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void*)
{
}

struct Slot
{
    uint64_t value;
    Slot() : value(0) {}
    ~Slot() {}
};

// Allocates and zero-initialises an array of slots.
Slot* NiTNewInterface_Allocate(uint32_t count)
{
    return new Slot[count];
}
}   // namespace f4m_141b95770
