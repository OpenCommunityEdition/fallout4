#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x141ee8e60
// hkbKeyframeBonesModifier::collectBindables   hkbkeyframebonesmodifier.cpp:60
namespace f4m_141ee8e70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x68];
    Object3* m68; // +0x68
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbKeyframeBonesModifier_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m68 != 0)
    {
        apArg1->m68->vf4(apArg2);
    }
}
}   // namespace f4m_141ee8e70

// @f4 0x141ee8ea0
// hkbKeyframeBonesModifier::activate   hkbkeyframebonesmodifier.cpp:72
namespace f4m_141ee8eb0 {
struct Object_141ee8eb0
{
    uint8_t unk00[0x22];
    uint8_t flag;        
    uint8_t unk23[0x30 - 0x23];
};

struct Owner_141ee8eb0
{
    uint8_t unk00[0x58];
    Object_141ee8eb0* items;   
    int count;                
};

void hkbKeyframeBonesModifier_activate(Owner_141ee8eb0* owner)
{
    for (int i = 0; i < owner->count; ++i)
        owner->items[i].flag = 0;
}
}   // namespace f4m_141ee8eb0

// @f4 0x141ee9390
// hkbKeyframeBonesModifier::cloneNode   hkbkeyframebonesmodifier.cpp:143
namespace f4m_141ee93a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbKeyframeBonesModifier_ctor(uint64_t, uint64_t);

void hkbKeyframeBonesModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbKeyframeBonesModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ee93a0

// @f4 0x141ee93e0
// hkbKeyframeBonesModifier::modify   hkbkeyframebonesmodifier.cpp:168
namespace f4m_141ee93f0 {
void hkbRagdollModifierUtils_keyframeBonesModifierModify(void*, void*, void*);

void hkbKeyframeBonesModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbRagdollModifierUtils_keyframeBonesModifierModify(apArg1, apArg3, apArg3);
}
}   // namespace f4m_141ee93f0

// @f4 0x141ee93f0
// hkbKeyframeBonesModifier::setKeyframedBone   hkbkeyframebonesmodifier.cpp:148
namespace f4m_141ee9400 {
// src: PC_PDB_2019 0x141ee9400
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
class hkMemoryAllocator;
extern "C" void hkArrayUtil_reserveMore(char* alloc, void* arr, int elem);

class hkBlockHeap {
public:
    virtual void v0();
    virtual void* blockAlloc(int bytes);
};
struct hkMemRouter { char pad[0x58]; hkBlockHeap* heap; };

struct hkArr { void* data; int size; unsigned int cap; hkArr() : data(0), size(0), cap(0x80000000) {} };
class hkRefBase {
public:
    virtual ~hkRefBase();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject();
    unsigned int refDword;
    int pad0;
    void* a;
    hkArr arrA;
    short e;
    hkRefBase() : refDword(0xffff0001), a(0), e(0) {}
};
class hkbBoneIndexArray : public hkRefBase {
public:
    hkbBoneIndexArray();
    virtual ~hkbBoneIndexArray();
    hkArr arr;
};
hkbBoneIndexArray::hkbBoneIndexArray() {}

class hkbKeyframeBonesModifier {
public:
    char pad[0x68];
    hkbBoneIndexArray* m_keyframedBonesList;
    void setKeyframedBone(int boneIndex);
};

void hkbKeyframeBonesModifier::setKeyframedBone(int boneIndex)
{
    if (!m_keyframedBonesList) {
        hkMemRouter* r = (hkMemRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = r->heap->blockAlloc(0x40);
        hkbBoneIndexArray* arr = mem ? new (mem) hkbBoneIndexArray() : (hkbBoneIndexArray*)mem;
        hkbBoneIndexArray* old = m_keyframedBonesList;
        if (old && old != arr && (short)(old->refDword >> 16)) {
            long cur, nxt;
            do {
                cur = old->refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&old->refDword, nxt, cur) != cur);
            if ((short)nxt == 0) old->deleteThisReferencedObject();
        }
        m_keyframedBonesList = arr;
    }
    hkbBoneIndexArray* l = m_keyframedBonesList;
    if (l->arr.size == (int)(l->arr.cap & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &l->arr, 2);
    ((short*)l->arr.data)[l->arr.size] = (short)boneIndex;
    ++l->arr.size;
}
}   // namespace f4m_141ee9400

// @f4 0x141ee9510
// hkbKeyframeBonesModifier::hkbKeyframeBonesModifier   hkbkeyframebonesmodifier.cpp:43
namespace f4m_141ee9520 {
// addr: 0x141ee9520
// src: RTTI (hkbKeyframeBonesModifier constructor)

struct hkFinishLoadedObjectFlag_141ee9520
{
    int flag;
};

extern "C" {
    void hkbNode_ctor(void* self, hkFinishLoadedObjectFlag_141ee9520 flag);
    extern const void* const DAT_142e9f6c8[];
}

struct KeyframeBonesModifier_141ee9520
{
    const void* vtable;
    char unk08[0x28];
    uint64_t unk30;
    char unk38[0x0b];
    uint8_t flags43;
};

KeyframeBonesModifier_141ee9520* hkbKeyframeBonesModifier_ctor_2(KeyframeBonesModifier_141ee9520* self, hkFinishLoadedObjectFlag_141ee9520 flag)
{
    hkbNode_ctor(self, flag);
    self->vtable = DAT_142e9f6c8;
    if (flag.flag != 0)
        self->flags43 = 0x4f;
    self->unk30 |= 1;
    return self;
}
}   // namespace f4m_141ee9520

// @f4 0x141ee98e0
// hkbKeyframeBonesModifier::`scalar deleting destructor'
namespace f4m_141ee98f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbKeyframeBonesModifier_dtor(void* self);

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

hkObj* target_141ee98f0(hkObj* self, uint32_t flags) {
    hkbKeyframeBonesModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ee98f0
