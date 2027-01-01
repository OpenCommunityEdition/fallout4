#include "f4_common.h"
#include <stdint.h>

// @f4 0x14244eac0
// Scaleform::Render::MaskEffect::MaskEffect   render_cacheeffect.cpp:172
namespace f4m_14244ead0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
    void* m98;
    void* ma0;
    int ma8;
    uint8_t padac[0x4];
    void* mb0;
    void* mb8;
    void* mc0;
    unsigned char mc8;
    uint8_t padc9[0x7];
    void* md0;
    int md8;
    uint8_t paddc[0x4];
    void* me0;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char DAT_143029ce0[];
extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];
Object2* Render_SortKey_ctor(void*, int);

Object* Render_MaskEffect_ctor(Object* apArg1, void* apArg2, int apArg3, Object5* apArg4, void* apArg5)
{
    StackObj20 tmp;
    void* next = apArg5;
    (&apArg1->m8)[0] = next;
    (&apArg1->m0)[0] = (void*)DAT_143029ce0;
    int zero = 0;
    (&apArg1->m10)[0] = zero;
    Object2* result = Render_SortKey_ctor(&tmp, zero);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = Render_SortKey_ctor(&tmp, zero + 1);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = Render_SortKey_ctor(&tmp, zero + 2);
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = (&result7->m0)[0];
    void* value10b = result7->m8;
    apArg1->mb8 = value10b;
    ((Object3*)apArg1->mb0)->vf1(value10b);
    apArg1->mc0 = 0;
    apArg1->md0 = apArg2;
    apArg1->mc8 = 0;
    tmp.m0->vf2(tmp.m8);
    apArg1->md8 = apArg3;
    void* matrix = apArg4->m0;
    (&apArg1->me0)[0] = matrix;
    if (matrix != (void*)MatrixPoolImpl_HMatrix_NullHandle)
    {
        ++((Object7*)(*(void**)matrix))->m8;
    }
    return apArg1;
}
}   // namespace f4m_14244ead0

// @f4 0x14244ec40
// Scaleform::Render::ProjectionMatrix3DEffect::ProjectionMatrix3DEffect   render_cacheeffect.cpp:569
namespace f4m_14244ec50 {
extern uint8_t* DAT_143029da0;
uint64_t Render_SortKey_ctor_2(uint8_t *, uint32_t, uint8_t *);

uint8_t * Render_ProjectionMatrix3DEffect_ctor(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    int64_t *v1;
    uint64_t v2;
    uint64_t *v3;
    struct { int64_t *f0; uint64_t f1; } m_s18;

    *(uint8_t **)(self + 8) = a3;
    *(uint8_t ***)self = &DAT_143029da0;
    *(uint32_t *)(self + 0x10) = 0;
    v3 = (uint64_t *)Render_SortKey_ctor_2((uint8_t *)&m_s18.f0,0xc,*(uint8_t **)(a2 + 8));
    *(uint64_t *)(self + 0x18) = 0;
    *(uint64_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0x28) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x30) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x38) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x40) = 0;
    *(uint8_t **)(self + 0x50) = a1;
    self[0x48] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    v3 = (uint64_t *)Render_SortKey_ctor_2((uint8_t *)&m_s18.f0,0xd,(uint8_t *)0x0);
    *(uint64_t *)(self + 0x58) = 0;
    *(uint64_t *)(self + 0x60) = 0;
    *(uint32_t *)(self + 0x68) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x70) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x78) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x80) = 0;
    *(uint8_t **)(self + 0x90) = a1;
    self[0x88] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    return self;
}
}   // namespace f4m_14244ec50

// @f4 0x14244ed20
// Scaleform::Render::UserDataEffect::UserDataEffect   render_cacheeffect.cpp:608
namespace f4m_14244ed30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char DAT_143029dd0[];
Object2* Render_SortKey_ctor_3(void*, int, void*);

Object* Render_UserDataEffect_ctor(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4)
{
    StackObj20 tmp;
    apArg1->m0 = DAT_143029dd0;
    apArg1->m8 = apArg4;
    apArg1->m10 = 0;
    int zero = 0;
    Object2* result = Render_SortKey_ctor_3(&tmp, zero + 14, 0);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = Render_SortKey_ctor_3(&tmp, zero + 15, 0);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = Render_SortKey_ctor_3(&tmp, zero + 14, apArg3->m8);
    result7->m0->vf1(result7->m8);
    apArg1->m30->vf2(apArg1->m38);
    apArg1->m30 = (Object6*)(&result7->m0)[0];
    apArg1->m38 = (&result7->m8)[0];
    tmp.m0->vf2(tmp.m8);
    return apArg1;
}
}   // namespace f4m_14244ed30

// @f4 0x14244f030
// Scaleform::Render::CacheEffectChain::~CacheEffectChain   render_cacheeffect.cpp:69
namespace f4m_14244f040 {
class VirtualObject
{
public:
    virtual void unknown000(int value);

    VirtualObject* next;
};

struct ObjectList
{
    VirtualObject* head;
};

void Render_CacheEffectChain_dtor(ObjectList* root)
{
    VirtualObject* object = root->head;
    while (object)
    {
        VirtualObject* current = object;
        object = object->next;
        current->unknown000(1);
    }
}
}   // namespace f4m_14244f040

// @f4 0x14244f4b0
// Scaleform::Render::BlendModeEffect::`scalar deleting destructor'
namespace f4m_14244f4c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_BlendModeEffect_dtor(void* apThis);

void* Render_BlendModeEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_BlendModeEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f4c0

// @f4 0x14244f4f0
// Scaleform::Render::CacheEffect::`scalar deleting destructor'
namespace f4m_14244f500 {
extern "C" void* DAT_143029cb0;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Render_CacheEffect_scalar_deleting_destructor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_143029cb0;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_14244f500

// @f4 0x14244f530
// Scaleform::Render::FilterEffect::`scalar deleting destructor'
namespace f4m_14244f540 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_FilterEffect_dtor(void* apThis);

void* Render_FilterEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_FilterEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f540

// @f4 0x14244f570
// Scaleform::Render::MaskEffect::`scalar deleting destructor'
namespace f4m_14244f580 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_MaskEffect_dtor(void* apThis);

void* Render_MaskEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_MaskEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f580

// @f4 0x14244f5b0
// Scaleform::Render::ProjectionMatrix3DEffect::`scalar deleting destructor'
namespace f4m_14244f5c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_ProjectionMatrix3DEffect_dtor(void* apThis);

void* Render_ProjectionMatrix3DEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_ProjectionMatrix3DEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f5c0

// @f4 0x14244f5f0
// Scaleform::Render::UserDataEffect::`scalar deleting destructor'
namespace f4m_14244f600 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_UserDataEffect_dtor(void* apThis);

void* Render_UserDataEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_UserDataEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f600

// @f4 0x14244f630
// Scaleform::Render::ViewMatrix3DEffect::`scalar deleting destructor'
namespace f4m_14244f640 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_ViewMatrix3DEffect_dtor(void* apThis);

void* Render_ViewMatrix3DEffect_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_ViewMatrix3DEffect_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f640

// @f4 0x14244f670
// Scaleform::Render::BlendModeEffect::ChainNext   render_cacheeffect.cpp:337
namespace f4m_14244f680 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f680
{
    Node_14244f680* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f680
{
    Node_14244f680* head;  // 0x00
    Node_14244f680* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f680
{
    void Render_BlendModeEffect_ChainNext(List_14244f680* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f680  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f680  last;  // 0x58
};

void Object_14244f680::Render_BlendModeEffect_ChainNext(List_14244f680* list)
{
    Node_14244f680* b = &last;
    Node_14244f680* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f680

// @f4 0x14244f6c0
// Scaleform::Render::FilterEffect::ChainNext   render_cacheeffect.cpp:474
namespace f4m_14244f6d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, FilterEffect::ChainNext
// src: PC_PDB_2019 0x14244f6d0
namespace Scaleform { namespace Render {

typedef void* SortKeyData;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

enum { Range_Invalid = 0x80000000 };

class BundleEntry;

class BundleEntryRange
{
public:
    BundleEntry* GetFirst() const   { return pFirst; }
    BundleEntry* GetLast() const    { return pLast; }
    unsigned     GetLength() const  { return (unsigned)(Length & ~Range_Invalid); }
    void Init(BundleEntry* first, BundleEntry* last, UInt32 length)
    {
        pFirst = first;
        pLast = last;
        Length = length;
    }
private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    UInt32       Length;
};

class SortKey
{
protected:
    void*       pImpl;
    SortKeyData Data;
public:
    SortKeyData GetData() const { return Data; }
};

class BundleEntry
{
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    void*         pBundle;
    bool          Removed;
    void*         pSourceNode;

    void     SetNextPattern(BundleEntry* nextPattern) { pNextPattern = nextPattern; }
    BundleEntry* GetNextPattern() const               { return pNextPattern; }
};

class FilterSet
{
public:
    bool IsContributing() const;
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0) = 0;
    inline void ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry);
protected:
    CacheEffect* pNext;
    UInt32       Length;
};

inline void CacheEffect::ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry)
{
    StartEntry.SetNextPattern(chain->GetFirst());
    StartEntry.pChain = 0;
    StartEntry.ChainHeight = 0;

    chain->GetLast()->SetNextPattern(&EndEntry);
    EndEntry.pChain = 0;
    EndEntry.ChainHeight = 0;

    Length = chain->GetLength() + 2;
    chain->Init(&StartEntry, &EndEntry, Length);
}

class FilterEffect : public CacheEffect
{
public:
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0);
private:
    bool            Contributing;
    BundleEntry     StartEntry;
    BundleEntry     EndEntry;
    char            BoundsMatrix[8];
};

void FilterEffect::ChainNext(BundleEntryRange* chain, BundleEntryRange*)
{
    // If the filter does not contribute visually, then don't insert it into the chain
    const FilterSet* filters = (const FilterSet*)this->StartEntry.Key.GetData();

    Contributing = filters && filters->IsContributing();

    if ( Contributing )
    {
        CacheEffect::ChainNextDefault(chain, StartEntry, EndEntry);
    }
    else
    {
        // Chain is unmodified (filter had no effect)
        StartEntry.SetNextPattern(chain->GetFirst());
        EndEntry.SetNextPattern(chain->GetLast());
        Length = chain->GetLength();
    }
}

}}
}   // namespace f4m_14244f6d0

// @f4 0x14244f770
// Scaleform::Render::MaskEffect::ChainNext   render_cacheeffect.cpp:234
namespace f4m_14244f780 {
void Render_MaskEffect_ChainNext(int64_t argument1,int64_t *argument2,uint64_t *argument3)



{

  uint64_t value1;

  int64_t value2;

  int value3;

  

  if (((*(int *)(argument1 + 0xd8) != 0) && (argument3 != (uint64_t *)0x0)) &&

     ((*(uint32_t *)(argument3 + 2) & 0x7fffffff) != 0)) {

    value1 = *argument3;

    *(uint64_t *)(argument1 + 0x20) = 0;

    *(uint16_t *)(argument1 + 0x28) = 0;

    *(uint64_t *)(argument1 + 0x18) = value1;

    *(int64_t **)argument3[1] = (int64_t *)(argument1 + 0x58);

    value2 = *argument2;

    *(uint64_t *)(argument1 + 0x60) = 0;

    *(uint16_t *)(argument1 + 0x68) = 0;

    *(int64_t *)(argument1 + 0x58) = value2;

    *(int64_t *)argument2[1] = argument1 + 0x98;

    *(uint64_t *)(argument1 + 0xa0) = 0;

    *(uint16_t *)(argument1 + 0xa8) = 0;

    value3 = (*(uint32_t *)(argument3 + 2) & 0x7fffffff) + 3 + (*(uint32_t *)(argument2 + 2) & 0x7fffffff);

    *(int *)(argument1 + 0x10) = value3;

    *argument2 = argument1 + 0x18;

    argument2[1] = argument1 + 0x98;

    *(int *)(argument2 + 2) = value3;

    return;

  }

  *(uint64_t *)(argument1 + 0x18) = 0;

  *(int64_t *)(argument1 + 0x58) = *argument2;

  *(int64_t *)(argument1 + 0x98) = argument2[1];

  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 2) & 0x7fffffff;

  return;

}
}   // namespace f4m_14244f780

// @f4 0x14244f840
// Scaleform::Render::ProjectionMatrix3DEffect::ChainNext   render_cacheeffect.cpp:585
namespace f4m_14244f850 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f850
{
    Node_14244f850* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f850
{
    Node_14244f850* head;  // 0x00
    Node_14244f850* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f850
{
    void Render_ProjectionMatrix3DEffect_ChainNext(List_14244f850* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f850  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f850  last;  // 0x58
};

void Object_14244f850::Render_ProjectionMatrix3DEffect_ChainNext(List_14244f850* list)
{
    Node_14244f850* b = &last;
    Node_14244f850* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f850

// @f4 0x14244f890
// Scaleform::Render::UserDataEffect::ChainNext   render_cacheeffect.cpp:624
namespace f4m_14244f8a0 {
// A singly linked list node with a link to the next node and two cleared state fields.
struct LinkNode
{
    LinkNode* next;
    void* data;
    uint16_t state;
};

// A list with its first and last node; the top bit of the count is a flag kept separately.
struct LinkList
{
    LinkNode* head;
    LinkNode* tail;
    uint32_t count;
};

// An object that brackets a list with a node in front of it and a node behind it.
struct BracketedList
{
    void* vtable;
    void* owner;
    uint32_t count;
    LinkNode front;
    void* firstItem;
    void* lastItem;
    void* current;
    void* userData;
    void* context;
    LinkNode back;

    void Render_UserDataEffect_ChainNext(LinkList* list);
};

// Puts this object's front node before the list's head and its back node after the list's tail.
void BracketedList::Render_UserDataEffect_ChainNext(LinkList* list)
{
    LinkNode* last = &back;
    LinkNode* first = &front;
    first->next = list->head;
    first->data = 0;
    first->state = 0;
    list->tail->next = last;
    last->data = 0;
    last->state = 0;
    uint32_t total = (list->count & 0x7FFFFFFF) + 2;
    count = total;
    list->head = first;
    list->tail = last;
    list->count = total;
}
}   // namespace f4m_14244f8a0

// @f4 0x14244f8e0
// Scaleform::Render::ViewMatrix3DEffect::ChainNext   render_cacheeffect.cpp:546
namespace f4m_14244f8f0 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f8f0
{
    Node_14244f8f0* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f8f0
{
    Node_14244f8f0* head;  // 0x00
    Node_14244f8f0* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f8f0
{
    void Render_ViewMatrix3DEffect_ChainNext(List_14244f8f0* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f8f0  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f8f0  last;  // 0x58
};

void Object_14244f8f0::Render_ViewMatrix3DEffect_ChainNext(List_14244f8f0* list)
{
    Node_14244f8f0* b = &last;
    Node_14244f8f0* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f8f0

// @f4 0x14244f930
// Scaleform::Render::CacheEffect::ChainNextDefault   render_cacheeffect.cpp:28
namespace f4m_14244f940 {
struct Node {
    Node* unknown000;
    uint64_t unknown008;
    uint16_t unknown010;
};

struct Container {
    Node* unknown000;
    Node* unknown008;
    uint32_t unknown010;
};

struct Result {
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

void Render_CacheEffect_ChainNextDefault(Result* out, Container* source, Node* dest, Node* value)
{
    dest->unknown000 = source->unknown000;
    dest->unknown008 = 0;
    dest->unknown010 = 0;
    source->unknown008->unknown000 = value;
    value->unknown008 = 0;
    value->unknown010 = 0;
    uint32_t count = source->unknown010;
    count &= 0x7FFFFFFFu;
    count += 2;
    out->unknown010 = count;
    source->unknown000 = dest;
    source->unknown008 = value;
    source->unknown010 = count;
}
}   // namespace f4m_14244f940

// @f4 0x14244f970
// Scaleform::Render::SortKey::GetData   render_bundle.h:242
namespace f4m_14244f980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_SortKey_GetData(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14244f980

// @f4 0x14244f980
// Scaleform::Render::BundleEntry::GetNextPattern   render_bundle.h:363
namespace f4m_14244f990 {
__int64 Render_BundleEntry_GetNextPattern(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14244f990

// @f4 0x14244f990
// Scaleform::Render::BlendModeEffect::GetRange   render_cacheeffect.cpp:342
namespace f4m_14244f9a0 {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x40];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	Member58_Object k58;
};

struct Arg1
{
	void* p0;
	void* p8;
	unsigned int u10;
};



void Render_BlendModeEffect_GetRange(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u10;
	apArg1->p0 = &apThis->k18;
	apArg1->u10 = v0;
	apArg1->p8 = &apThis->k58;
}
}   // namespace f4m_14244f9a0

// @f4 0x14244f9b0
// Scaleform::Render::FilterEffect::GetRange   render_cacheeffect.cpp:494
namespace f4m_14244f9c0 {
uint64_t Render_FilterEffect_GetRange(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg2) = arg1 + 0x20;
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = arg1 + 0x60;
        return arg1 + 0x60;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value2;
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value3;
    return value4;
}
}   // namespace f4m_14244f9c0

// @f4 0x14244f9f0
// Scaleform::Render::MaskEffect::GetRange   render_cacheeffect.cpp:267
namespace f4m_14244fa00 {
namespace Scaleform {
template <class T> class Ptr {
public:
    ~Ptr();

private:
    T* pObject;
};

namespace Render {
class HAL;
class State;
class Bundle;
class TreeCacheNode;
struct SortKeyInterface;
enum StateType : int;
enum MaskEffectState : int;

class SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

class BundleEntry {
public:
    bool HasNextPattern() const { return pNextPattern != nullptr; }
    BundleEntry* GetNextPattern() const { return pNextPattern; }

private:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    SortKey Key;
    Ptr<Bundle> pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;
};

class BundleEntryRange {
public:
    void Init(BundleEntry* first, BundleEntry* last, uint32_t length) {
        pFirst = first;
        pLast = last;
        Length = length;
    }

private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffect {
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    virtual TreeCacheNode* GetSourceNode() const = 0;
    virtual bool Update(HAL*, const State*) = 0;
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*) = 0;
    virtual void GetRange(BundleEntryRange*) = 0;

protected:
    CacheEffect* pNext;
    uint32_t Length;
};

namespace MatrixPoolImpl {
struct EntryHandle;
}

class HMatrix {
    MatrixPoolImpl::EntryHandle* pHandle;
};

class MaskEffect : public CacheEffect {
public:
    BundleEntry StartEntry, EndEntry, PopEntry;
    MaskEffectState MES;
    HMatrix BoundsMatrix;

    virtual StateType GetType() const;
    virtual TreeCacheNode* GetSourceNode() const;
    virtual bool Update(HAL*, const State*);
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*);
    virtual void GetRange(BundleEntryRange* result);
};

// src: PC_PDB_2019 0x14244fa00
void MaskEffect::GetRange(BundleEntryRange* result) {
    if (StartEntry.HasNextPattern())
        result->Init(&StartEntry, &PopEntry, Length);
    else
        result->Init(EndEntry.GetNextPattern(), PopEntry.GetNextPattern(), Length);
}
}
}
}   // namespace f4m_14244fa00

// @f4 0x14244fa30
// Scaleform::Render::ProjectionMatrix3DEffect::GetRange   render_cacheeffect.cpp:590
namespace f4m_14244fa40 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void Render_ProjectionMatrix3DEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void Render_ProjectionMatrix3DEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa40

// @f4 0x14244fa50
// Scaleform::Render::UserDataEffect::GetRange   render_cacheeffect.cpp:629
namespace f4m_14244fa60 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void Render_UserDataEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void Render_UserDataEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa60

// @f4 0x14244fa70
// Scaleform::Render::ViewMatrix3DEffect::GetRange   render_cacheeffect.cpp:551
namespace f4m_14244fa80 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void Render_ViewMatrix3DEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void Render_ViewMatrix3DEffect_GetRange(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa80

// @f4 0x14244fa90
// Scaleform::Render::BlendModeEffect::GetSourceNode   render_cacheeffect.h:192
namespace f4m_14244faa0 {
struct UnkObject {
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
    void* unk50;
};

void* Render_BlendModeEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244faa0

// @f4 0x14244faa0
// Scaleform::Render::FilterEffect::GetSourceNode   render_cacheeffect.h:214
namespace f4m_14244fab0 {
struct UnkObject {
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
    void* unk58;
};

void* Render_FilterEffect_GetSourceNode(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14244fab0

// @f4 0x14244fab0
// Scaleform::Render::MaskEffect::GetSourceNode   render_cacheeffect.h:171
namespace f4m_14244fac0 {
struct UnkObject {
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
    void* unk50;
};

void* Render_MaskEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fac0

// @f4 0x14244fac0
// Scaleform::Render::ProjectionMatrix3DEffect::GetSourceNode   render_cacheeffect.h:258
namespace f4m_14244fad0 {
struct UnkObject {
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
    void* unk50;
};

void* Render_ProjectionMatrix3DEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fad0

// @f4 0x14244fad0
// Scaleform::Render::UserDataEffect::GetSourceNode   render_cacheeffect.h:274
namespace f4m_14244fae0 {
struct UnkObject {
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
    void* unk50;
};

void* Render_UserDataEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fae0

// @f4 0x14244fae0
// Scaleform::Render::ViewMatrix3DEffect::GetSourceNode   render_cacheeffect.h:237
namespace f4m_14244faf0 {
struct UnkObject {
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
    void* unk50;
};

void* Render_ViewMatrix3DEffect_GetSourceNode(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244faf0

// @f4 0x14244faf0
// Scaleform::Render::BlendModeEffect::GetType   render_cacheeffect.h:191
namespace f4m_14244fb00 {
// Returns the fixed value 0x1; what the value means is not known yet.
int Render_BlendModeEffect_GetType()
{
    return 0x1;
}
}   // namespace f4m_14244fb00

// @f4 0x14244fb00
// Scaleform::Render::FilterEffect::GetType   render_cacheeffect.h:213
namespace f4m_14244fb10 {
// Returns the fixed value 0x3; what the value means is not known yet.
int Render_FilterEffect_GetType()
{
    return 0x3;
}
}   // namespace f4m_14244fb10

// @f4 0x14244fb10
// Scaleform::Render::MaskEffect::GetType   render_cacheeffect.h:170
namespace f4m_14244fb20 {
// Returns the fixed value 0x4; what the value means is not known yet.
int Render_MaskEffect_GetType()
{
    return 0x4;
}
}   // namespace f4m_14244fb20

// @f4 0x14244fb20
// Scaleform::Render::ProjectionMatrix3DEffect::GetType   render_cacheeffect.h:257
namespace f4m_14244fb30 {
// Returns the fixed value 0x6; what the value means is not known yet.
int Render_ProjectionMatrix3DEffect_GetType()
{
    return 0x6;
}
}   // namespace f4m_14244fb30

// @f4 0x14244fb30
// Scaleform::Render::UserDataEffect::GetType   render_cacheeffect.h:273
namespace f4m_14244fb40 {
// Returns the fixed value 0x7; what the value means is not known yet.
int Render_UserDataEffect_GetType()
{
    return 0x7;
}
}   // namespace f4m_14244fb40

// @f4 0x14244fb40
// Scaleform::Render::ViewMatrix3DEffect::GetType   render_cacheeffect.h:236
namespace f4m_14244fb50 {
// Returns the fixed value 0x5; what the value means is not known yet.
int Render_ViewMatrix3DEffect_GetType()
{
    return 0x5;
}
}   // namespace f4m_14244fb50

// @f4 0x14244fb50
// Scaleform::Render::MatrixPoolImpl::HMatrix::GetUserDataFloat   render_matrixpool.h:382
namespace f4m_14244fb60 {
// addr: 0x14214d4b0
// src: reasoned

struct DataA_14214d4b0
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB_14214d4b0
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder_14214d4b0
{
    DataA_14214d4b0* data;
};

extern uint8_t DAT_143872fd3[];

void* MatrixPoolImpl_HMatrix_GetUserDataFloat(Holder_14214d4b0** holder)
{
    DataA_14214d4b0* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB_14214d4b0* other = (DataB_14214d4b0*)data;
    uint32_t entry = DAT_143872fd3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace f4m_14244fb60

// @f4 0x14244fb90
// Scaleform::Render::BundleEntryRange::Init   render_bundle.h:444
namespace f4m_14244fba0 {
// src: reasoned
struct Triple_14244fba0
{
    void Render_BundleEntryRange_Init(void* a, void* b, uint32_t c);

    void*    first;  // 0x00
    void*    second; // 0x08
    uint32_t third;  // 0x10
};

// Sets all three fields.
void Triple_14244fba0::Render_BundleEntryRange_Init(void* a, void* b, uint32_t c)
{
    first = a;
    second = b;
    third = c;
}
}   // namespace f4m_14244fba0

// @f4 0x14244fba0
// Scaleform::Render::StateBag::IsEmpty   render_statebag.h:256
namespace f4m_14244fbb0 {
struct Object_14244fbb0
{
    bool Render_StateBag_IsEmpty() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_14244fbb0::Render_StateBag_IsEmpty() const
{
    return value == NULL;
}
}   // namespace f4m_14244fbb0

// @f4 0x14244fbb0
// Scaleform::Render::BundleEntry::SetNextPattern   render_bundle.h:361
namespace f4m_14244fbc0 {
struct Object_14244fbc0
{
    uint64_t value; // 0x00
};

// Sets the 64-bit field at offset 0x0.
void Render_BundleEntry_SetNextPattern(Object_14244fbc0* object, uint64_t value)
{
    object->value = value;
}
}   // namespace f4m_14244fbc0

// @f4 0x14244fbc0
// Scaleform::Render::MatrixPoolImpl::HMatrix::SetUserDataFloat   render_matrixpool.h:347
namespace f4m_14244fbd0 {
void MatrixPoolImpl_HMatrix_SetUserData(void* a, void* b, uint64_t bytes);

// Reasoned: MatrixPoolImpl_HMatrix_SetUserData for a count of 32-bit items.
void MatrixPoolImpl_HMatrix_SetUserDataFloat(void* a, void* b, uint64_t count)
{
    MatrixPoolImpl_HMatrix_SetUserData(a, b, count * 4);
}
}   // namespace f4m_14244fbd0

// @f4 0x142450300
// Scaleform::Render::BlendModeEffect::UpdateCxform   render_cacheeffect.cpp:313
namespace f4m_142450310 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void MatrixPoolImpl_HMatrix_SetCxform(void*);

void Render_BlendModeEffect_UpdateCxform(Object* apArg1)
{
    MatrixPoolImpl_HMatrix_SetCxform(&apArg1->m98);
}
}   // namespace f4m_142450310

// @f4 0x142450310
// Scaleform::Render::FilterEffect::UpdateCxform   render_cacheeffect.cpp:454
namespace f4m_142450320 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

void MatrixPoolImpl_HMatrix_SetCxform(void*);

void Render_FilterEffect_UpdateCxform(Object* apArg1)
{
    MatrixPoolImpl_HMatrix_SetCxform(&apArg1->ma0);
}
}   // namespace f4m_142450320

// @f4 0x142450320
// Scaleform::Render::CacheEffectChain::UpdateEffects   render_cacheeffect.cpp:81
namespace f4m_142450330 {
// src: PC_PDB_2019 0x142450330 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Entry;
            struct SnapshotPage;

            // src: PDB 1.10.155 (slots, layout)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual void unknownVirtual008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();

                uint8_t unknown008[0x8];
            };

            // src: PDB 1.10.155 (layout, GetDisplayDataBase)
            class Entry
            {
            public:
                inline const EntryData* GetDisplayDataBase() const;

                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (base, members, GetCleanData)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                // the lowest bit of an item marks it destroyed
                EntryData* GetCleanData(unsigned int index) { return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1); }

                uint8_t unknown010[0x8];
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                uint8_t unknown010[0x10];
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                // entry pages are 4 KB aligned: the page is the entry's address rounded down
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)((unsigned __int64)pentry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const { return EntryRef(this).GetDisplayData(); }
        }

        class State;
        class TreeCacheNode;
        class TreeCacheRoot;

        // src: PDB 1.10.155 (enum)
        enum StateType
        {
        };

        // src: PDB 1.10.155 (members)
        class StateData
        {
        public:
            union
            {
                unsigned __int64 ArraySize;
                uint8_t unknown000[0x8];
            };
            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, IsEmpty, GetState)
        class StateBag : private StateData
        {
        public:
            bool IsEmpty() const { return ArraySize == 0; }
            const State* GetState(StateType state) const;
        };

        // src: PDB 1.10.155 (base, member, layout, GetDisplayData)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                uint8_t unknown010[0x30];
                StateBag States;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (slots, member)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;
            virtual TreeCacheNode* unknown010() const = 0;
            virtual bool Update(const State* state) = 0;

            CacheEffect* pNext;
        };

        // src: PDB 1.10.155 (members)
        struct ChainOrderRecord
        {
            StateType Type;
            unsigned int ChangeFlag;
            CacheEffect* (*Factory)(TreeCacheNode* node, const State* state, CacheEffect* next);
        };

        // the effect kinds in the order they apply, each with its change flag and factory
        extern ChainOrderRecord Scaleform_Render_ChainOrderSequence[6];

        // src: PDB 1.10.155 (members)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            uint8_t unknown008[0x10];
            TreeCacheRoot* pRoot;
            TreeNode* pNode;
        };

        // src: PDB 1.10.155 (member, UpdateEffects)
        class CacheEffectChain
        {
        public:
            bool UpdateEffects(TreeCacheNode* node, unsigned int changeFlags);

            CacheEffect* pEffect;
        };

        bool CacheEffectChain::UpdateEffects(TreeCacheNode* node, unsigned int changeFlags)
        {
            bool parentChanged = false;

            if (!node->pNode)
            {
                return false;
            }
            const StateBag& states = node->pNode->GetDisplayData()->States;

            // walk the effects in table order: update, remove or create each kind
            CacheEffect** link = &pEffect;
            CacheEffect* effect = pEffect;

            if (!effect && states.IsEmpty())
            {
                return false;
            }

            for (unsigned __int64 i = 0; i < sizeof(Scaleform_Render_ChainOrderSequence) / sizeof(Scaleform_Render_ChainOrderSequence[0]); i++)
            {
                ChainOrderRecord& record = Scaleform_Render_ChainOrderSequence[i];

                if (effect && effect->GetType() == record.Type)
                {
                    CacheEffect* next = effect->pNext;

                    if (changeFlags & record.ChangeFlag)
                    {
                        const State* state = states.GetState(record.Type);
                        if (!state)
                        {
                            // its state is gone: the effect goes
                            delete effect;
                            *link = next;
                            parentChanged = true;
                            effect = next;
                            continue;
                        }

                        parentChanged |= effect->Update(state);
                    }
                    link = &effect->pNext;
                    effect = next;
                }
                else if (changeFlags & record.ChangeFlag)
                {
                    // no effect of this kind yet: one is made if the state is there
                    const State* state = states.GetState(record.Type);
                    if (state)
                    {
                        CacheEffect* created = record.Factory(node, state, effect);
                        if (created)
                        {
                            *link = created;
                            link = &created->pNext;
                        }
                    }
                }
            }

            return parentChanged;
        }
    }
}
}   // namespace f4m_142450330

// @f4 0x1424504b0
// Scaleform::Render::BlendModeEffect::UpdateMatrix   render_cacheeffect.cpp:304
namespace f4m_1424504c0 {
extern "C" void MatrixPoolImpl_HMatrix_SetMatrix2D(void* param_rcx);

bool Render_BlendModeEffect_UpdateMatrix(void* param_rcx)
{
    MatrixPoolImpl_HMatrix_SetMatrix2D((uint8_t*)param_rcx + 0x98);
    return true;
}
}   // namespace f4m_1424504c0

// @f4 0x142450ad0
// Scaleform::Render::MaskEffect::UpdateMatrix   render_cacheeffect.cpp:177
namespace f4m_142450ae0 {
struct Sub_142450ae0 {
    char data[8];
};

struct Obj_142450ae0 {
    char pad[0xd8];
    int value;
    char pad2[4];
    Sub_142450ae0 sub;
};

void MatrixPoolImpl_HMatrix_SetMatrix2D(Sub_142450ae0* sub, void* arg);

bool Render_MaskEffect_UpdateMatrix(Obj_142450ae0* self, int expected, void* arg)
{
    MatrixPoolImpl_HMatrix_SetMatrix2D(&self->sub, arg);
    return expected != self->value;
}
}   // namespace f4m_142450ae0

// @f4 0x142450b10
// Scaleform::Render::UserDataEffect::rebuildBundles   render_cacheeffect.cpp:641
namespace f4m_142450b20 {
struct Pair_142450b20
{
    void* first;
    void* second;
};

struct VTable_142450b20
{
    void* unk00;
    void (*unk08)(void*, void*);
    void (*unk10)(void*, void*);
};

struct Source_142450b20
{
    uint64_t unk00;
    Pair_142450b20* pair;
};

struct Owner_142450b20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Pair_142450b20 stored;
};

Pair_142450b20* Render_SortKey_ctor_3(void* buffer, uint32_t code, void* value);

void Render_UserDataEffect_rebuildBundles(Owner_142450b20* owner, Source_142450b20* source)
{
    void* buffer[2];
    Pair_142450b20* pair = Render_SortKey_ctor_3(buffer, 14, source->pair);

    VTable_142450b20* sourceVtable = *(VTable_142450b20**)pair->first;
    void* sourceArg = pair->second;
    sourceVtable->unk08(pair->first, sourceArg);

    VTable_142450b20* ownerVtable = *(VTable_142450b20**)owner->stored.first;
    ownerVtable->unk10(owner->stored.first, owner->stored.second);

    owner->stored.first = pair->first;
    owner->stored.second = pair->second;

    VTable_142450b20* finalVtable = *(VTable_142450b20**)buffer[0];
    finalVtable->unk10(buffer[0], buffer[1]);
}
}   // namespace f4m_142450b20

// @f4 0x142450b80
// Scaleform::Render::CacheEffectChain::updateBundleChain   render_cacheeffect.cpp:153
namespace f4m_142450b90 {
class ChainNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Visit(void* first, void* second);

    ChainNode* next;
};

// Visits the chain from its far end back to node.
void Render_CacheEffectChain_updateBundleChain(void* visitor, ChainNode* node, void* first, void* second) {
    if (node->next) {
        Render_CacheEffectChain_updateBundleChain(visitor, node->next, first, second);
    }
    node->Visit(first, second);
}
}   // namespace f4m_142450b90

// @f4 0x142b37f90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b37fa0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37fa0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37fa0
