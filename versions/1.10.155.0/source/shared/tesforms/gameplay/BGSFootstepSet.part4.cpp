#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x1404aa6c0
// BGSFootstepSet::BGSFootstepSet   bgsfootstepset.cpp:25
namespace f4m_1404aa6d0 {
uint64_t TESForm_ctor();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char DAT_142c8f178[];

uint64_t BGSFootstepSet_ctor(uint64_t arg1)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8f178);
    uint64_t loopValue1 = arg1 + 0x20;
    uint32_t loopValue2 = 4;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x73;
    return arg1;
}
}   // namespace f4m_1404aa6d0

// @f4 0x1404aa730
// BGSFootstepSet::FindFootstep   bgsfootstepset.cpp:138
namespace f4m_1404aa740 {
// addr: 0x1404aa740
// src: public symbol (BGSFootstepSet::FindFootstep)

struct BSFixedString_1404aa740 {
    const void* pData;

    bool operator==(const BSFixedString_1404aa740& rhs) const { return pData == rhs.pData; }
};

class BGSFootstep_1404aa740 {
public:
    uint8_t base[0x20];
    BSFixedString_1404aa740 TagString;
    void* pImpactSet;
};

template <class T>
struct BSTArray_1404aa740 : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

class BGSFootstepSet_1404aa740 {
public:
    virtual ~BGSFootstepSet_1404aa740();
    BGSFootstep_1404aa740* BGSFootstepSet_FindFootstep(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const;

    uint8_t base[0x18];
    BSTArray_1404aa740<BGSFootstep_1404aa740*> EntriesA[5];
};

BGSFootstep_1404aa740* BGSFootstepSet_1404aa740::BGSFootstepSet_FindFootstep(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const
{
    BGSFootstep_1404aa740* result = nullptr;
    if (auiMode < 5) {
        const BSTArray_1404aa740<BGSFootstep_1404aa740*>& entries = EntriesA[auiMode];
        for (BGSFootstep_1404aa740* const& footstep : entries) {
            if (footstep && footstep->TagString == arTag) {
                result = footstep;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1404aa740

// @f4 0x1404aa790
// BGSFootstepSet::InitializeData   bgsfootstepset.cpp:31
namespace f4m_1404aa7a0 {
struct Object2_1404ab2f0;

extern const void* const DAT_142c8f178[];

struct Object_1404aa7a0;
void TESForm_ctor(void*);
void TESForm_dtor(void* object);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(Object2_1404ab2f0*);

struct Object2_1404aa7a0 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

struct Object_1404aa7a0 {
    const void* const* vtable;           
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint16_t unk18;                      
    uint8_t kind;                        
    Object2_1404aa7a0 arrays[5];           
};

void BGSFootstepSet_InitializeData()
{
    Object_1404aa7a0 object;
    TESForm_ctor((void*)&object);
    int count = 4;
    Object2_1404aa7a0* item = object.arrays;
    object.vtable = DAT_142c8f178;
    for (int i = count; i >= 0; --i)
    {
        BSTArrayHeapAllocator_ctor(&item->allocator);
        BSTArrayBase_ctor(&item->base);
        ++item;
    }
    object.kind = 0x73;
    Object2_1404aa7a0* tail = object.arrays + 5;
    for (int i = count; i >= 0; --i)
    {
        --tail;
        if (tail->allocator.data)
        {
            tail->allocator.Deallocate();
            tail->base.size = 0;
        }
        BSTArrayBase_dtor(&tail->base);
        BSTArrayHeapAllocator_dtor((Object2_1404ab2f0*)&tail->allocator);
    }
    TESForm_dtor(&object);
}
}   // namespace f4m_1404aa7a0

// @f4 0x1404aad80
// <lambda_37a9c43331a83d894e0fd8b2f3d41a58>::operator()   bgsfootstepset.cpp:118
namespace f4m_1404aad90 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436eee30[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESForm_GetFile(__int64, int);
void TESForm_AddCompileIndex(__int64, __int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

int lambda_37a9c433_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    int v_lh0;
    unsigned int v1006;
    __int64 v1011;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    unsigned int v1051;
    __int64 v1052;
    
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1069;
    __int64 v1070;
    unsigned int v1071;
    unsigned int v1076;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 t19;
    v1003 = (__int64)((__int64)(a0));
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1005 = (__int64)((__int64)(a1));
    v_lh0 = (int)((unsigned int)(a1));
    __int64 v1057;
    if ((unsigned int)(a1) != (unsigned int)0) {
        if (v1004 != (__int64)0) {
            v1006 = (unsigned int)((int)(-1));
            v1011 = (__int64)TESForm_GetFile((__int64)(v1004), (int)((int)(v1006)));
            v1020 = (__int64)((__int64)&v_lh0);
            v1021 = (__int64)(v1011);
            TESForm_AddCompileIndex((__int64)(v1020), (__int64)(v1021));
            v1035 = (unsigned int)(v_lh0);
            v1040 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1035)));
            v1049 = (__int64)((__int64)DAT_1436eee30);
            v1050 = (__int64)((__int64)DAT_1436cb140);
            v1051 = (unsigned int)((unsigned int)0);
            v1052 = (__int64)(v1040);
            v1057 = (__int64)RTDynamicCast((__int64)(v1052), (int)((int)(v1051)), (__int64)(v1050), (__int64)(v1049), (int)((int)0));
            v1005 = (__int64)(v1057);
            if (v1057 == (__int64)0) goto L1404aae49;
        }
    }
    v1066 = (__int64)(*(__int64*)((char*)(v1003)));
    v1067 = (__int64)((__int64)DAT_142c4a948);
    v1068 = (__int64)((__int64)&lframe);
    v1069 = (unsigned int)(*(int*)((char*)(v1066) + 8));
    v1070 = (__int64)(v1066 + (__int64)16);
    v1071 = (unsigned int)((int)8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1067);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1066);
    v1076 = (int)BSTArrayBase_AddUninitialized((__int64)(v1070), (__int64)(v1068), (int)((int)(v1069)), (int)((int)(v1071)));
    if (v1076 != (unsigned int)(-1)) {
        v1085 = (unsigned int)(v1076);
        v1086 = (__int64)(*(__int64*)((char*)(v1066)));
        t19 = (__int64)(v1085 << (int)3);
        v1087 = (__int64)(v1086 + t19);
        v1088 = (unsigned int)((int)1);
        if (v1087 == (__int64)0) {
          ;
      return (int)((int)(v1088));
        }
        *(__int64*)((char*)(v1087)) = (__int64)(v1005);
        return (int)((int)(v1088));
    }
    L1404aae49:;
    v1088 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1088));
}
}   // namespace f4m_1404aad90

// @f4 0x1404aaed0
// BSTArray<BGSFootstep *,BSTArrayHeapAllocator>::ForEach<<lambda_37a9c43331a83d894e0fd8b2f3d41a58> >   bstarray.h:700
namespace f4m_1404aaee0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404aaee0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// A game form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t aFormID);
};

// A footstep form.  src: PC_PDB_2019 BGSFootstep
class BGSFootstep : public TESForm {
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

class Unknown1404aaee0Array;

// The captures of the lambda: the array the resolved footsteps go to and the form whose file the ids come from.
struct Unknown1404aaee0Lambda {
    Unknown1404aaee0Array* pTarget;
    TESForm* pOwner;
};

// A BSTArray of footsteps on the heap allocator.  src: PC_PDB_2019 BSTArray<BGSFootstep*,BSTArrayHeapAllocator>
class Unknown1404aaee0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSFootstep** begin()
    {
        BGSFootstep** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSFootstep**>(data);
        }
        return first;
    }
    BGSFootstep** end()
    {
        BGSFootstep** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSFootstep**>(data) + size;
        }
        return last;
    }

    void Add(BGSFootstep* const& item)
    {
        Unknown1404aaee0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSFootstep*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSFootstep** slot = static_cast<BGSFootstep**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    // ForEach with the loader's lambda: turns each stored form id into its footstep and adds it to the target.
    BSContainer::ForEachResult BSTArray_ForEach(const Unknown1404aaee0Lambda& functor);
};

// src: PC_PDB_2019 0x1404aaee0
BSContainer::ForEachResult Unknown1404aaee0Array::BSTArray_ForEach(const Unknown1404aaee0Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSFootstep** it = begin(), **last = end(); it != last && result == BSContainer::kContinue; ++it) {
        BGSFootstep* pFootstep = *it;
        TESForm* pOwner = functor.pOwner;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pFootstep));
        if (formID && pOwner) {
            TESForm::AddCompileIndex(formID, pOwner->GetFile(-1));
            pFootstep = dynamic_cast<BGSFootstep*>(TESForm::GetFormByNumericID(formID));
            if (!pFootstep) {
                continue;
            }
        }
        functor.pTarget->Add(pFootstep);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_1404aaee0

// @f4 0x1404ab2e0
// BGSFootstepSet::~BGSFootstepSet
namespace f4m_1404ab2f0 {
struct Object_1404ab2f0;
struct Object2_1404ab2f0;

struct Object_1404ab2f0
{
    uint8_t pad0[0x98];
    unsigned char m98; 
};

struct Object2_1404ab2f0
{
    void* m0; 
    uint8_t pad8[0x8];
    int m10; 
};

void TESForm_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2_1404ab2f0*);
void BSTArrayHeapAllocator_dtor(Object2_1404ab2f0*);

void BGSFootstepSet_dtor(Object_1404ab2f0* apArg1)
{
    uint8_t* cur = (uint8_t*)&apArg1->m98;
    int cur2 = 4;
    do
    {
        cur -= 0x18;
        Object2_1404ab2f0* sub = (Object2_1404ab2f0*)cur;
        if (sub->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub);
            sub->m10 = 0;
        }
        BSTArrayBase_dtor(&sub->m10);
        BSTArrayHeapAllocator_dtor(sub);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    TESForm_dtor(apArg1);
}
}   // namespace f4m_1404ab2f0

// @f4 0x1404ab4b0
// BGSFootstepSet::`scalar deleting destructor'
namespace f4m_1404ab4c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSFootstepSet_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSFootstepSet_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSFootstepSet_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ab4c0

// @f4 0x1429cfcc0
// `anonymous namespace'::`dynamic initializer for 'sFootstepSetFactory''   bgsfootstepset.cpp:20
namespace f4m_1429cfcd0 {
extern void* sFootstepSetFactory_f;
extern void* DAT_142c8f428[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFootstepSetFactory();
int atexit_f(void (*apFunc)());

void init_sFootstepSetFactory()
{
	IFormFactory_RegisterFormFactory(0x73, &sFootstepSetFactory_f);
	sFootstepSetFactory_f = DAT_142c8f428;
	atexit_f(destroy_sFootstepSetFactory);
}
}   // namespace f4m_1429cfcd0
