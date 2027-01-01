#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e201e0
// hclClothRunTimeSequence::hclClothRunTimeSequence   hcloperatorsequencejobcpu.cpp:28
namespace f4m_141e201f0 {
class hclClothInstance;
class hclWorld;
class hclOperatorExecutionData;
class hclOperator : public hkReferencedObject {
public:

    virtual hkBool spuSupported(const hclClothInstance*) const = 0;
    virtual unsigned int GetExecutionFlags() const = 0;
    hkStringPtr m_name;
    unsigned int m_type;
};
class hclClothState : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<unsigned int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<void*> m_simClothDatas,m_bufferDefinitions,m_transformSetDefinitions;
    hkArray<const hclOperator*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;
};
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
};
class hclOperatorExecutionData {
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct hclClothRunTimeSequence {
    struct Entry {
        Entry() : m_operator(0),m_operatorTypeAndFlags(0) {}
        Entry(const hclOperator* op,const hclClothInstance* instance) : m_operator(op) {
            if(op->spuSupported(instance)) {
                unsigned int type=op->m_type;
                m_operatorTypeAndFlags=(op->GetExecutionFlags()<<16)|type;
            } else m_operatorTypeAndFlags=op->m_type;
        }
        const hclOperator* m_operator;
        unsigned int m_operatorTypeAndFlags;
    };
    hclClothRunTimeSequence(const hclOperatorExecutionData& data);
    Entry m_entries[100];
    unsigned int m_numEntries;
};
// src: PC_PDB_2019 0x141e201f0
hclClothRunTimeSequence::hclClothRunTimeSequence(const hclOperatorExecutionData& data) {
    const hclClothData* clothData=data.m_clothInstance->m_clothData;
    const hclClothState* state=clothData->m_clothStateDatas[data.m_clothInstance->m_currentState];
    m_numEntries=state->m_operators.getSize();
    for(unsigned int i=0;i<m_numEntries;++i) {
        const hclOperator* op=clothData->m_operators[state->m_operators[i]];
        m_entries[i]=Entry(op,data.m_clothInstance);
    }
}
}   // namespace f4m_141e201f0

// @f4 0x141e202e0
// hclOperatorSequenceJob::hclOperatorSequenceJob   hcloperatorsequencejobcpu.cpp:50
namespace f4m_141e202f0 {
// src: PC_PDB_2019 0x141e202f0
struct hclOperatorExecutionData
{
    char data[0x28];
};

struct Head
{
    unsigned char f0;
    unsigned char f1;
    __forceinline Head() : f0(1), f1(8) {}
};

struct StateBase
{
    unsigned char state;
    __forceinline StateBase() : state(1) {}
};

struct Flags
{
    int a : 16;
    int b : 16;
};

struct hclOperatorSequenceJob : Head, StateBase
{
    char pad3;
    Flags flags;
    char pad8[8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char pad38[8];
    int f40;
    char pad44[0xc];
    void* m50;

    hclOperatorSequenceJob(const hclOperatorExecutionData& src);
};

hclOperatorSequenceJob::hclOperatorSequenceJob(const hclOperatorExecutionData& src)
{
    flags.a = 0x60;
    flags.b = -1;
    m10 = *(void**)((char*)&src + 0x00);
    m18 = *(void**)((char*)&src + 0x08);
    m20 = *(void**)((char*)&src + 0x10);
    m28 = *(void**)((char*)&src + 0x18);
    m30 = *(void**)((char*)&src + 0x20);
    f40 = -1;
    state = 2;
    void* p = *(void**)((char*)&src + 0x10);
    void* q = *(void**)((char*)p + 0x10);
    void* r = *(void**)((char*)q + 0x10);
    m50 = (void*)((unsigned __int64)r & ~1ui64);
}
}   // namespace f4m_141e202f0

// @f4 0x141e20690
// hclClothRunTimeSequence::Entry::Entry   hcloperatorsequencejob.inl:16
namespace f4m_141e206a0 {
struct Cls_141e206a0 {
    void* unk00;
    uint32_t unk08;
};

struct Vtbl_141e206a0 {
    uint8_t unk00[0x20];
    void* (*fn20)(void* self, void* out);
    uint32_t (*fn28)(void* self);
};

struct Obj_141e206a0 {
    Vtbl_141e206a0* vtable;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" Cls_141e206a0* hclClothRunTimeSequence_Entry_ctor(Cls_141e206a0* self, Obj_141e206a0* obj)
{
    self->unk00 = obj;
    void* out;
    void* result = obj->vtable->fn20(obj, &out);
    if (*static_cast<uint8_t*>(result) != 0) {
        uint32_t ebx = obj->unk18;
        uint32_t eax = obj->vtable->fn28(obj);
        self->unk08 = (eax << 0x10) | ebx;
    } else {
        self->unk08 = obj->unk18;
    }
    return self;
}
}   // namespace f4m_141e206a0
