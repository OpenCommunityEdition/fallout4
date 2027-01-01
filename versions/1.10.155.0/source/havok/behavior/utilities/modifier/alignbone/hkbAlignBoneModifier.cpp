#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141f42ba0
// hkbAlignBoneModifier::hkbAlignBoneModifier   hkbalignbonemodifier.cpp:26
namespace f4m_141f42bb0 {
extern "C" void hkbNode_ctor(void* object, int code);

extern "C" void* DAT_142ea23f8[];
extern "C" __m128 DAT_142c66a90;
extern "C" __m128 DAT_143828650;

struct BoneModifier_141f42bb0
{
    void** vtable;                        
    uint8_t unk08[0x48];                  
    uint8_t flag50;                       
    uint8_t unk51[7];                     
    uint8_t low58;                        
    uint8_t high59;                       
    uint8_t flag5a;                       
    uint8_t unk5b[5];                     
    __m128 data60;                        
    __m128 data70;                        
    __m128 data80;                        
    uint32_t field90;                     
    uint32_t ones94;                      
    uint32_t ones98;                      
    uint32_t field9c;                     
    uint32_t fielda0;                     
};

BoneModifier_141f42bb0* hkbAlignBoneModifier_ctor(BoneModifier_141f42bb0* object)
{
    hkbNode_ctor(object, 0x67);
    object->flag50 = 1;
    void** vtbl = DAT_142ea23f8;
    __m128 vec = DAT_142c66a90;
    (&object->vtable)[0] = vtbl;
    object->low58 = 0;
    object->high59 = 3;
    (&object->flag5a)[0] = 1;
    object->data60 = vec;
    object->data70 = vec;
    (&object->ones94)[0] = 0xffffffffu;
    (&object->ones98)[0] = 0xffffffff;
    (&object->field90)[0] = 0;
    (&object->field9c)[0] = 0;
    (&object->fielda0)[0] = 0;
    object->data80 = DAT_143828650;
    return object;
}
}   // namespace f4m_141f42bb0

// @f4 0x141f42c20
// hkbAlignBoneModifier::activate   hkbalignbonemodifier.cpp:40
namespace f4m_141f42c30 {
struct UnkHolder_141f42c30
{
    uint32_t unk00[0x27];  
    uint32_t unk9c_lo;     
    uint32_t unk9c_hi;     
};

void hkbAlignBoneModifier_activate(UnkHolder_141f42c30* self)
{
    self->unk9c_lo = 0;
    self->unk9c_hi = 0;
}
}   // namespace f4m_141f42c30

// @f4 0x141f42c30
// hkbAlignBoneModifier::update   hkbalignbonemodifier.cpp:112
namespace f4m_141f42c40 {
// src: PC_PDB_2019 0x141f42c40

class hkbContext;

class hkbAlignBoneModifier
{
public:
    virtual void update(const hkbContext& context, float deltaTime);

    unsigned char m_reserved00[0x94];
    float         m_elapsedTime;    // +0x9c
    float         m_lastDeltaTime;  // +0xa0
};

void hkbAlignBoneModifier::update(const hkbContext& context, float deltaTime)
{
    m_elapsedTime += deltaTime;
    m_lastDeltaTime = deltaTime;
}
}   // namespace f4m_141f42c40

// @f4 0x141f42d70
// hkbAlignBoneModifier::hkbAlignBoneModifier   hkbalignbonemodifier.cpp:32
namespace f4m_141f42d80 {
class hkFinishLoadedObjectFlag  // src: PDB 1.10.155
{
public:
    int m_finishing;
};

struct hkbNode  // src: PDB 1.10.155
{
    hkbNode(hkFinishLoadedObjectFlag flag);
};

extern "C" const unsigned char DAT_142ea23f8[];

struct hkType  // src: reasoned
{
    char pad[3];
    unsigned char m_storage;
};

struct hkbAlignBoneModifier : hkbNode
{
    const void* __vftable;
    char pad[0x40 - sizeof(const void*)];
    hkType m_type;
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);
};

hkbAlignBoneModifier::hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag)  // src: PC_PDB_2019 0x141f42d80
    : hkbNode(flag)
{
    this->__vftable = DAT_142ea23f8;
    if (flag.m_finishing != 0)
        this->m_type.m_storage = 103;
}
}   // namespace f4m_141f42d80

// @f4 0x141f42df0
// hkbAlignBoneModifier::operator delete   hkbalignbonemodifier.h:22
namespace f4m_141f42e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAlignBoneModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f42e00

// @f4 0x141f42e60
// hkbAlignBoneModifier::`scalar deleting destructor'
namespace f4m_141f42e70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f42e70(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f42e70
