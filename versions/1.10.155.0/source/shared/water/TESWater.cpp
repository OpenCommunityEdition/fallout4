#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <utility>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1407db440
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1407db450 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407db450

// @f4 0x1407db460
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1407db470 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407db470

// @f4 0x1407db4a0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1407db4b0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1407db4b0

// @f4 0x1407db4c0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_1407db4d0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1407db4d0

// @f4 0x1407db4f0
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_1407db500 {
// Reasoned: the absolute value of four floats (clears the sign bits).
__m128i hkMath_quadFabs(const __m128i& value)
{
    return _mm_srli_epi32(_mm_slli_epi32(value, 1), 1);
}
}   // namespace f4m_1407db500

// @f4 0x1407db510
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1407db520 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407db520

// @f4 0x1407db520
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407db530 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407db530

// @f4 0x1407db570
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407db580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407db580

// @f4 0x1407db5c0
// TESWaterObject::TESWaterObject   teswater.cpp:281
namespace f4m_1407db5d0 {
extern uint32_t NiRefObject_ms_uiObjects;
void NiPlane_ctor(void*) throw();
void BSTArrayHeapAllocator_ctor(void*) throw();
void BSTArrayBase_ctor(void*) throw();

class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}

    uint32_t m_uiRefCount;
};

struct Member10 {
    Member10() throw() {
        NiPlane_ctor(this);
    }
    uint64_t a;
    uint64_t b;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement((long*)&p->m_uiRefCount);
            }
            ptr = p;
            if (old) {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & old -> m_uiRefCount ) ;
                if ( fc_t1 == 0 ) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* ptr;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ObjArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor((uint8_t*)this + 0x10);
    }
};

class TESWaterObject : public NiRefObject {
public:
    TESWaterObject(NiRefObject* param) throw();

    Member10 m10;
    NiPointer<NiRefObject> m20;
    NiPointer<NiRefObject> m28;
    uint64_t m30;
    NiPointer<NiRefObject> m38;
    NiPointer<NiRefObject> m40;
    NiPointer<NiRefObject> m48;
    ObjArray m50;
    uint8_t m68;
};

TESWaterObject::TESWaterObject(NiRefObject* param) throw()
{
    m20 = param;
    m68 = 0;
    m30 = 0;
}
}   // namespace f4m_1407db5d0

// @f4 0x1407db680
// TESWaterObject::~TESWaterObject   teswater.cpp:288
namespace f4m_1407db690 {
// addr: 0x1407db690
// src: PC_PDB_2019 0x1407db690 (TESWaterObject::~TESWaterObject)
// src: reasoned from the member layout and the destructor order

// TESWaterObject vftable
extern void* DAT_142d02a88[];
// NiRefObject vftable
extern void* DAT_142c4cc38[];
// NiRefObject::ms_uiObjects
extern long NiRefObject_ms_uiObjects;

struct NiRefObject1407db690
{
    virtual ~NiRefObject1407db690();
    virtual void DeleteThis();

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long m_uiRefCount;
};

struct NiPointer1407db690
{
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject1407db690* m_pObject;
};

struct ShaderMaterial1407db690
{
    void* vtable;
    int iType;
};

struct BSWaterShaderMaterial1407db690;

struct TESWaterForm1407db690
{
    // TESWaterForm::SetWaterMaterial
    void TESWaterForm_SetWaterMaterial(BSWaterShaderMaterial1407db690* apMaterial);

    uint8_t unk000[0x1f8];
    ShaderMaterial1407db690* pMaterial;
};

struct BSTArray1407db690
{
    // BSTArray<NiPointer<BSMultiBoundAABB>>::~BSTArray
    void BSTArray_dtor();

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct TESWaterObject1407db690
{
    void TESWaterObject_dtor();

    void* vtable;
    long m_uiRefCount;
    float kWaterPlane[4];
    NiPointer1407db690 spWaterObject;
    NiPointer1407db690 spWaterRipples;
    TESWaterForm1407db690* pWaterType;
    NiPointer1407db690 spWaterReflections;
    NiPointer1407db690 spWaterNormals;
    NiPointer1407db690 spWaterDisplacement;
    BSTArray1407db690 kMultiBounds;
};

// Destructor: drops the water material, then releases the members in reverse order.
void TESWaterObject1407db690::TESWaterObject_dtor()
{
    vtable = DAT_142d02a88;
    if (pWaterType && pWaterType->pMaterial && pWaterType->pMaterial->iType == 2)
        pWaterType->TESWaterForm_SetWaterMaterial(0);

    kMultiBounds.BSTArray_dtor();

    spWaterDisplacement.Release();
    spWaterNormals.Release();
    spWaterReflections.Release();
    spWaterRipples.Release();
    spWaterObject.Release();

    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_1407db690

// @f4 0x1407db750
// TESWaterObject::SetPosition   teswater.cpp:303
namespace f4m_1407db760 {
uint64_t TESWaterDisplacement_SetPosition(uint64_t, uint64_t, uint64_t, uint64_t);

void TESWaterObject_SetPosition(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value101;
    const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value221 == 0)) {
        TESWaterDisplacement_SetPosition(value221, arg2, arg3, arg4);
    }
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value361 == 0)) {
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value361 + 0x20) = value451;
    }
}
}   // namespace f4m_1407db760

// @f4 0x1407db9a0
// TESWaterReflections::~TESWaterReflections   teswater.cpp:2591
namespace f4m_1407db9b0 {
// src: PC_PDB_2019 0x1407db9b0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d02aa0[];
extern uint8_t NiRefObject_ms_uiObjects[];

uint64_t TESWaterReflections_dtor(uint8_t* a0)
{
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d02aa0;
    if ((*(uint64_t*)(a0 + 0x38) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x38)) + 0xc0))(*(uint64_t*)(a0 + 0x38), 1);
        *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    }
    t0 = *(uint64_t*)(a0 + 0x40);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    t2 = *(uint64_t*)(a0 + 0x30);
    if ((t2 != (uint64_t)0)) {
        r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((r3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    t4 = *(uint64_t*)(a0 + 0x28);
    if ((t4 != (uint64_t)0)) {
        r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
        if ((r5 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
        }
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142c4cc38;
    _InterlockedDecrement((long*)NiRefObject_ms_uiObjects);
    return (uint64_t)DAT_142c4cc38;
}
}   // namespace f4m_1407db9b0

// @f4 0x1407dc220
// TESWaterDisplacement::~TESWaterDisplacement   teswater.cpp:2163
namespace f4m_1407dc230 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object5* m10; // +0x10
    uint8_t pad18[0x18];
    Object4* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x88];
    Object3* m88; // +0x88
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern Object2* DAT_1458d0ab0;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d02ab8[];

void* TESWaterDisplacement_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d02ab8;
    if (DAT_1458d0ab0 != 0)
    {
        DAT_1458d0ab0->m88->vf61(apArg1->m30);
    }
    if (apArg1->m30 != 0)
    {
        Object4* value2 = apArg1->m30;
        apArg1->m30 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object4* value4 = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object5* value6 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_1407dc230

// @f4 0x1407dc2d0
// TESWaterDisplacement::SetPosition   teswater.cpp:2075
namespace f4m_1407dc2e0 {
// addr: 0x1407dc2e0
// src: public symbol name, PC_PDB_2019 0x1407dc2e0

struct NiPoint3_1407dc2e0
{
    float x;
    float y;
    float z;
};

struct NiRTTI_1407dc2e0;
extern NiRTTI_1407dc2e0 BSWaterShaderProperty_ms_RTTI;

struct BSShaderProperty_1407dc2e0
{
    virtual void unk00();
    virtual void unk08();
    virtual const NiRTTI_1407dc2e0* GetRTTI() const;
    uint8_t pad08[0x7c];
    float fWaterHeight;
};

struct BSGeometry_1407dc2e0
{
    uint8_t pad00[0x138];
    BSShaderProperty_1407dc2e0* spShaderProperty;
};

struct NiAVObject_1407dc2e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual BSGeometry_1407dc2e0* IsGeometry();
    uint8_t pad08[0x58];
    NiPoint3_1407dc2e0 kLocalTranslate;
};

// function-local static update data and its init flag
extern float ud_f;
extern void* DAT_145a57b18;
extern void* DAT_145a57b20;
extern unsigned int DAT_145a57b28;
extern unsigned int DAT_145a57b30;

void ProcessForwardableRequest(void* a, void* b);

struct TESWaterDisplacement_1407dc2e0
{
    uint8_t pad00[0x20];
    float fHeight;
    unsigned int uiStencilBit;
    unsigned char ucFlags;
    NiAVObject_1407dc2e0* spDisplacement;
};

void TESWaterDisplacement_SetPosition(TESWaterDisplacement_1407dc2e0* self, const NiPoint3_1407dc2e0& arPos)
{
    self->fHeight = arPos.z;
    if (self->spDisplacement)
    {
        NiAVObject_1407dc2e0* obj = self->spDisplacement;
        NiPoint3_1407dc2e0 pos;
        pos.x = obj->kLocalTranslate.x;
        pos.y = obj->kLocalTranslate.y;
        pos.z = arPos.z;
        obj->kLocalTranslate = pos;
        BSGeometry_1407dc2e0* geom = self->spDisplacement->IsGeometry();
        if (geom)
        {
            BSShaderProperty_1407dc2e0* prop = geom->spShaderProperty;
            if (prop && prop->GetRTTI() == &BSWaterShaderProperty_ms_RTTI)
                prop->fWaterHeight = arPos.z;
        }
        if (!(DAT_145a57b30 & 1))
        {
            DAT_145a57b30 |= 1;
            DAT_145a57b18 = 0;
            DAT_145a57b20 = 0;
            DAT_145a57b28 = 0;
            ud_f = 0.0f;
        }
        ProcessForwardableRequest(self->spDisplacement, &ud_f);
    }
}
}   // namespace f4m_1407dc2e0

// @f4 0x1407dc3b0
// TESWaterDisplacement::SetStencilBit   teswater.cpp:2171
namespace f4m_1407dc3c0 {
extern "C" uint32_t TESWaterDisplacement_uiCurrentStencilBit;

struct Cls_1407dc3c0 {
    uint8_t unk00[0x24];
    int field24;
    uint8_t unk28[0x8];
    void* field30;
};

struct Vtbl_1407dc3c0 {
    uint8_t unk00[0x40];
    void* (__fastcall* fn40)(void*);
};

struct Obj_1407dc3c0 {
    uint8_t unk00[0x138];
    void* field138;
};

extern "C" int TESWaterDisplacement_SetStencilBit(Cls_1407dc3c0* self)
{
    if (self->field24 == 0) {
        uint32_t eax = TESWaterDisplacement_uiCurrentStencilBit;
        if (eax < 7U) {
            eax = eax + 1;
            TESWaterDisplacement_uiCurrentStencilBit = eax;
            self->field24 = eax;
            void* p = self->field30;
            if (p != nullptr) {
                Vtbl_1407dc3c0* vtbl = *reinterpret_cast<Vtbl_1407dc3c0**>(p);
                void* r = vtbl->fn40(p);
                if (r != nullptr) {
                    uint32_t ecx = self->field24;
                    Obj_1407dc3c0* o = *reinterpret_cast<Obj_1407dc3c0**>(static_cast<uint8_t*>(r) + 0x138);
                    int edx = 1;
                    edx = edx << ecx;
                    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(o) + 0x74) = edx;
                }
            }
        }
    }
    return self->field24;
}
}   // namespace f4m_1407dc3c0

// @f4 0x1407dd070
// TESWaterSystem::~TESWaterSystem   teswater.cpp:267
namespace f4m_1407dd080 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class BSFixedString {
public:
  ~BSFixedString() throw();
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  const char *data;
};

class NiRefObject {
public:
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *rhs) throw() {
    if (m_pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      T *old = m_pObject;
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray {
public:
  ~BSTArray() throw();
  void *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
  char pad2[4];
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESWaterObject;
class TESWaterReflections;
class TESWaterNormals;
class TESWaterDisplacement;
class TESWaterForm;
class TESWorldSpace;
class TESObjectCELL;
class Actor;
class WadingWaterData;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle &operator=(unsigned bits) throw() {
    this->value = bits;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

void NiFree(void *p) throw();

class BSPointerAllocator {
public:
  void Deallocate(void *p) throw();
  unsigned m_uiCount;
};
template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  ~NiTPointerListBase() throw() { RemoveAll(); }
  void DeleteItem(NiTListItem<T> *pkItem) throw() {
    pkItem->m_element = 0;
    m_kAllocator.Deallocate(pkItem);
  }
  void RemoveAll() throw() {
    NiTListItem<T> *pkCurr = m_pkHead;
    while (pkCurr) {
      NiTListItem<T> *pkDel = pkCurr;
      pkCurr = pkCurr->m_pkNext;
      DeleteItem(pkDel);
    }
    m_kAllocator.m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
  }
};
template <class T>
class NiTPointerListSingleThread
    : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};

template <class Allocator, class Key, class Val> class NiTMapBase {
public:
  virtual ~NiTMapBase() throw() {
    RemoveAll();
    NiFree(m_ppkHashTable);
  }
  void RemoveAll() throw();
  unsigned m_uiHashSize;
  void **m_ppkHashTable;
  unsigned m_uiCount;
};
template <class Key, class Val>
class NiTPointerMap
    : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Val> {
public:
  virtual ~NiTPointerMap() throw() { this->RemoveAll(); }
};

class BGSWaterAudio {
public:
  ~BGSWaterAudio() throw();
};
extern BGSWaterAudio *DAT_145a57a20;
static inline void DestroyWaterAudio() {
  if (DAT_145a57a20) {
    DAT_145a57a20->~BGSWaterAudio();
    DAT_145a57a20 = 0;
  }
}

class TESWaterSystem;
extern TESWaterSystem *DAT_1458d0ab0;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Policy> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() throw() { DAT_1458d0ab0 = 0; }
  char padding;
};

class TESWaterSystem
    : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer> {
public:
  ~TESWaterSystem();
  bool DisableWaterSystem(bool abFreeMemory, bool abFinal) throw();

  BSFixedString *pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
  BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
      WaterReflections;
  BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
      WaterDisplacements;
  float fBlendTimer;
  float fLastDisplaceOffset[2];
  NiPointer<NiNode> spWaterRoot;
  TESWaterForm *pCurrentWaterType;
  unsigned uiNumExteriorReflectionsAllowed;
  unsigned uiNumInteriorReflectionsAllowed;
  TESWorldSpace *pCustomWorldSpace;
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  unsigned iLastFrameCounter;
  float fCameraWaterHeight;
  bool bForceWaterUpdate;
  bool bDisplayWaterSoundPlacement;
  bool bForceWaterSettings;
  bool bWaterRipplesEnabled;
  bool bClearDisplacementSimulation;
  int iMaxActorDisplacement;
  int iActiveWaterGroups;
  float fTimeSinceLastRipplePlaced;
  NiTPointerMap<ActorHandle, WadingWaterData *> WadingWaterMap;
  NiTPointerListSingleThread<ActorHandle> ActorsInWaterList;
  bool bSkipNextUpdate;
  TESObjectCELL *pLastWaterCell;
  BSSpinLock WaterLock;
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// src: PC_PDB_2019 0x1407dd080
TESWaterSystem::~TESWaterSystem() {
  DisableWaterSystem(true, true);
  spDefaultDisplacementWaterObject = 0;
  delete pTag;
  pTag = 0;
  DestroyWaterAudio();
}
}   // namespace f4m_1407dd080

// @f4 0x1407de200
// TESWaterSystem::UpdateWaterDisplacementSimulation   teswater.cpp:2373
namespace f4m_1407de210 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407de210Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;
class TESWaterForm;
class TESWorldSpace;
class TESObjectCELL;

namespace BSGraphics {
    // How a render target is bound.  src: PC_PDB_2019 BSGraphics::SetRenderTargetMode
    enum SetRenderTargetMode {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 3
    };

    // The renderer.  src: f4decomp_symbols.json
    class Renderer {
    public:
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void Flush();
    };

    // The render target manager.  src: f4decomp_symbols.json
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };
}

class ImageSpaceEffectParam;

// The image space manager.  src: f4decomp_symbols.json
class ImageSpaceManager {
public:
    // The image space effects.  src: PC_PDB_2019 ImageSpaceManager::ImageSpaceEffectEnum
    enum ImageSpaceEffectEnum {
        ISWaterDisplacementClearSimulation = 61
    };

    void RenderEffect(ImageSpaceEffectEnum aeEffect, int aiSource, int aiTarget, ImageSpaceEffectParam* apParam);
};

// The renderer, the render target manager and the image space manager.  src: f4decomp_symbols.json
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;

// The frame time.
extern float DAT_146721b9c;

// A BSTArray of pointers.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407de210Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(void* const& apItem)
    {
        Unknown1407de210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(void*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            void** slot = static_cast<void**>(data) + index;
            if (slot) {
                *slot = apItem;
            }
        }
    }
};

// The state of the displacement simulation shader.
extern bool ImageSpaceEffectWaterDisplacement_bWadingWater;
extern bool ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame;
extern int ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget;
extern int ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget;
extern Unknown1407de210Array ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
extern Unknown1407de210Array ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables;
extern float DAT_146732df4;
extern float DAT_146732df8;
extern float DAT_146732dfc;

// A handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};

// The displacement data of an actor wading in water.  src: PC_PDB_2019 WadingWaterData
struct WadingWaterData {
    void* pDisplacement;
    void* pWaterObject;
};

// A hash map of pointers.  src: PC_PDB_2019 NiTPointerMap (NiTMapBase layout)
template <class K, class V>
class NiTPointerMap {
public:
    // One entry of a bucket's chain.  src: PC_PDB_2019 NiTMapItem
    struct NiTMapItem {
        NiTMapItem* m_pkNext;
        K m_key;
        V m_val;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t KeyToHashIndex(K key) const;

    NiTMapItem* GetFirstPos() const
    {
        for (uint32_t i = 0; i < m_uiHashSize; ++i) {
            if (m_ppkHashTable[i]) {
                return m_ppkHashTable[i];
            }
        }
        return nullptr;
    }

    void GetNext(NiTMapItem*& pos, K& key, V& val) const
    {
        NiTMapItem* item = pos;
        key = item->m_key;
        val = item->m_val;
        if (item->m_pkNext) {
            pos = item->m_pkNext;
            return;
        }
        uint32_t i = KeyToHashIndex(item->m_key);
        for (++i; i < m_uiHashSize; ++i) {
            item = m_ppkHashTable[i];
            if (item) {
                pos = item;
                return;
            }
        }
        pos = nullptr;
    }

    uint32_t m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    uint32_t m_uiCount;
};

// A BSTArray of references.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407de210RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A 2-float point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// The singleton base.  src: PC_PDB_2019 BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
struct Unknown1407de210Singleton {
    uint8_t unk00;
};

// The water system.  src: PC_PDB_2019 TESWaterSystem
class TESWaterSystem : public Unknown1407de210Singleton {
public:
    void UpdateWaterDisplacementSimulation();

    void* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    Unknown1407de210RefArray WaterObjects;
    Unknown1407de210RefArray WaterReflections;
    Unknown1407de210RefArray WaterNormals;
    Unknown1407de210RefArray WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    void* spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    uint32_t uiNumExteriorReflectionsAllowed;
    uint32_t uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    uint32_t iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*> WadingWaterMap;
};

// Runs the water displacement simulation for this frame: clears it when asked and adds the wading actors.
// src: PC_PDB_2019 0x1407de210
void TESWaterSystem::UpdateWaterDisplacementSimulation()
{
    if (fTimeSinceLastRipplePlaced < 10.0f) {
        if (bClearDisplacementSimulation) {
            BSGraphics_gRenderer.SetClearColor(0.5f, 0.5f, 0.5f, 0.5f);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 10, BSGraphics::SRTM_CLEAR);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_RESTORE);
            BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
            BSGraphics_gRenderer.Flush();
            ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget = 10;
            ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget = 11;
            bClearDisplacementSimulation = false;
        }
        ImageSpaceEffectWaterDisplacement_bWadingWater = true;
        ImageSpaceEffectWaterDisplacement_WadingVariables = 0.2f;
        DAT_146732df4 = 1.7f;
        DAT_146732df8 = 0.99f;
        DAT_146732dfc = 0.01f;
        NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*>::NiTMapItem* pos = WadingWaterMap.GetFirstPos();
        while (pos) {
            BSPointerHandle<Actor> key;
            WadingWaterData* data;
            WadingWaterMap.GetNext(pos, key, data);
            if (data) {
                ImageSpaceEffectWaterDisplacement_fDisplaceOffset.Add(data->pDisplacement);
                ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.Add(data->pWaterObject);
            }
        }
        if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset.size) {
            fTimeSinceLastRipplePlaced = 0.0f;
        } else {
            fTimeSinceLastRipplePlaced += DAT_146721b9c;
        }
        ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::ISWaterDisplacementClearSimulation, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, nullptr);
        ImageSpaceEffectWaterDisplacement_bWadingWater = false;
    } else {
        ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame = false;
        bClearDisplacementSimulation = true;
    }
}
}   // namespace f4m_1407de210

// @f4 0x1407de520
// TESWaterSystem::ResetWaterDisplacementSimulation   teswater.cpp:2449
namespace f4m_1407de530 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xcc];
	unsigned int ucc;
	Memberd0_Object kd0;
};

void NiTMapBase_RemoveAll(void*);

void TESWaterSystem_ResetWaterDisplacementSimulation(Object* apThis)
{
	apThis->ucc = 0x41200000;
	NiTMapBase_RemoveAll(&apThis->kd0);
}
}   // namespace f4m_1407de530

// @f4 0x1407de540
// TESWaterSystem::AddWaterRecurse   teswater.cpp:1005
namespace f4m_1407de550 {
extern "C" void BSVisit_TraverseScenegraphAVObjects(void* a, void* b);

struct Stack_1407de550 {
    void* unk00;
    float unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk_field_1[6];
};

extern "C" void TESWaterSystem_AddWaterRecurse(void* a, void* b, void* c, float d, void* e, uint8_t f, uint8_t g)
{
    Stack_1407de550 s;
    s.unk00 = c;
    s.unk08 = d;
    s.unk10 = e;
    s.unk18 = f;
    s.unk19 = g;
    BSVisit_TraverseScenegraphAVObjects(b, &s);
}
}   // namespace f4m_1407de550

// @f4 0x1407df180
// TESWaterSystem::MoveWater   teswater.cpp:1068
namespace f4m_1407df190 {
void DoMoveWater_f(); // the callback
void BSVisit_TraverseScenegraphGeometries(void* object, void (*callback)());

// Reasoned: runs BSVisit_TraverseScenegraphGeometries on the object with the fixed callback (the owner is not used).
struct FUN_1407df190_Owner
{
    void TESWaterSystem_MoveWater(void* object);
};

void FUN_1407df190_Owner::TESWaterSystem_MoveWater(void* object)
{
    if (object)
        BSVisit_TraverseScenegraphGeometries(object, DoMoveWater_f);
}
}   // namespace f4m_1407df190

// @f4 0x1407df1a0
// TESWaterSystem::RemoveWaterRecurse   teswater.cpp:1540
namespace f4m_1407df1b0 {
extern "C" void BSVisit_TraverseScenegraphAVObjects_2(void* param_rcx, void* param_rdx);

void TESWaterSystem_RemoveWaterRecurse(void* param_rcx, void* param_rdx)
{
    void* stack_buffer;
    BSVisit_TraverseScenegraphAVObjects_2(param_rdx, &stack_buffer);
}
}   // namespace f4m_1407df1b0

// @f4 0x1407df670
// TESWaterSystem::DisplayWater   teswater.cpp:1889
namespace f4m_1407df680 {
// NiAVObject stand-in; slot 45 (0x168) is SetAppCulled, bit 0 of flags is the app-culled flag.
struct NiAVObject_1407df680 { // src: CommonLibF4 NiAVObject.h
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void SetAppCulled(bool appCulled); // 0x168 slot // src: CommonLibF4 NiAVObject.h

    uint8_t pad08[0x100];
    uint64_t flags; // 0x108, bit 0 = app culled // src: CommonLibF4 NiAVObject.h
};

// TESWaterObject: NiRefObject base, NiPlane kWaterPlane, spWaterObject at 0x20. // src: PDB 1.10.155
struct TESWaterObject_1407df680 { // src: PDB 1.10.155
    uint8_t unk00[0x20];
    NiAVObject_1407df680* spWaterObject; // +0x20
};

// WaterObjects: element buffer at 0x18, element count at 0x28 of the system.
struct WaterObjectArray_1407df680 { // src: reasoned
    TESWaterObject_1407df680** data; // +0x18
    uint32_t capacity;               // +0x20
    uint32_t pad24;                  // +0x24
    uint32_t size;                   // +0x28
    uint32_t pad2C;                  // +0x2c
};

class TESWaterSystem { // src: PDB 1.10.155
public:
    void DisplayWater(bool abVisible, bool abLOD, bool abInverseCull); // src: PC_PDB_2019 0x1407df680

    uint8_t unk00[8];               // singleton base
    void* pTag;                     // 0x08
    int iAccumulationCount;         // 0x10
    int iGlobalGetWaterGeometryCount; // 0x14
    WaterObjectArray_1407df680 WaterObjects; // 0x18
    uint8_t unk30[0x82];            // 0x30..0xb2
    bool bWaterVisible;             // 0xb2
};

// src: reasoned
static __forceinline void ApplyNodeVisibility(NiAVObject_1407df680* node, bool abVisible, bool lod, bool abInverseCull)
{
    if (lod) {
        if (abInverseCull)
            node->SetAppCulled(!(node->flags & 1));
        else
            node->SetAppCulled(!abVisible);
    } else {
        if (abInverseCull)
            node->SetAppCulled(!(node->flags & 1));
        else
            node->SetAppCulled(!abVisible);
    }
}

// src: PC_PDB_2019 0x1407df680
void TESWaterSystem::DisplayWater(bool abVisible, bool abLOD, bool abInverseCull)
{
    bWaterVisible = abVisible;

    for (uint32_t i = 0; i < WaterObjects.size; ++i) {
        NiAVObject_1407df680* node = WaterObjects.data[i]->spWaterObject;
        ApplyNodeVisibility(node, abVisible, abLOD, abInverseCull);
    }
}
}   // namespace f4m_1407df680

// @f4 0x1407df710
// TESWaterSystem::GetWaterRoot   teswater.cpp:2012
namespace f4m_1407df720 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* TESWaterSystem_GetWaterRoot(Obj* self) { return self->m_value; }
}   // namespace f4m_1407df720

// @f4 0x1407df720
// TESWaterSystem::ClearWaterRoot   teswater.cpp:2018
namespace f4m_1407df730 {
extern "C" void* DAT_1458d0aa8;
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* a, void* b);
extern "C" void NiNode_DetachAllChildren(void* p);

struct RefCounted_1407df730 {
    void* vtable;
    volatile long refCount;
};

struct Cls_1407df730 {
    uint8_t unk00[0x88];
    RefCounted_1407df730* ptr88;
};

extern "C" void TESWaterSystem_ClearWaterRoot(Cls_1407df730* self)
{
    RefCounted_1407df730* p = self->ptr88;
    if (p != nullptr) {
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, p);
        NiNode_DetachAllChildren(self->ptr88);
    }
    RefCounted_1407df730* q = self->ptr88;
    if (q != nullptr) {
        self->ptr88 = nullptr;
        if (_InterlockedDecrement(&q->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(RefCounted_1407df730*);
            Fn fn = reinterpret_cast<Fn>(vtbl[1]);
            fn(q);
        }
    }
}
}   // namespace f4m_1407df730

// @f4 0x1407df790
// TESWaterSystem::SetCurrentWaterType   teswater.cpp:2030
namespace f4m_1407df7a0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void TESWaterSystem_SetCurrentWaterType(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1407df7a0

// @f4 0x1407df7a0
// TESWaterSystem::GetWaterGeometry   teswater.cpp:2036
namespace f4m_1407df7b0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);

uint64_t TESWaterSystem_GetWaterGeometry(int64_t argument1,int64_t *argument2)



{

  int64_t *value1;

  int64_t value2;

  

  if (argument2 != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x460)))((uint64_t)(argument2));

    if (value1 != (int64_t *)0x0) {

      *(int *)(argument1 + 0x14) = *(int *)(argument1 + 0x14) + 1;

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x20)))((uint64_t)(value1));

      if ((value2 != 0) && (value1 = *(int64_t **)value1[0x25], value1 != (int64_t *)0x0)) {

        value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x20)))((uint64_t)(value1));

        if (value2 != 0) {

          return *(uint64_t *)value1[0x25];

        }

      }

    }

  }

  return 0;

}
}   // namespace f4m_1407df7b0

// @f4 0x1407df820
// TESWaterSystem::IsWaterObjectVisible   teswater.cpp:1653
namespace f4m_1407df830 {
extern uint8_t BSMultiBoundNode_ms_RTTI[]; // the NiRTTI of the graph type checked for

struct FUN_1407df830_State
{
    uint8_t unk00[0x10];
    int32_t mode; // 0x10
};

struct FUN_1407df830_Inner
{
    uint8_t              unk00[0x18];
    FUN_1407df830_State* state; // 0x18
};

// The reference's 3D/graph object (GetRTTI is virtual 0x10).
class FUN_1407df830_Graph
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void* GetRTTI();

    uint8_t              unk08[0x138];
    FUN_1407df830_Inner* inner; // 0x140
};

struct FUN_1407df830_Ref
{
    uint8_t              unk00[0x28];
    FUN_1407df830_Graph* graph; // 0x28
};

void* Main_WorldRootCamera();
bool  NodeInFrustum(FUN_1407df830_Ref* ref, void* value);

// Reasoned: for a graph of the checked type, whether its state is mode 1; otherwise the general check.
struct FUN_1407df830_Handler
{
    bool TESWaterSystem_IsWaterObjectVisible(FUN_1407df830_Ref* ref);
};

bool FUN_1407df830_Handler::TESWaterSystem_IsWaterObjectVisible(FUN_1407df830_Ref* ref)
{
    if (ref)
    {
        if (ref->graph && ref->graph->GetRTTI() == BSMultiBoundNode_ms_RTTI)
            return ref->graph->inner->state->mode == 1;
        return NodeInFrustum(ref, Main_WorldRootCamera());
    }
    return false;
}
}   // namespace f4m_1407df830

// @f4 0x1407df890
// TESWaterSystem::ComputeWaterVisibility   teswater.cpp:1693
namespace f4m_1407df8a0 {
struct NiRTTI;
class BSGeometry;
class NiNode;
class NiSwitchNode;
class NiCamera;
class NiVisibleArray;
class BSMultiBoundRoom;
class TESObjectCELL;

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
    unsigned char reserved[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    enum { kAppCulled = 1 };
    NiNode* parent;
    unsigned char localAndWorldTransforms[0x80];
    NiBound worldBound;
    unsigned char previousWorldTransform[0x48];
    uint64_t flags;
    unsigned char reserved[0x10];
};

class NiNode : public NiAVObject {
    unsigned char children[0x20];
};

class BSFadeNode : public NiNode {
public:
    unsigned char fadeData[0x60];
    float currentFade;
};

class BSShaderProperty {
public:
    unsigned char shaderState[0x48];
    BSFadeNode* fadeNode;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    void* alphaProperty;
    BSShaderProperty* shaderProperty;
};

class BSPortal : public NiAVObject {
public:
    unsigned char portalData[0x10];
    BSMultiBoundRoom* rooms[2];
};

class BSPortalSharedNode : public NiNode {
public:
    unsigned char sharedNodeData[0x18];
    BSPortal* portal;
};

class BSMultiBoundShape : public NiObject {
public:
    enum Visibility { kUntested, kVisible, kCulled };
    Visibility visibility;
};

class BSMultiBoundAABB : public BSMultiBoundShape {};

class BSMultiBound {
public:
    unsigned char baseData[0x18];
    BSMultiBoundShape* shape;
};

class BSMultiBoundNode : public NiNode {
public:
    BSMultiBound* multiBound;
};

class BSMultiBoundRoom : public BSMultiBoundNode {};

class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

private:
    // Slots preceding the visibility interface are not needed here.
    virtual void ReservedVirtual01();
    virtual void ReservedVirtual02();
    virtual void ReservedVirtual03();
    virtual void ReservedVirtual04();
    virtual void ReservedVirtual05();
    virtual void ReservedVirtual06();
    virtual void ReservedVirtual07();
    virtual void ReservedVirtual08();
    virtual void ReservedVirtual09();
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual void ReservedVirtual23();
    virtual void ReservedVirtual24();

public:
    virtual void Process(NiAVObject* object);
    virtual void Process(const NiCamera* camera, NiAVObject* object, NiVisibleArray* visible);
    virtual void AppendVirtual(BSGeometry& geometry);

    unsigned char cullingData[0x94];
    uint32_t activePlaneState;
};

class BSCullingProcess : public NiCullingProcess {
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();

public:
    virtual bool TestBaseVisibility(const NiBound& bound) const;
    bool TestBaseVisibility(BSMultiBoundShape& bound);
};

class TreeContext;

class ConditionTree {
public:
    bool WalkToLeaf(TreeContext* context);

    unsigned char treeData[0xcc];
    bool includesBaseFrustum;
    unsigned char reserved[3];
};

class BSCompoundFrustum : public ConditionTree {
public:
    void GetActivePlaneState(int* __restrict state, unsigned int capacity);
    void SetActivePlaneState(int* state, unsigned int capacity);
    bool Process(NiAVObject* object);
};

extern const NiRTTI BSMultiBoundRoom_ms_RTTI; // BSMultiBoundRoom
extern const NiRTTI BSPortalSharedNode_ms_RTTI; // BSPortalSharedNode
extern const NiRTTI BSMultiBoundNode_ms_RTTI; // BSMultiBoundNode

class BSPortalGraphEntry {
    friend class TESWaterSystem;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* key) const;

private:
    unsigned char visibilityData[0x68];
    BSCompoundFrustum exteriorFrustum;
    bool hasExteriorFrustum;
};

class TESWorldSpace {
public:
    enum { kNoSky = 0x40 };
    unsigned char worldSpaceData[0x88];
    uint8_t flags;
};

class TES {
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char cellData[0x58];
    TESObjectCELL* interiorCell;
};

class Main {
public:
    BSPortalGraphEntry* GetCameraPortalGraphEntry();
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* shape, const NiPoint3& eye, BSCullingProcess& culler);
    void UpdateMultiboundVisibility(BSMultiBoundNode* node, const NiPoint3& eye, BSCullingProcess& culler);
};

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBoundShape* shape);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBound* bound);
};

class WaterBounds : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSMultiBoundAABB* operator[](uint32_t index) const {
        return static_cast<BSMultiBoundAABB* const*>(data)[index];
    }
};

class TESWaterObject {
public:
    unsigned char waterData[0x20];
    NiAVObject* object;
    unsigned char reflectionData[0x28];
    WaterBounds bounds;
};

class TESWaterSystem {
public:
    bool ComputeWaterVisibility(TESWaterObject* water, const NiPoint3& eye, BSCullingProcess* culler);
    bool IsWaterObjectVisible(NiAVObject* object);

private:
    unsigned char waterSystemData[0xa0];
    TESWorldSpace* worldSpace;
};

extern TES* tes_f;
extern Main* appMain;
extern ShadowSceneNode* BSShaderManager_St;

// src: PC_PDB_2019 0x1407df8a0
bool TESWaterSystem::ComputeWaterVisibility(TESWaterObject* water, const NiPoint3& eye, BSCullingProcess* culler) {
    NiAVObject* object = water->object;
    BSGeometry* geometry = object->IsGeometry();
    BSMultiBoundNode* boundNode = static_cast<BSMultiBoundNode*>(object->parent);
    bool passesFade = true;
    BSFadeNode* fadeNode = nullptr;
    if (geometry && geometry->m_uiRefCount > 1 && geometry->shaderProperty) {
        fadeNode = geometry->shaderProperty->fadeNode;
        passesFade = !(fadeNode->currentFade <= 0.01f);
    }

    TESWorldSpace* currentWorld = worldSpace;
    if (!currentWorld) {
        currentWorld = tes_f->GetWorldSpace();
    }

    bool visible;
    if (fadeNode && (tes_f->interiorCell || (currentWorld && (currentWorld->flags & TESWorldSpace::kNoSky)))) {
        if (fadeNode->parent) {
            BSPortalGraphEntry* cameraEntry = appMain->GetCameraPortalGraphEntry();
            NiNode* parent = fadeNode->parent;
            BSCompoundFrustum* frustum;
            if (parent && parent->GetRTTI() == &BSMultiBoundRoom_ms_RTTI) {
                frustum = cameraEntry->GetVisibilityFromMap(parent);
            } else if (parent && parent->GetRTTI() == &BSPortalSharedNode_ms_RTTI) {
                BSPortalSharedNode* sharedNode = static_cast<BSPortalSharedNode*>(parent);
                frustum = cameraEntry->GetVisibilityFromMap(sharedNode);
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[0];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[1];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
            } else {
                frustum = cameraEntry->hasExteriorFrustum ? &cameraEntry->exteriorFrustum : nullptr;
            }
            if (frustum) {
                int activePlanes[256];
                if (water->bounds.size > 0) {
                    uint32_t index = 0;
                    visible = false;
                    do {
                        frustum->GetActivePlaneState(activePlanes, 256);
                        BSMultiBoundShape* shape = water->bounds[index];
                        const uint32_t basePlaneState = culler->activePlaneState;
                        bool shapeVisible = frustum->includesBaseFrustum || culler->TestBaseVisibility(*shape);
                        if (shapeVisible) {
                            shapeVisible = frustum->WalkToLeaf(reinterpret_cast<TreeContext*>(shape));
                        }
                        shape->visibility = shapeVisible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
                        visible |= shapeVisible;
                        frustum->SetActivePlaneState(activePlanes, 256);
                        culler->activePlaneState = basePlaneState;
                    } while (++index < water->bounds.size && !visible);
                } else {
                    frustum->GetActivePlaneState(activePlanes, 256);
                    const uint32_t basePlaneState = culler->activePlaneState;
                    if (!frustum->includesBaseFrustum && !culler->TestBaseVisibility(object->worldBound)) {
                        goto culled;
                    }
                    visible = true;
                    if (!frustum->Process(object)) {
                    culled:
                        visible = false;
                    }
                    frustum->SetActivePlaneState(activePlanes, 256);
                    culler->activePlaneState = basePlaneState;
                }
            } else {
                visible = false;
            }
        } else {
            visible = false;
            for (uint32_t index = 0; index < water->bounds.size && !visible; ++index) {
                BSMultiBoundShape* shape = water->bounds[index];
                visible = culler->TestBaseVisibility(*shape);
                shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
            }
        }
        if (boundNode) {
            boundNode->multiBound->shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
        }
    } else {
        ShadowSceneNode* shadowScene = BSShaderManager_St;
        if (!(object->flags & NiAVObject::kAppCulled) && passesFade && object->parent &&
            object->parent->GetRTTI() == &BSMultiBoundNode_ms_RTTI) {
            visible = true;
            if (water->bounds.size > 0) {
                if (boundNode) {
                    boundNode->multiBound->shape->visibility = BSMultiBoundShape::kCulled;
                }
                for (uint32_t index = 0; index < water->bounds.size; ++index) {
                    BSMultiBoundShape* shape = water->bounds[index];
                    shape->visibility = BSMultiBoundShape::kUntested;
                    shadowScene->UpdateMultiboundVisibility(shape, eye, *culler);
                    if (shape->visibility == BSMultiBoundShape::kVisible) {
                        visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(eye, *culler, shape);
                        if (visible) {
                            if (boundNode) {
                                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kVisible;
                            }
                            break;
                        }
                    } else {
                        visible = false;
                    }
                }
            } else if (boundNode) {
                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kUntested;
                shadowScene->UpdateMultiboundVisibility(boundNode, eye, *culler);
                visible = IsWaterObjectVisible(water->object);
                if (visible) {
                    visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(eye, *culler, boundNode->multiBound);
                }
            }
        } else {
            visible = false;
        }
    }
    return visible;
}
}   // namespace f4m_1407df8a0

// @f4 0x1407dfe60
// TESWaterSystem::FindWaterReflectionSkyOnly   teswater.cpp:900
namespace f4m_1407dfe70 {
// src: PC_PDB_2019 0x1407dfe70

struct TESWaterReflections
{
    uint8_t unk00[0x10];
    uint16_t flags;
};

struct TESWaterSystem
{
    uint8_t unk00[0x30];
    TESWaterReflections** reflectionList;
    uint8_t unk38[8];
    uint32_t reflectionCount;

    TESWaterReflections* FindWaterReflectionSkyOnly();
};

TESWaterReflections* TESWaterSystem::FindWaterReflectionSkyOnly()
{
    uint32_t count = this->reflectionCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESWaterReflections* reflection = this->reflectionList[i];
        uint16_t flags = reflection->flags;
        const bool isSky = ((flags >> 8) & 1) != 0;
        const bool bit5 = ((flags >> 5) & 1) != 0;
        const bool bit6 = ((flags >> 6) & 1) != 0;
        const bool bit7 = ((flags >> 7) & 1) != 0;
        const bool bit10 = ((flags >> 10) & 1) != 0;
        const bool bit9 = ((flags >> 9) & 1) != 0;
        if (isSky && !bit5 && !bit6 && !bit7 && !bit10 && !bit9)
        {
            return this->reflectionList[i];
        }
    }
    return 0;
}
}   // namespace f4m_1407dfe70

// @f4 0x1407dfee0
// TESWaterSystem::FindWaterReflectionCubeMap   teswater.cpp:886
namespace f4m_1407dfef0 {
struct Entry_1407dfef0
{
    char pad[0x10];
    uint8_t flags;
};

struct Arr_1407dfef0 : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry_1407dfef0*& operator[](uint32_t i) { return ((Entry_1407dfef0**)data)[i]; }
};
struct Holder_1407dfef0
{
    char pad[0x30];
    Arr_1407dfef0 arr;
};

Entry_1407dfef0* TESWaterSystem_FindWaterReflectionCubeMap(Holder_1407dfef0* self, bool alt)
{
    for (uint32_t i = 0; i < self->arr.size; ++i) {
        uint8_t bit = !alt ? self->arr[i]->flags >> 2 : self->arr[i]->flags >> 1;
        if (bit & 1) return self->arr[i];
    }
    return 0;
}
}   // namespace f4m_1407dfef0

// @f4 0x1407dff40
// TESWaterSystem::FindWaterNormals   teswater.cpp:939
namespace f4m_1407dff50 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Container
{
    uint8_t unknown000[0x48];
    Entry** entries;
    uint8_t unknown050[0x8];
    uint32_t count;
};

Entry* TESWaterSystem_FindWaterNormals(Container* object, void* value)
{
    uint32_t count = object->count;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (object->entries[index]->unknown018 == value)
            return object->entries[index];
    }
    return 0;
}
}   // namespace f4m_1407dff50

// @f4 0x1407dffe0
// TESWaterSystem::AddLODWater   teswater.cpp:1464
namespace f4m_1407dfff0 {
struct ExtraData_1407dfff0;
struct Handler_1407dfff0;
struct Queue_1407dfff0;

struct LocalData_1407dfff0
{
    float weight;                     
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint32_t unk18;                   
};

struct Target_1407dfff0
{
    uint8_t unk00[0x1a8];             
    float weight;                     
};

bool TESWorldSpace_GetNoLODWater(Target_1407dfff0* target);
void NiAVObject_Update(ExtraData_1407dfff0* extra, LocalData_1407dfff0* data);

struct VTableBase_1407dfff0
{
    virtual void unk00() = 0;         
    virtual void unk08() = 0;         
    virtual void unk10() = 0;         
    virtual void unk18() = 0;         
    virtual void unk20() = 0;         
    virtual void unk28() = 0;         
    virtual void unk30() = 0;         
    virtual void unk38() = 0;         
    virtual void unk40() = 0;         
    virtual void unk48() = 0;         
    virtual void unk50() = 0;         
    virtual void unk58() = 0;         
    virtual void unk60() = 0;         
    virtual void unk68() = 0;         
    virtual void unk70() = 0;         
    virtual void unk78() = 0;         
    virtual void unk80() = 0;         
    virtual void unk88() = 0;         
    virtual void unk90() = 0;         
    virtual void unk98() = 0;         
    virtual void unka0() = 0;         
    virtual void unka8() = 0;         
    virtual void unkb0() = 0;         
    virtual void unkb8() = 0;         
    virtual void unkc0() = 0;         
    virtual void unkc8() = 0;         
    virtual void unkd0() = 0;         
    virtual void unkd8() = 0;         
    virtual void unke0() = 0;         
    virtual void unke8() = 0;         
    virtual void unkf0() = 0;         
    virtual void unkf8() = 0;         
    virtual void unk100() = 0;        
    virtual void unk108() = 0;        
    virtual void unk110() = 0;        
    virtual void unk118() = 0;        
    virtual void unk120() = 0;        
    virtual void unk128() = 0;        
    virtual void unk130() = 0;        
    virtual void unk138() = 0;        
    virtual void unk140() = 0;        
    virtual void unk148() = 0;        
    virtual void unk150() = 0;        
    virtual void unk158() = 0;        
    virtual void unk160() = 0;        
    virtual void unk168() = 0;        
    virtual void unk170() = 0;        
    virtual void unk178() = 0;        
    virtual void unk180() = 0;        
    virtual void unk188() = 0;        
    virtual void unk190() = 0;        
    virtual void unk198() = 0;        
    virtual void unk1a0() = 0;        
    virtual void unk1a8() = 0;        
    virtual void unk1b0() = 0;        
    virtual void unk1b8() = 0;        
    virtual void unk1c0() = 0;        
    virtual void unk1c8() = 0;        
};

struct Map_1407dfff0 : VTableBase_1407dfff0
{
    virtual void setData(ExtraData_1407dfff0* extra, bool flag) = 0;  
};

struct Value_1407dfff0 : VTableBase_1407dfff0
{
    virtual void unk1d0() = 0;        
    virtual void unk1d8() = 0;        
    virtual void unk1e0() = 0;        
    virtual void unk1e8() = 0;        
    virtual void unk1f0() = 0;        
    virtual void unk1f8() = 0;        
    virtual void unk200() = 0;        
    virtual void unk208() = 0;        
    virtual void unk210() = 0;        
    virtual void unk218() = 0;        
    virtual void unk220() = 0;        
    virtual void unk228() = 0;        
    virtual void unk230() = 0;        
    virtual void unk238() = 0;        
    virtual void unk240() = 0;        
    virtual void unk248() = 0;        
    virtual void unk250() = 0;        
    virtual void* getValue() = 0;     
};

Handler_1407dfff0* TESWorldSpace_GetLODWaterType(Target_1407dfff0* target);
Value_1407dfff0* TESWaterForm_GetPlaceableLODWater(Handler_1407dfff0* handler);

void TESWaterSystem_AddWater(void* output, void* context, void* value, float weight, uint64_t arg5, uint8_t arg6, uint8_t arg7);

struct Object_1407dfff0
{
    uint8_t unk00[0x20];              
    float weight;                     
};

Object_1407dfff0* TESWaterSystem_FindWaterReflectionSkyOnly(void* output);

extern float DAT_142c48d68;
extern Queue_1407dfff0* DAT_1458d0aa8;

void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(Queue_1407dfff0* queue, ExtraData_1407dfff0* extra);
void TESWaterSystem_EnableWaterSystem(void* output);

void TESWaterSystem_AddLODWater(void* output, void* context, Target_1407dfff0* target, Map_1407dfff0* map, ExtraData_1407dfff0* extra, uint8_t useOverride)
{
    if (!target)
        return;

    if (TESWorldSpace_GetNoLODWater(target))
        return;

    uint64_t zero = 0;

    if (extra)
    {
        LocalData_1407dfff0 data;
        data.unk08 = zero;
        data.unk10 = zero;
        data.unk18 = (uint32_t)zero;
        data.weight = 0.0f;
        NiAVObject_Update(extra, &data);
    }

    Value_1407dfff0* value = TESWaterForm_GetPlaceableLODWater(TESWorldSpace_GetLODWaterType(target));
    void* result = value->getValue();

    if (useOverride != (uint8_t)zero)
    {
        TESWaterSystem_AddWater(output, context, result, target->weight, zero, (uint8_t)zero, (uint8_t)zero);
    }
    else
    {
        float weight = DAT_142c48d68;
        Object_1407dfff0* config = TESWaterSystem_FindWaterReflectionSkyOnly(output);
        if (config)
            weight = config->weight;
        TESWaterSystem_AddWater(output, context, result, weight, zero, (uint8_t)zero, (uint8_t)zero);
    }

    map->setData(extra, true);
    BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(DAT_1458d0aa8, extra);
    TESWaterSystem_EnableWaterSystem(output);
}
}   // namespace f4m_1407dfff0

// @f4 0x1407e0150
// TESWaterSystem::RemoveLODWater   teswater.cpp:1547
namespace f4m_1407e0160 {
extern "C" {
void TESWaterSystem_RemoveWater(void* a, void* b, void* c, void* d);
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* global, void* item);
extern void* DAT_1458d0aa8;
}

// Object whose field at 0x28 is handed to the virtual dispatch below.
struct Holder {
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    void* reserved20;
    void* watched;  // +0x28
};

// Polymorphic interface; dispatch occupies virtual slot 61 (+0x1e8).
struct Dispatcher {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual void slot58() {}
    virtual void slot59() {}
    virtual void slot60() {}
    virtual void dispatch(void* item) {}
};

void TESWaterSystem_RemoveLODWater(void* a, Holder* b, Dispatcher* c, void* d) {
    TESWaterSystem_RemoveWater(a, b, c, d);
    c->dispatch(b->watched);
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, d);
}
}   // namespace f4m_1407e0160

// @f4 0x1407e01d0
// TESWaterSystem::EnableWaterSystem   teswater.cpp:1959
namespace f4m_1407e01e0 {
extern uint8_t BSWaterShaderProperty_bEnabled;
extern uint8_t DAT_14374a5c0;

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t);
};

struct ArrayElement
{
    uint8_t unknown000[0x20];
    Interface* unknown020;
};

struct Object
{
    uint8_t unknown000[0x18];
    ArrayElement** elements;
    uint8_t unknown020[8];
    uint32_t count;
    uint8_t unknown02c[0x7c];
    uint8_t unknown0a8;
    uint8_t unknown0a9[9];
    uint8_t unknown0b2;
};

bool TESWaterSystem_EnableWaterSystem(Object* object)
{
    BSWaterShaderProperty_bEnabled = 1;
    if (object->unknown0a8 == 0 && DAT_14374a5c0 != 0)
    {
        object->unknown0a8 = 1;
        object->unknown0b2 = 1;
        for (uint32_t index = 0; index < object->count; ++index)
        {
            ArrayElement* element = object->elements[index];
            element->unknown020->unknown168(0);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1407e01e0

// @f4 0x1407e0250
// TESWaterSystem::DisableWaterSystem   teswater.cpp:1974
namespace f4m_1407e0260 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) { return static_cast<T *>(data)[i]; }
  __forceinline void Clear(bool abFreeMemory) {
    if (data) {
      T *p = static_cast<T *>(data);
      uint32_t n = size;
      for (uint32_t i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};

class NiAVObject : public NiRefObject {
public:
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot0A();
  virtual void Slot0B();
  virtual void Slot0C();
  virtual void Slot0D();
  virtual void Slot0E();
  virtual void Slot0F();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot1A();
  virtual void Slot1B();
  virtual void Slot1C();
  virtual void Slot1D();
  virtual void Slot1E();
  virtual void Slot1F();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot2A();
  virtual void Slot2B();
  virtual void Slot2C();
  virtual void SetAppCulled(bool abAppCulled);
};

class TESWaterObject : public NiRefObject {
public:
  char pad10[0x10];
  NiPointer<NiAVObject> spWaterGeometry;  // +0x20
};
class TESWaterReflections : public NiRefObject {};
class TESWaterNormals : public NiRefObject {};
class TESWaterDisplacement : public NiRefObject {};

extern bool BSWaterShaderProperty_bEnabled;

class TESWaterSystem {
public:
  void *vtbl;
  void *pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject> > WaterObjects;
  BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
  BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
  char pad78[0xa8 - 0x78];
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  char padb3[0xc8 - 0xb3];
  int iActiveWaterGroups;

  bool DisableWaterSystem(bool abFreeMemory, bool abFinal);
};

// src: PC_PDB_2019 0x1407e0260
bool TESWaterSystem::DisableWaterSystem(bool abFreeMemory, bool abFinal) {
  if (bWaterEnabled) {
    bWaterEnabled = false;
    BSWaterShaderProperty_bEnabled = false;
    if (abFreeMemory && abFinal) {
      WaterObjects.Clear(true);
      WaterReflections.Clear(true);
      WaterDisplacements.Clear(true);
    }
    iActiveWaterGroups = 0;
    if (!abFinal) {
      bWaterVisible = false;
      for (uint32_t i = 0; i < WaterObjects.size; ++i)
        WaterObjects[i]->spWaterGeometry->SetAppCulled(true);
    }
    bWaterEnabled = false;
  }
  return bWaterEnabled;
}
}   // namespace f4m_1407e0260

// @f4 0x1407e03e0
// TESWaterSystem::SetUnderwaterVariables   teswater.cpp:725
namespace f4m_1407e03f0 {
extern void* DAT_145a57a20;
extern bool BSWaterShader_bUnderWater;
void BGSWaterAudio_SetUnderWater(void*, bool);
struct Ctrl {
    char pad[0xb0]; bool enabled; char pad2[7]; float value;
    void TESWaterSystem_SetUnderwaterVariables(bool enable, float v);
};
void Ctrl::TESWaterSystem_SetUnderwaterVariables(bool enable, float v) {
    if (enable) value = v;
    if (enable != enabled) BGSWaterAudio_SetUnderWater(DAT_145a57a20, enable);
    enabled = enable;
    BSWaterShader_bUnderWater = enable;
}
}   // namespace f4m_1407e03f0

// @f4 0x1407e0450
// TESWaterSystem::UpdateWaterSystemCallback   teswater.cpp:2817
namespace f4m_1407e0460 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* DAT_1458d0ab0;
void TESWaterSystem_UpdateWaterSystem(void*, void*);

void TESWaterSystem_UpdateWaterSystemCallback(void* apArg1)
{
    TESWaterSystem_UpdateWaterSystem(DAT_1458d0ab0, apArg1);
}
}   // namespace f4m_1407e0460

// @f4 0x1407e0470
// TESWaterSystem::AddRipple   teswater.cpp:2194
namespace f4m_1407e0480 {
struct Point2
{
    float x;
    float y;

    Point2() {}
    Point2(float x, float y) : x(x), y(y) {}
};

struct WorldOrigin
{
    uint8_t unk00[0xd0];
    Point2 position;
};

struct UpdateContext
{
    uint8_t unk00[0xcc];
    uint32_t pendingUpdates;
};

struct PointArray : BSTArrayHeapAllocator, BSTArrayBase
{
    inline void Append(const Point2& point)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
        uint32_t slotIndex = AddUninitialized(reserve, capacity, sizeof(Point2));
        Point2* slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<Point2*>(data) + slotIndex))
            *slot = point;
    }
};

extern bool DAT_14374a890;
extern float DAT_14374a7d0;
extern WorldOrigin* pPlayer;
extern PointArray ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
extern PointArray ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;

// Records the start and the far corner of an area around position at the two
// points queued for the next update, unless position is outside the current
// world origin's radius.
void TESWaterSystem_AddRipple(UpdateContext* context, const Point2& position, float extent)
{
    if (!DAT_14374a890)
        return;

    Point2 origin;
    origin = Point2(pPlayer->position.x, pPlayer->position.y);
    const float deltaY = origin.y - position.y;
    const float deltaX = origin.x - position.x;
    if (deltaX * deltaX + deltaY * deltaY > DAT_14374a7d0 * DAT_14374a7d0)
        return;

    context->pendingUpdates = 0;
    const WorldOrigin* world = pPlayer;
    const float startX = (position.x - world->position.x - (-512.0f)) * 0.0009765625f - 0.5f;
    const float startY = (position.y - world->position.y - (-512.0f)) * 0.0009765625f - 0.5f;
    const float halfExtent = extent * 0.5f;
    Point2 end(halfExtent + startX, halfExtent + startY);
    Point2 start(startX, startY);
    ImageSpaceEffectWaterDisplacement_fDisplaceOffset.Append(end);
    ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.Append(start);
}
}   // namespace f4m_1407e0480

// @f4 0x1407e0970
// TESWaterSystem::HideAllDisplacementWater   teswater.cpp:2290
namespace f4m_1407e0980 {
struct Cls_1407e0980 {
    uint8_t unk00[0x28];
    uint8_t flags28;
    uint8_t unk29[0x7];
    void* unk30;
    uint8_t unk38[0x28];
    void** data60;
    uint8_t unk68[0x8];
    uint32_t count70;
};

extern "C" void TESWaterSystem_HideAllDisplacementWater(Cls_1407e0980* self)
{
    uint32_t i = 0;
    if (self->count70 > 0) {
        do {
            void* item = self->data60[i];
            void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x30);
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, uint8_t);
            reinterpret_cast<Fn>(vtbl[0x168 / 8])(obj, 1);
            reinterpret_cast<uint8_t*>(item)[0x28] &= 0xFE;
            ++i;
        } while (i < self->count70);
    }
}
}   // namespace f4m_1407e0980

// @f4 0x1407e09d0
// TESWaterSystem::ResetAllStencilBits   teswater.cpp:2303
namespace f4m_1407e09e0 {
struct Item
{
    uint8_t unknown000[0x24];
    uint32_t unknown024;
};

struct Container
{
    uint8_t unknown000[0x60];
    Item** items;
    uint8_t unknown068[0x8];
    uint32_t count;
};

extern uint32_t TESWaterDisplacement_uiCurrentStencilBit;

void TESWaterSystem_ResetAllStencilBits(Container* object)
{
    uint32_t index = 0;
    TESWaterDisplacement_uiCurrentStencilBit = 0;
    if (object->count > index)
    {
        do
        {
            Item* item = object->items[index];
            item->unknown024 = 0;
            ++index;
        } while (index < object->count);
    }
}
}   // namespace f4m_1407e09e0

// @f4 0x1407e0b60
// TESWaterSystem::CreateDisplacementGeometry   teswater.cpp:2099
namespace f4m_1407e0b70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned auiAlignment,
                           bool abAlignmentRequired) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() throw() {
    unsigned newRefCount =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (newRefCount == 0)
      DeleteThis();
  }
  unsigned m_uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *p) throw() {
    if (m_pObject != p) {
      T *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

class NiCloningProcess;
class NiObject : public NiRefObject {};
extern NiObject *NiObject_Clone(NiObject *self, NiCloningProcess &kCloning) throw();



class NiUpdateData {
public:
  NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class NiProperty : public NiObject {};
class BSShaderProperty : public NiProperty {
public:
  char propertyData[0x70 - 0x10];
  unsigned flags;
};
class BSWaterShaderProperty : public BSShaderProperty {
public:
  char waterData[0xc0 - 0x78];
  BSWaterShaderProperty() throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
  }
};

class BSGeometry;
class NiAVObject;
struct NiAVObjectMethods {
  const void *m00[8];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  const void *m09[49];
  void (*AttachChild)(NiAVObject *, NiAVObject *, bool);
};

class NiAVObject : public NiObject {
public:
  char objectData[0x60 - 0x10];
  NiPoint3 kLocalTranslate;
  const NiAVObjectMethods *Methods() const {
    return *reinterpret_cast<const NiAVObjectMethods *const *>(this);
  }
  BSGeometry *IsGeometry() { return Methods()->IsGeometry(this); }
  void AttachChild(NiAVObject *apChild, bool abFirstAvail) {
    Methods()->AttachChild(this, apChild, abFirstAvail);
  }
};
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData) throw();

class BSGeometry : public NiAVObject {
public:
  char geometryData[0x128 - 0x70];
  NiPointer<BSShaderProperty> spShaderProperty;
  NiPointer<NiProperty> spProperties[2];
};

extern void BSTScatterTableBase_dtor(void *table) throw();
extern void BSTScatterTableBase_dtor_2(void *table) throw();

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end) throw()
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase() throw();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) throw() : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() throw() {
  BSTScatterTableBase_dtor_2(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() throw() {
  BSTScatterTableBase_dtor(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor) throw()
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class TESWaterSystem {
public:
  char pad00[0x88];
  NiPointer<NiAVObject> spWaterRoot;
  char pad90[0x120 - 0x90];
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
  NiAVObject *CreateDisplacementGeometry(const NiPoint3 &arInitialPosition);
};

// src: PC_PDB_2019 0x1407e0b70
NiAVObject *TESWaterSystem::CreateDisplacementGeometry(const NiPoint3 &arInitialPosition) {
  NiAVObject *pdisplacement = 0;
  if (spDefaultDisplacementWaterObject) {
    {
      NiCloningProcess cloneData(1.0f);
      pdisplacement = static_cast<NiAVObject *>(
          NiObject_Clone(spDefaultDisplacementWaterObject, cloneData));
    }
    if (pdisplacement) {
      NiAVObject *pwaterRoot = spWaterRoot;
      pdisplacement->kLocalTranslate = arInitialPosition;
      pwaterRoot->AttachChild(pdisplacement, true);
      BSGeometry *pgeometry = static_cast<BSGeometry *>(pdisplacement);
      BSShaderProperty *pshader = static_cast<BSShaderProperty *>(
          pdisplacement->IsGeometry()
              ? static_cast<NiProperty *>(pdisplacement->IsGeometry()->spProperties[1])
              : 0);
      if (!pshader) {
        pshader = new BSWaterShaderProperty;
        pgeometry->spShaderProperty = pshader;
      }
      pshader->flags |= 1;
      NiUpdateData UpdateData;
      NiAVObject_Update(pdisplacement, UpdateData);
    }
  }
  return pdisplacement;
}
}   // namespace f4m_1407e0b70

// @f4 0x1407e0d70
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1407e0d80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140060f60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1407e0d80
void convexVsConvex_1407e0d80(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140060f60
}   // namespace f4m_1407e0d80

// @f4 0x1407e17d0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1407e17e0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1407e17e0
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1407e17e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1407e17e0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1407e17e0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1407e17e0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1407e17e0
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1407e17e0
{
    Context_1407e17e0(const Context_1407e17e0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1407e17e0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1407e17e0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1407e17e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1407e17e0* shape,
                         unsigned int key, ChildShape_1407e17e0* child, void** queryData);
};

struct Walker_1407e17e0
{
    void* dispatcher;                       // 0x00
    ChildListener_1407e17e0* listener;      // 0x08
    ChildShape_1407e17e0* childShape;       // 0x10
};

struct ChildData_1407e17e0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1407e17e0
{
    ChildData_1407e17e0 lower;
    ChildData_1407e17e0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1407e17e0* child, ChildData_1407e17e0* data, ChildData_1407e17e0* out0,
                   ChildData_1407e17e0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1407e17e0* walker, Query_1407e17e0* query, Context_1407e17e0* context,
                   const Filter_1407e17e0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1407e17e0* walker, const Query_1407e17e0* query, const Context_1407e17e0* context,
                   const Filter_1407e17e0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1407e17e0* shape = (Shape_1407e17e0*)query->shape;
    ChildCollection_1407e17e0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1407e17e0 data;
        children->GetChild(i, &data);
        ChildShape_1407e17e0* child = walker->childShape;
        ChildBounds_1407e17e0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1407e17e0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1407e17e0 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1407e17e0

// @f4 0x1407e1a10
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1407e1a20 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_1407e1a20

// @f4 0x1407e1d50
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1407e1d60 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_1407e1d60

// @f4 0x1407e2c40
// `anonymous namespace'::MovePlane   teswater.cpp:1020
namespace f4m_1407e2c50 {
class DispatchInterface1407e2c50_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSWaterShaderProperty_ms_RTTI[];

uint8_t MovePlane_f(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407e2c50_1f*>(value1)->Invoke();
        if (!(callResult1 != reinterpret_cast<uintptr_t>(BSWaterShaderProperty_ms_RTTI))) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            *reinterpret_cast<uint32_t*>(value1 + 0x84) = value4;
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1407e2c50

// @f4 0x1407e2ca0
// `anonymous namespace'::DoMoveWater   teswater.cpp:1040
namespace f4m_1407e2cb0 {
struct Position { float x, y; uint32_t height; };
struct SceneObject;
struct RuntimeType;

struct ObjectExtension
{
    virtual void Destroy();
    virtual void Update();
    virtual const RuntimeType* GetType();
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uint32_t extensionFlags;
    uint32_t height;
};

struct SceneObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    Position position;
    uint32_t positionFlags;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    ObjectExtension* extension;
};

struct HeightState
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uint32_t height;
};

struct Binding
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uint32_t bindingFlags;
    uint32_t height;
    SceneObject* owner;
    uintptr_t unknown28;
    uintptr_t unknown30;
    HeightState* secondaryState;
    uintptr_t unknown40;
    HeightState* primaryState;
};

struct BindingRegistry
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    Binding** entries;
    uintptr_t unknown20;
    uint32_t count;

    Binding* Find(SceneObject* object)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            if (entries[index]->owner == object)
                return entries[index];
        }
        return 0;
    }
};

extern const RuntimeType BSWaterShaderProperty_ms_RTTI;
extern BindingRegistry* DAT_1458d0ab0;
void TESWaterDisplacement_SetPosition(HeightState* state, const Position* position);

uint32_t DoMoveWater_f(SceneObject* object)
{
    if (object)
    {
        ObjectExtension* extension = object->extension;
        const Position& position = object->position;
        if (extension && extension->GetType() == &BSWaterShaderProperty_ms_RTTI)
        {
            extension->height = position.height;
            Binding* binding = DAT_1458d0ab0->Find(object);
            if (binding)
            {
                HeightState* primary = binding->primaryState;
                binding->height = position.height;
                if (primary)
                    TESWaterDisplacement_SetPosition(primary, &position);
                HeightState* secondary = binding->secondaryState;
                if (secondary)
                    secondary->height = position.height;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1407e2cb0

// @f4 0x1407e2d80
// SortCubeMapSides   teswater.cpp:2526
namespace f4m_1407e2d90 {
struct ReflectionFace
{
    unsigned int face;
    float priority;   // 0x04
};

// src: reasoned name (the qsort callback for the six entries TESWaterReflections::Update sorts)
int CompareReflectionFaces(const void* left, const void* right)
{
    const float leftPriority = static_cast<const ReflectionFace*>(left)->priority;
    const float rightPriority = static_cast<const ReflectionFace*>(right)->priority;
    if (!(leftPriority >= rightPriority))
        return -1;
    return leftPriority > rightPriority;
}
}   // namespace f4m_1407e2d90

// @f4 0x1407e2dc0
// <lambda_e94a87dcedc7a23e8ade89a54d4d80bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e2dd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e94a87dc_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e2dd0

// @f4 0x1407e2e40
// <lambda_e1e839dba8ad9f35ef4f00230b5a4f2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e2e50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e1e839db_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e2e50

// @f4 0x1407e2ed0
// <lambda_28d4abf182e301f1d74d5ed296a436ad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e2ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_28d4abf1_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e2ee0

// @f4 0x1407e2f20
// <lambda_28d4abf182e301f1d74d5ed296a436ad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e2f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_28d4abf1(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e2f30

// @f4 0x1407e2fa0
// <lambda_8ae627fd2c7a6ea00186220da97ace09>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e2fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8ae627fd_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e2fb0

// @f4 0x1407e2fc0
// <lambda_8ae627fd2c7a6ea00186220da97ace09>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e2fd0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8ae627fd(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e2fd0

// @f4 0x1407e3030
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::Add<TESWaterObject *>   bstarray.inl:629
namespace f4m_1407e3040 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1407e3040

// @f4 0x1407e3310
// BSVisit::TraverseScenegraphAVObjects<DoAddWater>   bsnodevisitation.h:394
namespace f4m_1407e3320 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoAddWater_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoAddWater_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407e3320

// @f4 0x1407e33e0
// BSVisit::TraverseScenegraphAVObjects<DoRemoveWater>   bsnodevisitation.h:394
namespace f4m_1407e33f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoRemoveWater_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoRemoveWater_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407e33f0

// @f4 0x1407e34b0
// BSVisit::TraverseScenegraphGeometries<DoFadeWaterRipples>   bsnodevisitation.h:130
namespace f4m_1407e34c0 {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance hands the ripple fade value to the material of every water geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSShaderProperty;
class NiAlphaProperty;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
};

// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t refCount;  // 08
};

// src: RTTI (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();

    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: RTTI (BSWaterShaderMaterial)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float unk54;
};

// src: RTTI (NiProperty)
class NiProperty : public NiObjectNET {
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty : public NiProperty {
};

// src: RTTI (BSShaderProperty)
class BSShaderProperty : public NiShadeProperty {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* material;  // 58
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiAlphaProperty> alphaProperty;  // 130
    NiPointer<BSShaderProperty> shaderProperty;  // 138
};

// src: PC_PDB_2019 (DoFadeWaterRipples)
class DoFadeWaterRipples {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        BSShaderProperty* shaderProperty = apGeometry->shaderProperty;
        if (shaderProperty) {
            static_cast<BSWaterShaderMaterial*>(shaderProperty->material)->unk54 = fFade;
        }
        return BSVisit::kContinue;
    }

    float fFade;  // 00  src: reasoned name
};

namespace BSVisit {
// src: PC_PDB_2019 0x1407e34c0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                unsigned int count = node->GetArrayCount();
                for (unsigned int i = 0; i < count && result != kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DoFadeWaterRipples>(NiAVObject* apAVObject,
                                                                         DoFadeWaterRipples& visitor);
}
}   // namespace f4m_1407e34c0

// @f4 0x1407e3570
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1407e3580 {
struct hkVector4_1407e3580
{
    __m128 m_quad;
};

struct hkTransform_1407e3580
{
    hkVector4_1407e3580 m_col0;
    hkVector4_1407e3580 m_col1;
    hkVector4_1407e3580 m_col2;
    hkVector4_1407e3580 m_translation;
};

struct QueryFilterData_1407e3580
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1407e3580 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1407e3580 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1407e3580 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1407e3580* queryFilterData, void* targetShape, hkTransform_1407e3580* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1407e3580* targetFilterData, void* queryInfo, const hkTransform_1407e3580* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1407e3580 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1407e3580

// @f4 0x1407e36f0
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407e3700 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407e3700

// @f4 0x1407e3710
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407e3720 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407e3720

// @f4 0x1407e3730
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407e3740 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407e3740

// @f4 0x1407e3750
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407e3760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407e3760

// @f4 0x1407e3910
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntyp   nitmapbase.inl:21
namespace f4m_1407e3920 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142d02ae8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142d02ae8;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_1407e3920

// @f4 0x1407e3980
// NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>   nitpointermap.h:29
namespace f4m_1407e3990 {
class Actor;
class WadingWaterData;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
template <>
NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>(hashSize)
{
}
}   // namespace f4m_1407e3990

// @f4 0x1407e3a70
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407e3a80 {
struct RefBase_1407e3a80 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3a80 { RefBase_1407e3a80* obj; };

struct ScrapArr_1407e3a80 {
    Elem_1407e3a80* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3a80::BSTArray_dtor_2() {
    Elem_1407e3a80* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1407e3a80

// @f4 0x1407e3ae0
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407e3af0 {
struct RefBase_1407e3af0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3af0 { RefBase_1407e3af0* obj; };

struct ScrapArr_1407e3af0 {
    Elem_1407e3af0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_3();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3af0::BSTArray_dtor_3() {
    Elem_1407e3af0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1407e3af0

// @f4 0x1407e3b50
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407e3b60 {
struct RefBase_1407e3b60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3b60 { RefBase_1407e3b60* obj; };

struct ScrapArr_1407e3b60 {
    Elem_1407e3b60* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3b60::BSTArray_dtor_4() {
    Elem_1407e3b60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1407e3b60

// @f4 0x1407e3bc0
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407e3bd0 {
struct RefBase_1407e3bd0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3bd0 { RefBase_1407e3bd0* obj; };

struct ScrapArr_1407e3bd0 {
    Elem_1407e3bd0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_5();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3bd0::BSTArray_dtor_5() {
    Elem_1407e3bd0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1407e3bd0

// @f4 0x1407e3d40
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::~NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUnty   nitmapbase.inl:34
namespace f4m_1407e3d50 {
uint64_t NiTMapBase_RemoveAll();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142d02ae8[];

uint64_t NiTMapBase_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d02ae8);
    NiTMapBase_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_f(value3);
}
}   // namespace f4m_1407e3d50

// @f4 0x1407e3d70
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntyp   nitpointerlistbase.inl:33
namespace f4m_1407e3d80 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e3d80 {
    Node1407e3d80* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e3d80 {
public:
    Node1407e3d80* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListBase_dtor();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node1407e3d80*);

void Owner1407e3d80::NiTPointerListBase_dtor()
{
    Node1407e3d80* node = head;
    while (node) {
        Node1407e3d80* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e3d80

// @f4 0x1407e3dd0
// NiTPointerListSingleThread<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~NiTPointerListSingleThread<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >
namespace f4m_1407e3de0 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e3de0 {
    Node1407e3de0* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e3de0 {
public:
    Node1407e3de0* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListSingleThread_dtor();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node1407e3de0*);

void Owner1407e3de0::NiTPointerListSingleThread_dtor()
{
    Node1407e3de0* node = head;
    while (node) {
        Node1407e3de0* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e3de0

// @f4 0x1407e3e30
// NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::~NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>   nitpointermap.inl:18
namespace f4m_1407e3e40 {
// NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142d02b28[];
extern const void* const DAT_142d02ae8[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map)
{
    map->vtable = DAT_142d02b28;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142d02ae8;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_1407e3e40

// @f4 0x1407e3ea0
// BSTSmartPointer<BSWaterShaderMaterial,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1407e3eb0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1407e3eb0

// @f4 0x1407e3ee0
// NiPointer<BSCubeMapCamera>::operator=   nismartpointer.h:155
namespace f4m_1407e3ef0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407e3ef0

// @f4 0x1407e3f20
// NiPointer<TESWaterDisplacement>::operator=   nismartpointer.h:143
namespace f4m_1407e3f30 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3f30

// @f4 0x1407e3f60
// NiPointer<TESWaterDisplacement>::operator=   nismartpointer.h:155
namespace f4m_1407e3f70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407e3f70

// @f4 0x1407e3fa0
// NiPointer<TESWaterNormals>::operator=   nismartpointer.h:143
namespace f4m_1407e3fb0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_4(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3fb0

// @f4 0x1407e3fe0
// NiPointer<TESWaterNormals>::operator=   nismartpointer.h:155
namespace f4m_1407e3ff0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_5(OwnedRef** destination, OwnedRef* other) {
    auto next = other;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3ff0

// @f4 0x1407e4020
// NiPointer<TESWaterReflections>::operator=   nismartpointer.h:143
namespace f4m_1407e4030 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_6(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e4030

// @f4 0x1407e4060
// NiPointer<TESWaterReflections>::operator=   nismartpointer.h:155
namespace f4m_1407e4070 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_7(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407e4070

// @f4 0x1407e4260
// DoAddWater::operator()   teswater.cpp:962
namespace f4m_1407e4270 {
extern "C" void TESWaterSystem_AddWater(void* a, void* b, void* c, float d, void* e, uint8_t f, uint8_t g);
extern "C" bool BGSWaterAudio_IsSoundNode(void* a, void* b);
extern "C" void BGSWaterAudio_RegisterWaterAudioEmitter(void* a, void* b, void* c);
extern "C" void* DAT_1458d0ab0;
extern "C" void* DAT_145a57a20;
extern "C" uint8_t BSWaterShaderProperty_ms_RTTI;

struct Cls_1407e4270 {
    void* unk00;
    float unk08;
    uint8_t unk0c[0xc];
    uint8_t unk18;
    uint8_t unk19;
};

struct Vtbl_1407e4270 {
    uint8_t unk00[0x20];
    void* (*unk20)(void*);
    uint8_t unk28[0x28];
    void* (*unk50)(void*);
};

struct Obj_1407e4270 {
    Vtbl_1407e4270* vtbl;
};

struct Obj2_1407e4270 {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl2_1407e4270 {
    uint8_t unk00[0x10];
    void* (*unk10)(void*);
};

extern "C" int DoAddWater_op_call(Cls_1407e4270* self, Obj_1407e4270* obj)
{
    void* r = obj->vtbl->unk50(obj);
    void* rdi = r;
    if (r != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x138);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            void* type = reinterpret_cast<void*(*)(void*)>(vtbl[2])(p);
            if (type == &BSWaterShaderProperty_ms_RTTI) {
                uint8_t b19 = self->unk19;
                void* r8 = self->unk00;
                void* rcx = DAT_1458d0ab0;
                float xmm3 = self->unk08;
                uint8_t b18 = self->unk18;
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
                TESWaterSystem_AddWater(rcx, rdi, r8, xmm3, rax, b18, b19);
                return 0;
            }
        }
    } else {
        void* rax = self->unk00;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xa8) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void* rdi2 = r;
            if (BGSWaterAudio_IsSoundNode(DAT_145a57a20, r)) {
                void* r8 = self->unk00;
                void* rcx = DAT_145a57a20;
                r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0xa8);
                BGSWaterAudio_RegisterWaterAudioEmitter(rcx, rdi2, r8);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1407e4270

// @f4 0x1407e4370
// DoRemoveWater::operator()   teswater.cpp:1508
namespace f4m_1407e4380 {
class DispatchInterface1407e4380_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407e4380_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSWaterAudio_IsSoundNode(uint64_t, uint64_t);
uint64_t BGSWaterAudio_UnRegisterWaterAudioEmitter(uint64_t, uint64_t);
uint64_t TESWaterSystem_RemoveWater(uint64_t, uint64_t);

extern uint64_t DAT_145a57a20;
extern uint64_t DAT_1458d0ab0;

uint32_t DoRemoveWater_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407e4380_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = DAT_1458d0ab0;
        const uint64_t callResult2 = TESWaterSystem_RemoveWater(value3, callResult1);
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1407e4380_34*>(arg2)->Invoke();
    const uint64_t value5 = DAT_145a57a20;
    const uint64_t callResult3 = BGSWaterAudio_IsSoundNode(value5, callResult2);
    if (!(static_cast<uint8_t>(callResult3) == 0)) {
        const uint64_t value7 = DAT_145a57a20;
        BGSWaterAudio_UnRegisterWaterAudioEmitter(value7, callResult2);
        return 0;
    }
    return 0;
}
}   // namespace f4m_1407e4380

// @f4 0x1407e43e0
// NiPointer<TESWaterDisplacement>::`scalar deleting destructor'
namespace f4m_1407e43f0 {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefHolder
{
	RefHolder* NiPointer_scalar_deleting_destructor(uint32_t a_flags);

	NiRefObject* object;  // 00
};

RefHolder* RefHolder::NiPointer_scalar_deleting_destructor(uint32_t a_flags)
{
	NiRefObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_1407e43f0

// @f4 0x1407e4450
// NiPointer<TESWaterNormals>::`scalar deleting destructor'
namespace f4m_1407e4460 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_scalar_deleting_destructor_2(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e4460

// @f4 0x1407e44c0
// NiPointer<TESWaterObject>::`scalar deleting destructor'
namespace f4m_1407e44d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_scalar_deleting_destructor_3(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e44d0

// @f4 0x1407e4530
// NiPointer<TESWaterReflections>::`scalar deleting destructor'
namespace f4m_1407e4540 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_scalar_deleting_destructor_4(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407e4540

// @f4 0x1407e45a0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::`scalar deleting destructor'
namespace f4m_1407e45b0 {
// Deleting destructor of the actor-handle to wading-water-data map: removes all entries, frees the bucket table and
// frees the map to the game heap when asked to.  src: RTTI (vtable name)

class Actor;            // src: RTTI
class WadingWaterData;  // src: RTTI

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle;  // src: RTTI

template <class T, class Handle>
class BSPointerHandle;  // src: RTTI

template <class T>
class NiTPointerAllocator;  // src: RTTI

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiFree_f(void* a_memory);  // NiFree

template <class Allocator, class Key, class Value>
class NiTMapBase  // src: RTTI
{
public:
	NiTMapBase() {}

	virtual ~NiTMapBase()
	{
		NiTMapBase_RemoveAll();
		NiFree_f(hashTable);
	}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}

	void NiTMapBase_RemoveAll();  // RemoveAll

	uint32_t hashSize;   // 08
	uint32_t unk0C;      // 0C
	void** hashTable;    // 10
	uint32_t count;      // 18
	uint32_t unk1C;      // 1C
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template NiTMapBase<NiTPointerAllocator<uint64_t>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >,
                    WadingWaterData*>::NiTMapBase();
}   // namespace f4m_1407e45b0

// @f4 0x1407e4610
// NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::`scalar deleting destructor'
namespace f4m_1407e4620 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d02ae8[];
extern unsigned char DAT_142d02b28[];
extern unsigned char DAT_1438cc980[];
void* NiTMapBase_RemoveAll(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_f(void*);

void* NiTPointerMap_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d02b28;
    NiTMapBase_RemoveAll(apArg1);
    apArg1->m0 = DAT_142d02ae8;
    NiTMapBase_RemoveAll(apArg1);
    NiFree_f(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407e4620

// @f4 0x1407e4690
// BGSWaterAudio::`scalar deleting destructor'
namespace f4m_1407e46a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSWaterAudio_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSWaterAudio_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSWaterAudio_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e46a0

// @f4 0x1407e46f0
// TESWaterDisplacement::`scalar deleting destructor'
namespace f4m_1407e4700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterDisplacement_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterDisplacement_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterDisplacement_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4700

// @f4 0x1407e4750
// TESWaterNormals::`scalar deleting destructor'
namespace f4m_1407e4760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterNormals_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterNormals_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterNormals_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4760

// @f4 0x1407e47b0
// TESWaterObject::`scalar deleting destructor'
namespace f4m_1407e47c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e47c0

// @f4 0x1407e4810
// TESWaterReflections::`scalar deleting destructor'
namespace f4m_1407e4820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterReflections_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterReflections_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterReflections_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4820

// @f4 0x1407e4870
// WadingWaterData::`scalar deleting destructor'
namespace f4m_1407e4880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WadingWaterData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407e4880

// @f4 0x1407e4920
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407e4930 {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::BSTArray_Add_2(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_1407e4930

// @f4 0x1407e4990
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407e49a0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterDisplacement : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct TESWaterDisplacementNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterDisplacement>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterDisplacementNiPtrArray::Add(const NiPointer<TESWaterDisplacement>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterDisplacement>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterDisplacement>*>(data)[index]) NiPointer<TESWaterDisplacement>(item);
    }
    return index;
}
}   // namespace f4m_1407e49a0

// @f4 0x1407e4a00
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407e4a10 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterNormals : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct TESWaterNormalsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterNormals>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterNormalsNiPtrArray::Add(const NiPointer<TESWaterNormals>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterNormals>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterNormals>*>(data)[index]) NiPointer<TESWaterNormals>(item);
    }
    return index;
}
}   // namespace f4m_1407e4a10

// @f4 0x1407e4a70
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407e4a80 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterReflections : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct TESWaterReflectionsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterReflections>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterReflectionsNiPtrArray::Add(const NiPointer<TESWaterReflections>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterReflections>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterReflections>*>(data)[index]) NiPointer<TESWaterReflections>(item);
    }
    return index;
}
}   // namespace f4m_1407e4a80

// @f4 0x1407e4ae0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407e4af0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407e4af0

// @f4 0x1407e4b40
// BSCubeMapCamera::AddCubeMapScene   bscubemapcamera.h:70
namespace f4m_1407e4b50 {
extern void* DAT_142c4a948;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_1407e4b50 {
    void* m_o0;
    void* m_o8;
};

struct RefObj_1407e4b50 {
    uint8_t m_o0[8];
    long m_o8;
};

struct Array_1407e4b50 {
    RefObj_1407e4b50** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[8];
};

struct Obj_1407e4b50 {
    uint8_t m_o0[0x1a0];
    Array_1407e4b50 m_o1a0;
};

void __fastcall BSCubeMapCamera_AddCubeMapScene(Obj_1407e4b50* pThis, RefObj_1407e4b50* pItem) {
    Array_1407e4b50* pArr = &pThis->m_o1a0;
    Functor_1407e4b50 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pArr;
    uint32_t idx = BSTArrayBase_AddUninitialized(pArr->m_o10, &functor, pArr->m_o8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_1407e4b50** pDst = pArr->m_o0 + idx;
        if (pDst) {
            *pDst = pItem;
            if (pItem) {
                _InterlockedIncrement(&pItem->m_o8);
            }
        }
    }
}
}   // namespace f4m_1407e4b50

// @f4 0x1407e4bb0
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e4bc0 {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterDisplacementArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace f4m_1407e4bc0

// @f4 0x1407e4bf0
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e4c00 {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterNormalsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace f4m_1407e4c00

// @f4 0x1407e4c30
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e4c40 {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace f4m_1407e4c40

// @f4 0x1407e4c70
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e4c80 {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterReflectionsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace f4m_1407e4c80

// @f4 0x1407e4cb0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e4cc0 {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint2Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPoint2) */);
}
}   // namespace f4m_1407e4cc0

// @f4 0x1407e4d30
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407e4d40 {
struct RefBase_1407e4d40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4d40 {
    RefBase_1407e4d40* obj;
};
struct Elem16_1407e4d40 {
    RefBase_1407e4d40* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4d40 {
    Elem8_1407e4d40* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4d40::BSTArray_Clear(bool freeMem) {
    Elem8_1407e4d40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4d40

// @f4 0x1407e4db0
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407e4dc0 {
struct RefBase_1407e4dc0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4dc0 {
    RefBase_1407e4dc0* obj;
};
struct Elem16_1407e4dc0 {
    RefBase_1407e4dc0* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4dc0 {
    Elem8_1407e4dc0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4dc0::BSTArray_Clear_2(bool freeMem) {
    Elem8_1407e4dc0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4dc0

// @f4 0x1407e4e30
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407e4e40 {
struct RefBase_1407e4e40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4e40 {
    RefBase_1407e4e40* obj;
};
struct Elem16_1407e4e40 {
    RefBase_1407e4e40* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4e40 {
    Elem8_1407e4e40* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4e40::BSTArray_Clear_3(bool freeMem) {
    Elem8_1407e4e40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4e40

// @f4 0x1407e4eb0
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407e4ec0 {
struct RefBase_1407e4ec0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407e4ec0 {
    RefBase_1407e4ec0* obj;
};
struct Elem16_1407e4ec0 {
    RefBase_1407e4ec0* obj;
    uint64_t unk08;
};

struct ScrapArr_1407e4ec0 {
    Elem8_1407e4ec0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_4(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407e4ec0::BSTArray_Clear_4(bool freeMem) {
    Elem8_1407e4ec0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407e4ec0

// @f4 0x1407e4f30
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::ClearValue   nitmapbase.inl:197
namespace f4m_1407e4f40 {
// Empty stub: performs no work and returns to the caller.
void __stdcall NiTMapBase_ClearValue() {}
}   // namespace f4m_1407e4f40

// @f4 0x1407e4f40
// BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Create   bstsingleton.h:217
namespace f4m_1407e4f50 {
extern uint8_t DAT_145a57b40;
void* BGSWaterAudio_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create(void) {
    return BGSWaterAudio_ctor(&DAT_145a57b40);
}
}   // namespace f4m_1407e4f50

// @f4 0x1407e4f50
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::DeleteItem   nitpointerlistbase.inl:50
namespace f4m_1407e4f60 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerListBase_DeleteItem(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x10);
}
}   // namespace f4m_1407e4f60

// @f4 0x1407e4f60
// NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::DeleteItem   nitpointermap.inl:34
namespace f4m_1407e4f70 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_DeleteItem(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace f4m_1407e4f70

// @f4 0x1407e4f80
// BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Destroy   bstsingleton.h:225
namespace f4m_1407e4f90 {
void BGSWaterAudio_dtor();

void BSTSingletonSDMOpStaticBuffer_Destroy(void)
{
    BGSWaterAudio_dtor();
    return;
}
}   // namespace f4m_1407e4f90

// @f4 0x1407e4f90
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407e4fa0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e4fa0

// @f4 0x1407e4fe0
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407e4ff0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e4ff0

// @f4 0x1407e5030
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407e5040 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_3(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e5040

// @f4 0x1407e5080
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407e5090 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_4(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e5090

// @f4 0x1407e50d0
// ImageSpaceEffectDepthOfField::DoFog   imagespaceeffectdepthoffield.h:116
namespace f4m_1407e50e0 {
// src: PC_PDB_2019 0x1407e50e0 (declaration types; members are read and written at byte offsets)

void ImageSpaceEffectDepthOfField_DoFog(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    if (((uint16_t)0x0 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)(0 + 0x1);
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        v0 = 0;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
        v0 = *(uint64_t*)(self + 0xb8);
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) = (uint8_t)(0 + 0x1);
    if (((uint16_t)(0 + 0x1) >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x2;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) = (uint8_t)(0 + 0x1);
    if (((uint16_t)0x2 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x3;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) = (uint8_t)0x0;
    if (((uint16_t)0x3 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x4;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) = (uint8_t)0x0;
    if (((uint16_t)0x4 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x5;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        v1 = 5;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
        v1 = *(uint64_t*)(self + 0xb8);
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) = (uint8_t)0x1;
    *(uint8_t*)(self + 0x168) = (uint8_t)0x1;
}
}   // namespace f4m_1407e50e0

// @f4 0x1407e51f0
// ImageSpaceEffectDepthOfField::DoStandard   imagespaceeffectdepthoffield.h:103
namespace f4m_1407e5200 {
struct FlagState_1407e5200
{
    uint8_t unk000[0xb8];      
    uint8_t* flags;            
    uint16_t unkC0;            
    uint16_t lastSet;          
    uint16_t count;            
    uint8_t unkC6[0x168 - 0xc6];
    uint8_t unk168;            
};

static inline void SetFlag_1407e5200(FlagState_1407e5200* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
        ++state->count;
    } else if (state->flags[index] == 0) {
        ++state->count;
    }
    state->flags[index] = 1;
}

static inline void ClearFlag_1407e5200(FlagState_1407e5200* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
    } else if (state->flags[index] != 0) {
        --state->count;
    }
    state->flags[index] = 0;
}

void ImageSpaceEffectDepthOfField_DoStandard(FlagState_1407e5200* state)
{
    SetFlag_1407e5200(state, 0);
    SetFlag_1407e5200(state, 1);
    SetFlag_1407e5200(state, 2);
    ClearFlag_1407e5200(state, 3);
    ClearFlag_1407e5200(state, 4);
    state->unk168 = 0;
}
}   // namespace f4m_1407e5200

// @f4 0x1407e5330
// NiFrustumPlanes::GetActivePlaneState   nifrustumplanes.inl:109
namespace f4m_1407e5340 {
// A holder whose 32-bit field at 0x60 is read here.
struct UnkHolder_1407e5340
{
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
    uint32_t unk60;
};

// Returns the holder's field at 0x60.
uint32_t NiFrustumPlanes_GetActivePlaneState(const UnkHolder_1407e5340* object)
{
    return object->unk60;
}
}   // namespace f4m_1407e5340

// @f4 0x1407e5340
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1407e5350 {
// BSTArray_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5350 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt(uint32_t a_index);
};

uint64_t* Object_1407e5350::BSTArray_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5350

// @f4 0x1407e5350
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1407e5360 {
// BSTArray_GetAt_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5360 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt_2(uint32_t a_index);
};

uint64_t* Object_1407e5360::BSTArray_GetAt_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5360

// @f4 0x1407e5360
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1407e5370 {
// BSTArray_GetAt_3: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5370 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt_3(uint32_t a_index);
};

uint64_t* Object_1407e5370::BSTArray_GetAt_3(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5370

// @f4 0x1407e5370
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1407e5380 {
// BSTArray_GetAt_4: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5380 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt_4(uint32_t a_index);
};

uint64_t* Object_1407e5380::BSTArray_GetAt_4(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5380

// @f4 0x1407e5380
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::GetAt   nitmapbase.inl:148
namespace f4m_1407e5390 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint8_t NiTMapBase_GetAt(int64_t *argument1,uint32_t *argument2,uint64_t *argument3)
{
  uint64_t *value1;
  uint64_t value2;
  uint64_t value3;
  uint32_t buffer8 [2];
  uint32_t buffer10 [2];

  buffer8[0] = *argument2;
  value3 = ((Callback2R)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1), (uint64_t)(buffer8));
  value1 = *(uint64_t **)(argument1[2] + (value3 & 0xffffffff) * 8);
  while( true ) {
    if (value1 == (uint64_t *)0x0) {
      return (uint8_t)(value3 & 0xffffffffffffff00);
    }
    buffer8[0] = *(uint32_t *)(value1 + 1);
    buffer10[0] = *argument2;
    value3 = ((Callback3R)(*(uint64_t *)(*argument1 + 0x10)))((uint64_t)(argument1), (uint64_t)(buffer10), (uint64_t)(buffer8));
    if ((char)value3 != '\0') break;
    value1 = (uint64_t *)*value1;
  }
  value2 = value1[2];
  *argument3 = value2;
  return (1);
}
}   // namespace f4m_1407e5390

// @f4 0x1407e54e0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::GetNext   nitmapbase.inl:214
namespace f4m_1407e54f0 {
struct TreeNode_1407e54f0 {
    TreeNode_1407e54f0* next;      
    uint32_t key;                  
    uint32_t unk0C;                
    void* value;                   
    uint64_t unk18;                
};

struct FreeNodeList_1407e54f0 {
    virtual void unk00();
    virtual void* unk08(uint32_t* key);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();

    uint32_t capacity;             
    uint32_t unk04;                
    TreeNode_1407e54f0** buckets;  
};

void NiTMapBase_GetNext(FreeNodeList_1407e54f0* list, TreeNode_1407e54f0** cursorSlot, uint32_t* outKey, void** outValue)
{
    TreeNode_1407e54f0* node = *cursorSlot;
    *outKey = node->key;
    *outValue = node->value;

    TreeNode_1407e54f0* next = node->next;
    if (next != 0)
    {
        *cursorSlot = next;
        return;
    }

    uint32_t key = node->key;
    uint32_t index = (uint32_t)list->unk08(&key) + 1;
    uint32_t capacity = list->capacity;

    for (; index < capacity; ++index)
    {
        TreeNode_1407e54f0* bucket = list->buckets[index];
        if (bucket != 0)
        {
            *cursorSlot = bucket;
            return;
        }
    }

    *cursorSlot = 0;
}
}   // namespace f4m_1407e54f0

// @f4 0x1407e5660
// BSTSingletonSDM<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1407e5670 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a57a20;
extern SingletonSource DAT_145a57b40;
Singleton* BGSWaterAudio_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a57a20)
        DAT_145a57a20 = BGSWaterAudio_ctor(&DAT_145a57b40);
}
}   // namespace f4m_1407e5670

// @f4 0x1407e5690
// BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer<BGSWaterAudio> > >::InitSDM   bstsingleton.h:101
namespace f4m_1407e56a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a57a20;
extern SingletonSource DAT_145a57b40;
Singleton* BGSWaterAudio_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a57a20)
        DAT_145a57a20 = BGSWaterAudio_ctor(&DAT_145a57b40);
}
}   // namespace f4m_1407e56a0

// @f4 0x1407e56c0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_1407e56d0 {
bool NiTMapBase_IsKeysEqual(const uint32_t& first, const uint32_t& second, const uint32_t& third)
{
    return second == third;
}
}   // namespace f4m_1407e56d0

// @f4 0x1407e56d0
// TESWaterSystem::IsWaterVisible   teswater.h:367
namespace f4m_1407e56e0 {
// TESWaterSystem_IsWaterVisible: returns the byte at +0xB2.
// src: reasoned (name unknown)
struct Object_1407e56e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint16_t unkB0;  // B0
    uint8_t  value;  // B2

    uint8_t TESWaterSystem_IsWaterVisible();
};

uint8_t Object_1407e56e0::TESWaterSystem_IsWaterVisible()
{
    return value;
}
}   // namespace f4m_1407e56e0

// @f4 0x1407e56e0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_1407e56f0 {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct FUN_1407e56f0_Table
{
    uint32_t NiTMapBase_KeyToHashIndex(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_1407e56f0_Table::NiTMapBase_KeyToHashIndex(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_1407e56f0

// @f4 0x1407e56f0
// BSTSingletonSDM<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1407e5700 {
extern void* DAT_145a57a20;
void BGSWaterAudio_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145a57a20 != 0)
    {
        BGSWaterAudio_dtor(DAT_145a57a20);
        DAT_145a57a20 = 0;
    }
}
}   // namespace f4m_1407e5700

// @f4 0x1407e5720
// BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer<BGSWaterAudio> > >::KillSDM   bstsingleton.h:128
namespace f4m_1407e5730 {
extern void* DAT_145a57a20;
void BGSWaterAudio_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145a57a20 != 0)
    {
        BGSWaterAudio_dtor(DAT_145a57a20);
        DAT_145a57a20 = 0;
    }
}
}   // namespace f4m_1407e5730

// @f4 0x1407e5750
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407e5760 {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterDisplacementArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace f4m_1407e5760

// @f4 0x1407e5780
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407e5790 {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterNormalsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace f4m_1407e5790

// @f4 0x1407e57b0
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407e57c0 {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterObjectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace f4m_1407e57c0

// @f4 0x1407e57e0
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407e57f0 {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterReflectionsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace f4m_1407e57f0

// @f4 0x1407e5810
// NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::NewItem   nitpointermap.inl:27
namespace f4m_1407e5820 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace f4m_1407e5820

// @f4 0x1407e5820
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407e5830 {
// Holds the value this accessor returns.
struct Holder_1407e5830
{
    uint64_t unk00; // 00
    uint32_t value; // 08
};

// Returns the held value.
uint32_t BSTArray_QAllocSize(Holder_1407e5830* self)
{
    return self->value;
}
}   // namespace f4m_1407e5830

// @f4 0x1407e5830
// NiAVObject::QAlwaysDraw   niavobject.h:148
namespace f4m_1407e5840 {
struct Flags
{
	char pad00[0x108];
	unsigned int uiFlags;
};

unsigned int NiAVObject_QAlwaysDraw(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 11) & 0x1);
}
}   // namespace f4m_1407e5840

// @f4 0x1407e5840
// BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::QBuffer   bstsingleton.h:212
namespace f4m_1407e5850 {
// src: reasoned name

extern unsigned char DAT_145a57b40[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return DAT_145a57b40;
}
}   // namespace f4m_1407e5850

// @f4 0x1407e5850
// Main::QFrameCount   main.h:304
namespace f4m_1407e5860 {
extern uint32_t Main_iFrameCounter;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14378e3a8.
uint32_t Main_QFrameCount()
{
    return Main_iFrameCounter;
}
}   // namespace f4m_1407e5860

// @f4 0x1407e5860
// ImageSpaceManager::QHDRParameterDataFloat   imagespacemanager.h:468
namespace f4m_1407e5870 {
// src: reasoned - reads an indexed float after thirty-two leading elements.
float GetIndexedFloat32(const float* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 32];
}
}   // namespace f4m_1407e5870

// @f4 0x1407e5870
// BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem,BSTSingletonSDMOpStaticBuffer<TESWaterSystem> > >::QInitialized   bstsingleton.h:98
namespace f4m_1407e5880 {
extern void* DAT_1458d0ab0;

bool BSTSingletonSDMBase_QInitialized()
{
    return DAT_1458d0ab0 != 0;
}
}   // namespace f4m_1407e5880

// @f4 0x1407e5880
// BSTSingletonSDM<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1407e5890 {
extern void* DAT_145a57a20;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407e5890

// @f4 0x1407e5890
// BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio,BSTSingletonSDMOpStaticBuffer<BGSWaterAudio> > >::QInstance   bstsingleton.h:138
namespace f4m_1407e58a0 {
extern void* DAT_145a57a20;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407e58a0

// @f4 0x1407e58a0
// BSPortal::QMultiBoundRoomLeft   bsportal.h:128
namespace f4m_1407e58b0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* BSPortal_QMultiBoundRoomLeft(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e58b0

// @f4 0x1407e58b0
// BSPortal::QMultiBoundRoomRight   bsportal.h:131
namespace f4m_1407e58c0 {
uintptr_t BSPortal_QMultiBoundRoomRight(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1407e58c0

// @f4 0x1407e58c0
// TESWaterForm::QNoiseWindDirection0   teswaterform.h:242
namespace f4m_1407e58d0 {
// TESWaterForm_QNoiseWindDirection0: returns the float at +0x130.
// src: reasoned (name unknown)
struct Object_1407e58d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    float    value;  // 130

    float TESWaterForm_QNoiseWindDirection0();
};

float Object_1407e58d0::TESWaterForm_QNoiseWindDirection0()
{
    return value;
}
}   // namespace f4m_1407e58d0

// @f4 0x1407e58d0
// TESWaterForm::QNoiseWindDirection1   teswaterform.h:243
namespace f4m_1407e58e0 {
// TESWaterForm_QNoiseWindDirection1: returns the float at +0x134.
// src: reasoned (name unknown)
struct Object_1407e58e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint32_t unk130;  // 130
    float    value;  // 134

    float TESWaterForm_QNoiseWindDirection1();
};

float Object_1407e58e0::TESWaterForm_QNoiseWindDirection1()
{
    return value;
}
}   // namespace f4m_1407e58e0

// @f4 0x1407e58e0
// TESWaterForm::QNoiseWindDirection2   teswaterform.h:244
namespace f4m_1407e58f0 {
// TESWaterForm_QNoiseWindDirection2: returns the float at +0x138.
// src: reasoned (name unknown)
struct Object_1407e58f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    float    value;  // 138

    float TESWaterForm_QNoiseWindDirection2();
};

float Object_1407e58f0::TESWaterForm_QNoiseWindDirection2()
{
    return value;
}
}   // namespace f4m_1407e58f0

// @f4 0x1407e58f0
// TESWaterForm::QNoiseWindSpeed0   teswaterform.h:245
namespace f4m_1407e5900 {
// TESWaterForm_QNoiseWindSpeed0: returns the float at +0x13C.
// src: reasoned (name unknown)
struct Object_1407e5900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint32_t unk138;  // 138
    float    value;  // 13C

    float TESWaterForm_QNoiseWindSpeed0();
};

float Object_1407e5900::TESWaterForm_QNoiseWindSpeed0()
{
    return value;
}
}   // namespace f4m_1407e5900

// @f4 0x1407e5900
// TESWaterForm::QNoiseWindSpeed1   teswaterform.h:246
namespace f4m_1407e5910 {
// TESWaterForm_QNoiseWindSpeed1: returns the float at +0x140.
// src: reasoned (name unknown)
struct Object_1407e5910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    float    value;  // 140

    float TESWaterForm_QNoiseWindSpeed1();
};

float Object_1407e5910::TESWaterForm_QNoiseWindSpeed1()
{
    return value;
}
}   // namespace f4m_1407e5910

// @f4 0x1407e5910
// TESWaterForm::QNoiseWindSpeed2   teswaterform.h:247
namespace f4m_1407e5920 {
// TESWaterForm_QNoiseWindSpeed2: returns the float at +0x144.
// src: reasoned (name unknown)
struct Object_1407e5920 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    float TESWaterForm_QNoiseWindSpeed2();
};

float Object_1407e5920::TESWaterForm_QNoiseWindSpeed2()
{
    return value;
}
}   // namespace f4m_1407e5920

// @f4 0x1407e5920
// BSPortalSharedNode::QPortal   bsportal.h:74
namespace f4m_1407e5930 {
struct Obj {
    char m_pad_0x0[0x158];
    void* m_value;
};

void* BSPortalSharedNode_QPortal(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e5930

// @f4 0x1407e5930
// TESWaterForm::QResetNoiseTextures   teswaterform.h:280
namespace f4m_1407e5940 {
// TESWaterForm_QResetNoiseTextures: returns the byte at +0x200.
// src: reasoned (name unknown)
struct Object_1407e5940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint8_t  value;  // 200

    uint8_t TESWaterForm_QResetNoiseTextures();
};

uint8_t Object_1407e5940::TESWaterForm_QResetNoiseTextures()
{
    return value;
}
}   // namespace f4m_1407e5940

// @f4 0x1407e5940
// BSCompoundFrustum::QSkipViewFrustum   bscompoundfrustum.h:147
namespace f4m_1407e5950 {
// BSCompoundFrustum_QSkipViewFrustum: returns the byte at +0xCC.
// src: reasoned (name unknown)
struct Object_1407e5950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint32_t unkC8;  // C8
    uint8_t  value;  // CC

    uint8_t BSCompoundFrustum_QSkipViewFrustum();
};

uint8_t Object_1407e5950::BSCompoundFrustum_QSkipViewFrustum()
{
    return value;
}
}   // namespace f4m_1407e5950

// @f4 0x1407e5950
// BSWaterShaderMaterial::QStaticReflectionTexture   bswatershadermaterial.h:64
namespace f4m_1407e5960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* BSWaterShaderMaterial_QStaticReflectionTexture(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1407e5960

// @f4 0x1407e5960
// BSPortalGraphEntry::QUnboundCompoundFrustum   bsportalgraph.h:120
namespace f4m_1407e5970 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
};

void* BSPortalGraphEntry_QUnboundCompoundFrustum(UnkObject* self) {
    return &self->unk68;
}
}   // namespace f4m_1407e5970

// @f4 0x1407e5970
// TESWaterForm::QUnderwaterFogAmount   teswaterform.h:212
namespace f4m_1407e5980 {
struct Record_1407e5980
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    float value;
};
float TESWaterForm_QUnderwaterFogAmount(const Record_1407e5980* record)
{
    return record->value;
}
}   // namespace f4m_1407e5980

// @f4 0x1407e5980
// TESWaterForm::QUnderwaterFogDistFar   teswaterform.h:214
namespace f4m_1407e5990 {
// TESWaterForm_QUnderwaterFogDistFar: returns the float at +0xE0.
// src: reasoned (name unknown)
struct Object_1407e5990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    float    value;  // E0

    float TESWaterForm_QUnderwaterFogDistFar();
};

float Object_1407e5990::TESWaterForm_QUnderwaterFogDistFar()
{
    return value;
}
}   // namespace f4m_1407e5990

// @f4 0x1407e5990
// TESWaterForm::QUnderwaterFogDistNear   teswaterform.h:213
namespace f4m_1407e59a0 {
float TESWaterForm_QUnderwaterFogDistNear(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_1407e59a0

// @f4 0x1407e59a0
// BSPortalGraphEntry::QVisibleUnboundSpace   bsportalgraph.h:123
namespace f4m_1407e59b0 {
// BSPortalGraphEntry_QVisibleUnboundSpace: returns the byte at +0x138.
// src: reasoned (name unknown)
struct Object_1407e59b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint8_t  value;  // 138

    uint8_t BSPortalGraphEntry_QVisibleUnboundSpace();
};

uint8_t Object_1407e59b0::BSPortalGraphEntry_QVisibleUnboundSpace()
{
    return value;
}
}   // namespace f4m_1407e59b0

// @f4 0x1407e59b0
// TESWaterForm::QWaterMaterial   teswaterform.h:286
namespace f4m_1407e59c0 {
struct Obj {
    char m_pad_0x0[0x1f8];
    void* m_value;
};

void* TESWaterForm_QWaterMaterial(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e59c0

// @f4 0x1407e59c0
// BSWaterShaderProperty::QWaterShaderMaterial   bswatershaderproperty.h:127
namespace f4m_1407e59d0 {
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

void* BSWaterShaderProperty_QWaterShaderMaterial(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1407e59d0

// @f4 0x1407e59d0
// BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Release   bstsmartpointer.h:428
namespace f4m_1407e59e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1407e59e0

// @f4 0x1407e59f0
// NiPointer<BSCubeMapCamera>::Release   nismartpointer.h:82
namespace f4m_1407e5a00 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a00 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a00 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_1407e5a00* a_object);
};

void Object_1407e5a00::NiPointer_Release(Inner_1407e5a00* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a00

// @f4 0x1407e5a10
// NiPointer<TESWaterDisplacement>::Release   nismartpointer.h:82
namespace f4m_1407e5a20 {
// NiPointer_Release_2: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a20 {
    uint64_t unk00;  // 00

    void NiPointer_Release_2(Inner_1407e5a20* a_object);
};

void Object_1407e5a20::NiPointer_Release_2(Inner_1407e5a20* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a20

// @f4 0x1407e5a30
// NiPointer<TESWaterNormals>::Release   nismartpointer.h:82
namespace f4m_1407e5a40 {
// NiPointer_Release_3: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a40 {
    uint64_t unk00;  // 00

    void NiPointer_Release_3(Inner_1407e5a40* a_object);
};

void Object_1407e5a40::NiPointer_Release_3(Inner_1407e5a40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a40

// @f4 0x1407e5a50
// NiPointer<TESWaterObject>::Release   nismartpointer.h:82
namespace f4m_1407e5a60 {
// NiPointer_Release_4: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a60 {
    uint64_t unk00;  // 00

    void NiPointer_Release_4(Inner_1407e5a60* a_object);
};

void Object_1407e5a60::NiPointer_Release_4(Inner_1407e5a60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a60

// @f4 0x1407e5a70
// NiPointer<TESWaterReflections>::Release   nismartpointer.h:82
namespace f4m_1407e5a80 {
// NiPointer_Release_5: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a80 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a80 {
    uint64_t unk00;  // 00

    void NiPointer_Release_5(Inner_1407e5a80* a_object);
};

void Object_1407e5a80::NiPointer_Release_5(Inner_1407e5a80* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a80

// @f4 0x1407e5a90
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::RemoveAll   nitmapbase.inl:130
namespace f4m_1407e5aa0 {
struct HashEntry
{
    HashEntry* next;
};

struct HashTable
{
    virtual void Destroy(uint32_t flags);
    virtual uint32_t Hash(const void* key);
    virtual bool KeysEqual(const void* first, const void* second);
    virtual void SetEntry(HashEntry* entry);
    virtual void ClearEntry(HashEntry* entry);
    virtual HashEntry* CreateEntry();
    virtual void DeleteEntry(HashEntry* entry);

    uint32_t bucketCount;
    HashEntry** buckets;
    uint32_t entryCount;

    void NiTMapBase_RemoveAll();
};

void HashTable::NiTMapBase_RemoveAll()
{
    for (uint32_t bucket = 0; bucket < bucketCount; ++bucket)
    {
        while (buckets[bucket])
        {
            HashEntry* entry = buckets[bucket];
            buckets[bucket] = entry->next;
            ClearEntry(entry);
            DeleteEntry(entry);
        }
    }
    entryCount = 0;
}
}   // namespace f4m_1407e5aa0

// @f4 0x1407e5b40
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::RemoveAll   nitpointerlistbase.inl:16
namespace f4m_1407e5b50 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e5b50 {
    Node1407e5b50* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e5b50 {
public:
    Node1407e5b50* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListBase_RemoveAll();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node1407e5b50*);

void Owner1407e5b50::NiTPointerListBase_RemoveAll()
{
    Node1407e5b50* node = head;
    while (node) {
        Node1407e5b50* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e5b50

// @f4 0x1407e5ba0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::RemoveAt   nitmapbase.inl:82
namespace f4m_1407e5bb0 {
// NiTMapBase_RemoveAt: 276 bytes.
// Real name (PC_PDB_2019): NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData * __ptr64>::RemoveAt
// Declaration: bool NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData*>::RemoveAt(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > key)
// Decorated: ?RemoveAt@?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@QEAA_NV?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@@Z
// Original source file: Shared/Water/TESWater.cpp
// Tag it: // src: PC_PDB_2019 0x1407e5bb0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1407e5bb0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

template <class T>
class NiTPointerAllocator {
};

template <int IndexBits, int RefBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;

    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};

class Actor;

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class WadingWaterData;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

template <class Allocator, class Key, class Value>
class NiTMapBase {
public:
    typedef NiTMapItem<Key, Value> value_type;

    class AntiBloatAllocator : public Allocator {
    public:
        unsigned int size;
    };

    virtual ~NiTMapBase() {}
    virtual unsigned int hash_function(Key key) const = 0;
    virtual bool key_eq(Key lhs, Key rhs) const = 0;
    virtual void assign_value(value_type* value, Key key, Value mapped) = 0;
    virtual void clear_value(value_type* value) = 0;
    virtual value_type* malloc_value() = 0;
    virtual void free_value(value_type* value) = 0;

    bool NiTMapBase_RemoveAt(Key key);

private:
    unsigned int m_uiHashSize;
    value_type** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef NiTMapBase<NiTPointerAllocator<unsigned __int64>, ActorHandle, WadingWaterData*> WadingWaterMap;

// src: PC_PDB_2019 0x1407e5bb0
template <>
bool WadingWaterMap::NiTMapBase_RemoveAt(ActorHandle key)
{
    unsigned int bucket = hash_function(key);
    value_type* item = m_ppkHashTable[bucket];
    if (item == 0)
        return false;

    if (key_eq(key, item->first)) {
        m_ppkHashTable[bucket] = item->next;
        clear_value(item);
        free_value(item);
        --m_kAllocator.size;
        return true;
    }

    value_type* previous = item;
    item = item->next;
    while (item != 0) {
        if (key_eq(key, item->first)) {
            previous->next = item->next;
            clear_value(item);
            free_value(item);
            --m_kAllocator.size;
            return true;
        }
        previous = item;
        item = item->next;
    }
    return false;
}
}   // namespace f4m_1407e5bb0

// @f4 0x1407e5cc0
// BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407e5cd0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1407e5cd0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5cd0::BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5cd0

// @f4 0x1407e5d60
// BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407e5d70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1407e5d70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5d70::BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5d70

// @f4 0x1407e5e00
// BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407e5e10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1407e5e10 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_3(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5e10::BSTArray_RemoveFast_3(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5e10

// @f4 0x1407e5ea0
// BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407e5eb0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1407e5eb0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_4(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5eb0::BSTArray_RemoveFast_4(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5eb0

// @f4 0x1407e5f60
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407e5f70 {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPointerBSMultiBoundAABBArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace f4m_1407e5f70

// @f4 0x1407e6010
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::SetAt   nitmapbase.inl:53
namespace f4m_1407e6020 {
class Actor;
class WadingWaterData;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    unsigned int m_uiHandle;
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_uiHandle(other.m_uiHandle) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T>
class NiTPointerAllocator {
public:
};

template <class TKey, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKey, class TVAL>
class NiTMapBase {
public:
    struct AntiBloatAllocator : public TheAllocator {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKey key) const;
    virtual bool IsKeysEqual(TKey key1, TKey key2) const;
    virtual void SetValue(NiTMapItem<TKey, TVAL>* pkItem, TKey key, TVAL val);
    virtual void ClearValue(NiTMapItem<TKey, TVAL>* pkItem);
    virtual NiTMapItem<TKey, TVAL>* NewItem();
    virtual void DeleteItem(NiTMapItem<TKey, TVAL>* pkItem);

    void SetAt(TKey key, TVAL val);

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVAL>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

// src: PC_PDB_2019 0x1407e6020
template <class TheAllocator, class TKey, class TVAL>
void NiTMapBase<TheAllocator, TKey, TVAL>::SetAt(TKey key, TVAL val)
{
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKey, TVAL>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem != 0)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_kAllocator.m_uiCount++;
}

template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::SetAt(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > key, WadingWaterData* val);
}   // namespace f4m_1407e6020

// @f4 0x1407e6190
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>::SetValue   nitmapbase.inl:189
namespace f4m_1407e61a0 {
// The map this vtable slot belongs to: NiTMapBase<NiTPointerAllocator<unsigned __int64>,
// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData *>, named for the class key its
// own vtable carries. The map built on this one, NiTPointerMap with the same key and value, reaches this
// slot through the same entry, so the code is the base's.
// src: RTTI (??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
// The table's other entries hash a key, say whether two keys are the same, and pass entries to and back
// from an allocator: filling an entry in is the work left here, and it is why the map itself is not read.
// The member keeps its placeholder name - RTTI gives the class, and nothing in the executable names the slot.

struct WadingWaterData;                       // the map's value; never looked inside here

// One actor handle, the key entries are found under.
// src: RTTI (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
struct ActorHandle {
    uint32_t id;
};

// An entry of the map, as far as filling one in goes: the key it stands for and the data behind it.
struct WadingWaterMapEntry {
    void* field_00;                           // +0x00: not written here
    ActorHandle key;                          // +0x08
    WadingWaterData* data;                    // +0x10: cleared again when the entry goes back to the allocator
};

struct NiTMapBaseWadingWaterData {
    void NiTMapBase_SetValue(WadingWaterMapEntry* entry, const ActorHandle& key, WadingWaterData* data);
};

// Fills an entry with a key and the data found under it. The map is not consulted.
void NiTMapBaseWadingWaterData::NiTMapBase_SetValue(WadingWaterMapEntry* entry, const ActorHandle& key, WadingWaterData* data)
{
    // Written through a reference to the entry's own key, which takes the key first and only then points
    // the entry at its data; a plain member write here is free to move behind the write below.
    ActorHandle& slot = entry->key;
    slot = key;
    entry->data = data;
}
}   // namespace f4m_1407e61a0

// @f4 0x1407e61a0
// BSSpinLock::TryLock   bsspinlock.h:63
namespace f4m_1407e61b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// BSSpinLock::try_lock: takes the lock without waiting; the owning thread may take it again.  src: CommonLibF4 (BSLock.h)
bool BSSpinLock_TryLock(BSSpinLock* lock)
{
    const uint32_t id = GetCurrentThreadId();
    if (lock->owningThread == id) {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }
    const bool locked = _InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) == 0;
    if (locked) {
        lock->owningThread = id;
        _mm_mfence();
    }
    return locked;
}
}   // namespace f4m_1407e61b0

// @f4 0x142a685d0
// `dynamic initializer for 'TESWaterReflections::ExplosionsList''   teswater.cpp:162
namespace f4m_142a685e0 {
extern unsigned char TESWaterReflections_ExplosionsList[];
extern unsigned char DAT_145a57ad0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ExplosionsList();

void init_ExplosionsList()
{
    BSTArrayHeapAllocator_ctor(TESWaterReflections_ExplosionsList);
    BSTArrayBase_ctor(DAT_145a57ad0);
    atexit_f(destroy_ExplosionsList);
}
}   // namespace f4m_142a685e0

// @f4 0x142a686e0
// `dynamic initializer for 'TESWaterSystem::bAutoWaterSilhouetteReflections''   teswater.cpp:134
namespace f4m_142a686f0 {
struct RegistryEntry;
struct Registry
{
    virtual void Reset() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};

extern Registry* SettingT_pCollection;
extern RegistryEntry TESWaterSystem_bAutoWaterSilhouetteReflections;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
int atexit_f(void (*callback)());
void destroy_bAutoWaterSilhouetteReflections();

int init_bAutoWaterSilhouetteReflections()
{
    int32_t* context = &etMemContextS;
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&TESWaterSystem_bAutoWaterSilhouetteReflections);
    *context = previousContext;
    return atexit_f(destroy_bAutoWaterSilhouetteReflections);
}
}   // namespace f4m_142a686f0

// @f4 0x142a68740
// `dynamic initializer for 'TESWaterSystem::bForceHighDetailReflections''   teswater.cpp:135
namespace f4m_142a68750 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bForceHighDetailReflections;   // INISetting "bForceHighDetailReflections:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bForceHighDetailReflections();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceHighDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceHighDetailReflections:Water" (the key of the setting at TESWaterSystem_bForceHighDetailReflections)
void InitINISetting_bForceHighDetailReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bForceHighDetailReflections);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceHighDetailReflections);
}
}   // namespace f4m_142a68750

// @f4 0x142a687a0
// `dynamic initializer for 'TESWaterSystem::bForceLowDetailReflections''   teswater.cpp:136
namespace f4m_142a687b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bForceLowDetailReflections;   // INISetting "bForceLowDetailReflections:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bForceLowDetailReflections();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailReflections:Water" (the key of the setting at TESWaterSystem_bForceLowDetailReflections)
void InitINISetting_bForceLowDetailReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bForceLowDetailReflections);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceLowDetailReflections);
}
}   // namespace f4m_142a687b0

// @f4 0x142a68800
// `dynamic initializer for 'TESWaterSystem::bReflectExplosions''   teswater.cpp:133
namespace f4m_142a68810 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectExplosions;   // INISetting "bReflectExplosions:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bReflectExplosions();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectExplosions:Water": registers it with the INISettingCollection.
// src: STRING "bReflectExplosions:Water" (the key of the setting at TESWaterSystem_bReflectExplosions)
void InitINISetting_bReflectExplosions_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bReflectExplosions);
    etMemContextS = uiSaved;
    atexit_f(destroy_bReflectExplosions);
}
}   // namespace f4m_142a68810

// @f4 0x142a68860
// `dynamic initializer for 'TESWaterSystem::bReflectLODLand''   teswater.cpp:138
namespace f4m_142a68870 {
// Static initializer of an INI setting: registers the setting with the INISettingCollection singleton while the
// thread's memory context is set to 99, then queues the setting's destructor with atexit.

// The thread's memory-context id.
extern __declspec(thread) int etMemContextS;

class Setting;

// Collection of INI settings.  src: RTTI
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
};

void SettingT_InitCollection();
extern INISettingCollection* SettingT_pCollection;
extern Setting TESWaterSystem_bReflectLODLand;

int atexit_f(void (*func)());
void destroy_bReflectLODLand();

void init_bReflectLODLand()
{
    int savedContext = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->AddSetting(&TESWaterSystem_bReflectLODLand);
    etMemContextS = savedContext;
    atexit_f(destroy_bReflectLODLand);
}
}   // namespace f4m_142a68870

// @f4 0x142a688c0
// `dynamic initializer for 'TESWaterSystem::bReflectLODObjects''   teswater.cpp:139
namespace f4m_142a688d0 {
struct Registry;
struct Registration;
typedef void (*RegisterEntry)(Registry*, Registration*);

struct RegistryDispatch
{
    void* destructor;
    RegisterEntry registerEntry;
};

struct Registry
{
    const RegistryDispatch* dispatchTable;
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_pCollection;
extern Registration TESWaterSystem_bReflectLODObjects;

void SettingT_InitCollection();
void destroy_bReflectLODObjects();
int atexit_f(void (*cleanup)());

void init_bReflectLODObjects()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    Registry* registry = SettingT_pCollection;
    registry->dispatchTable->registerEntry(registry, &TESWaterSystem_bReflectLODObjects);
    *context = previous;
    atexit_f(destroy_bReflectLODObjects);
}
}   // namespace f4m_142a688d0

// @f4 0x142a68920
// `dynamic initializer for 'TESWaterSystem::bReflectLODTrees''   teswater.cpp:140
namespace f4m_142a68930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectLODTrees;   // INISetting "bReflectLODTrees:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bReflectLODTrees();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectLODTrees:Water": registers it with the INISettingCollection.
// src: STRING "bReflectLODTrees:Water" (the key of the setting at TESWaterSystem_bReflectLODTrees)
void InitINISetting_bReflectLODTrees_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bReflectLODTrees);
    etMemContextS = uiSaved;
    atexit_f(destroy_bReflectLODTrees);
}
}   // namespace f4m_142a68930

// @f4 0x142a68980
// `dynamic initializer for 'TESWaterSystem::bReflectSky''   teswater.cpp:141
namespace f4m_142a68990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectSky;   // INISetting "bReflectSky:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bReflectSky();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectSky:Water": registers it with the INISettingCollection.
// src: STRING "bReflectSky:Water" (the key of the setting at TESWaterSystem_bReflectSky)
void InitINISetting_bReflectSky_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bReflectSky);
    etMemContextS = uiSaved;
    atexit_f(destroy_bReflectSky);
}
}   // namespace f4m_142a68990

// @f4 0x142a689e0
// `dynamic initializer for 'TESWaterSystem::bUseBulletWaterDisplacements''   teswater.cpp:157
namespace f4m_142a689f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseBulletWaterDisplacements;   // INISetting "bUseBulletWaterDisplacements:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseBulletWaterDisplacements();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseBulletWaterDisplacements:Water": registers it with the INISettingCollection.
// src: STRING "bUseBulletWaterDisplacements:Water" (the key of the setting at TESWaterSystem_bUseBulletWaterDisplacements)
void InitINISetting_bUseBulletWaterDisplacements_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseBulletWaterDisplacements);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseBulletWaterDisplacements);
}
}   // namespace f4m_142a689f0

// @f4 0x142a68a40
// `dynamic initializer for 'TESWaterSystem::bUseCubeMapReflections''   teswater.cpp:130
namespace f4m_142a68a50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseCubeMapReflections;   // INISetting "bUseCubeMapReflections:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCubeMapReflections();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCubeMapReflections:Water": registers it with the INISettingCollection.
// src: STRING "bUseCubeMapReflections:Water" (the key of the setting at TESWaterSystem_bUseCubeMapReflections)
void InitINISetting_bUseCubeMapReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseCubeMapReflections);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCubeMapReflections);
}
}   // namespace f4m_142a68a50

// @f4 0x142a68aa0
// `dynamic initializer for 'TESWaterSystem::bUsePerWorldSpaceWaterNoise''   teswater.cpp:123
namespace f4m_142a68ab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUsePerWorldSpaceWaterNoise;   // INISetting "bUsePerWorldSpaceWaterNoise:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUsePerWorldSpaceWaterNoise();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePerWorldSpaceWaterNoise:Water": registers it with the INISettingCollection.
// src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the key of the setting at TESWaterSystem_bUsePerWorldSpaceWaterNoise)
void InitINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUsePerWorldSpaceWaterNoise);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUsePerWorldSpaceWaterNoise);
}
}   // namespace f4m_142a68ab0

// @f4 0x142a68b00
// `dynamic initializer for 'TESWaterSystem::bUseWater''   teswater.cpp:118
namespace f4m_142a68b10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWater;   // INISetting "bUseWater:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWater();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWater:Water": registers it with the INISettingCollection.
// src: STRING "bUseWater:Water" (the key of the setting at TESWaterSystem_bUseWater)
void InitINISetting_bUseWater_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWater);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWater);
}
}   // namespace f4m_142a68b10

// @f4 0x142a68b60
// `dynamic initializer for 'TESWaterSystem::bUseWaterDepth''   teswater.cpp:122
namespace f4m_142a68b70 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection_2;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterDepth;   // INIPrefSetting "bUseWaterDepth:Water"
void SettingT_InitCollection_2();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bUseWaterDepth();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDepth:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDepth:Water" (the key of the setting at TESWaterSystem_bUseWaterDepth)
void InitINIPrefSetting_bUseWaterDepth_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&TESWaterSystem_bUseWaterDepth);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterDepth);
}
}   // namespace f4m_142a68b70

// @f4 0x142a68bc0
// `dynamic initializer for 'TESWaterSystem::bUseWaterDisplacements''   teswater.cpp:156
namespace f4m_142a68bd0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection_2;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterDisplacements;   // INIPrefSetting "bUseWaterDisplacements:Water"
void SettingT_InitCollection_2();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bUseWaterDisplacements();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDisplacements:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDisplacements:Water" (the key of the setting at TESWaterSystem_bUseWaterDisplacements)
void InitINIPrefSetting_bUseWaterDisplacements_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&TESWaterSystem_bUseWaterDisplacements);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterDisplacements);
}
}   // namespace f4m_142a68bd0

// @f4 0x142a68c20
// `dynamic initializer for 'TESWaterSystem::bUseWaterHDR''   teswater.cpp:121
namespace f4m_142a68c30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterHDR;   // INISetting "bUseWaterHDR"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWaterHDR();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHDR": registers it with the INISettingCollection.
// src: STRING "bUseWaterHDR" (the key of the setting at TESWaterSystem_bUseWaterHDR)
void InitINISetting_bUseWaterHDR()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWaterHDR);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterHDR);
}
}   // namespace f4m_142a68c30

// @f4 0x142a68c80
// `dynamic initializer for 'TESWaterSystem::bUseWaterHiRes''   teswater.cpp:120
namespace f4m_142a68c90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterHiRes;   // INISetting "bUseWaterHiRes:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWaterHiRes();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHiRes:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterHiRes:Water" (the key of the setting at TESWaterSystem_bUseWaterHiRes)
void InitINISetting_bUseWaterHiRes_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWaterHiRes);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterHiRes);
}
}   // namespace f4m_142a68c90

// @f4 0x142a68ce0
// `dynamic initializer for 'TESWaterSystem::bUseWaterLOD''   teswater.cpp:158
namespace f4m_142a68cf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterLOD;   // INISetting "bUseWaterLOD:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWaterLOD();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterLOD:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterLOD:Water" (the key of the setting at TESWaterSystem_bUseWaterLOD)
void InitINISetting_bUseWaterLOD_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWaterLOD);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterLOD);
}
}   // namespace f4m_142a68cf0

// @f4 0x142a68d40
// `dynamic initializer for 'TESWaterSystem::bUseWaterReflectionBlur''   teswater.cpp:129
namespace f4m_142a68d50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterReflectionBlur;   // INISetting "bUseWaterReflectionBlur:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWaterReflectionBlur();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterReflectionBlur:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterReflectionBlur:Water" (the key of the setting at TESWaterSystem_bUseWaterReflectionBlur)
void InitINISetting_bUseWaterReflectionBlur_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWaterReflectionBlur);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterReflectionBlur);
}
}   // namespace f4m_142a68d50

// @f4 0x142a68da0
// `dynamic initializer for 'TESWaterSystem::bUseWaterReflections''   teswater.cpp:128
namespace f4m_142a68db0 {
struct IniSetting;

struct IniSettings
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern IniSettings* SettingT_pCollection_2;
extern IniSetting TESWaterSystem_bUseWaterReflections;

void SettingT_InitCollection_2();
void destroy_bUseWaterReflections();
int atexit_f(void (*cleanup)());

int init_bUseWaterReflections()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&TESWaterSystem_bUseWaterReflections);
    *context = previous;

    return atexit_f(destroy_bUseWaterReflections);
}
}   // namespace f4m_142a68db0

// @f4 0x142a68e00
// `dynamic initializer for 'TESWaterSystem::bUseWaterRefractions''   teswater.cpp:132
namespace f4m_142a68e10 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection_2;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterRefractions;   // INIPrefSetting "bUseWaterRefractions:Water"
void SettingT_InitCollection_2();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bUseWaterRefractions();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterRefractions:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterRefractions:Water" (the key of the setting at TESWaterSystem_bUseWaterRefractions)
void InitINIPrefSetting_bUseWaterRefractions_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&TESWaterSystem_bUseWaterRefractions);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterRefractions);
}
}   // namespace f4m_142a68e10

// @f4 0x142a68e60
// `dynamic initializer for 'TESWaterSystem::bUseWaterShader''   teswater.cpp:119
namespace f4m_142a68e70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterShader;   // INISetting "bUseWaterShader:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWaterShader();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterShader:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterShader:Water" (the key of the setting at TESWaterSystem_bUseWaterShader)
void InitINISetting_bUseWaterShader_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_bUseWaterShader);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWaterShader);
}
}   // namespace f4m_142a68e70

// @f4 0x142a69240
// `dynamic initializer for 'TESWaterSystem::iAnimFPS''   teswater.cpp:160
namespace f4m_142a69250 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_iAnimFPS;   // INISetting "uSurfaceFPS:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iAnimFPS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uSurfaceFPS:Water": registers it with the INISettingCollection.
// src: STRING "uSurfaceFPS:Water" (the key of the setting at TESWaterSystem_iAnimFPS)
void InitINISetting_uSurfaceFPS_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_iAnimFPS);
    etMemContextS = uiSaved;
    atexit_f(destroy_iAnimFPS);
}
}   // namespace f4m_142a69250

// @f4 0x142a692a0
// `dynamic initializer for 'TESWaterSystem::iWaterBlurAmount''   teswater.cpp:131
namespace f4m_142a692b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_iWaterBlurAmount;   // INISetting "iWaterBlurAmount:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iWaterBlurAmount();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterBlurAmount:Water": registers it with the INISettingCollection.
// src: STRING "iWaterBlurAmount:Water" (the key of the setting at TESWaterSystem_iWaterBlurAmount)
void InitINISetting_iWaterBlurAmount_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_iWaterBlurAmount);
    etMemContextS = uiSaved;
    atexit_f(destroy_iWaterBlurAmount);
}
}   // namespace f4m_142a692b0

// @f4 0x142a69300
// `dynamic initializer for 'TESWaterSystem::uMaxExteriorWaterReflections''   teswater.cpp:147
namespace f4m_142a69310 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_uMaxExteriorWaterReflections;   // INISetting "uMaxExteriorWaterReflections:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uMaxExteriorWaterReflections();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxExteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxExteriorWaterReflections:Water" (the key of the setting at TESWaterSystem_uMaxExteriorWaterReflections)
void InitINISetting_uMaxExteriorWaterReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_uMaxExteriorWaterReflections);
    etMemContextS = uiSaved;
    atexit_f(destroy_uMaxExteriorWaterReflections);
}
}   // namespace f4m_142a69310

// @f4 0x142a69360
// `dynamic initializer for 'TESWaterSystem::uMaxInteriorWaterReflections''   teswater.cpp:148
namespace f4m_142a69370 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_uMaxInteriorWaterReflections;   // INISetting "uMaxInteriorWaterReflections:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uMaxInteriorWaterReflections();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxInteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxInteriorWaterReflections:Water" (the key of the setting at TESWaterSystem_uMaxInteriorWaterReflections)
void InitINISetting_uMaxInteriorWaterReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterSystem_uMaxInteriorWaterReflections);
    etMemContextS = uiSaved;
    atexit_f(destroy_uMaxInteriorWaterReflections);
}
}   // namespace f4m_142a69370

// @f4 0x142a693c0
// `dynamic initializer for 'TESWaterDisplacement::vLastValidPosition''   teswater.cpp:166
namespace f4m_142a693d0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float TESWaterDisplacement_vLastValidPosition;
extern float DAT_145a57adc;
extern float DAT_145a57ae0;

void init_vLastValidPosition()
{
    TESWaterDisplacement_vLastValidPosition = NiPoint3_ZERO;
    DAT_145a57adc = DAT_145c08da4;
    DAT_145a57ae0 = DAT_145c08da8;
}
}   // namespace f4m_142a693d0

// @f4 0x142a69400
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a69410 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a69410

// @f4 0x142a69420
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a69430 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a69430

// @f4 0x142a69440
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a69450 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a69450

// @f4 0x142a69450
// `dynamic initializer for 'NiAnimationSDMObject''   nianimation.h:134
namespace f4m_142a69460 {
extern uint8_t NiAnimationSDMObject_f;
void* NiAnimationSDM_ctor(void*);

void* init_NiAnimationSDMObject(void) {
    return NiAnimationSDM_ctor(&NiAnimationSDMObject_f);
}
}   // namespace f4m_142a69460

// @f4 0x142a69460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a69470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a69470

// @f4 0x142a69480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a69490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a69490

// @f4 0x142a69510
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a69520 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a69520

// @f4 0x142a69530
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a69540 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a69540

// @f4 0x142a695b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a695c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a57b04;
extern float DAT_145a57b08;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a57b04 = fBS2HkScaleSC_f;
    DAT_145a57b08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a695c0

// @f4 0x142a695e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a695f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a57af4;
extern float DAT_145a57af8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a57af4 = fHk2BSScaleSC;
    DAT_145a57af8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a695f0

// @f4 0x142bbf6e0
// `dynamic atexit destructor for 'TESWaterReflections::ExplosionsList''
namespace f4m_142bbf6f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray TESWaterReflections_ExplosionsList;
void BSTArray_DestructItems_5(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_ExplosionsList()
{
    if (TESWaterReflections_ExplosionsList.heap.data) {
        BSTArray_DestructItems_5(&TESWaterReflections_ExplosionsList, 0, TESWaterReflections_ExplosionsList.base.size);
        TESWaterReflections_ExplosionsList.heap.Deallocate();
        TESWaterReflections_ExplosionsList.base.size = 0;
    }
    BSTArrayBase_dtor(&TESWaterReflections_ExplosionsList.base);
    BSTArrayHeapAllocator_dtor(&TESWaterReflections_ExplosionsList.heap);
}
}   // namespace f4m_142bbf6f0

// @f4 0x142bbf740
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbf750 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142bbf750

// @f4 0x142bbf7f0
// `dynamic atexit destructor for 'TESWaterSystem::bAutoWaterSilhouetteReflections''
namespace f4m_142bbf800 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAutoWaterSilhouetteReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bAutoWaterSilhouetteReflections;

// Exit-time destructor of the INI setting "bAutoWaterSilhouetteReflections:Water".  src: STRING "bAutoWaterSilhouetteReflections:Water" (the setting's key)
void DestroyINISetting_bAutoWaterSilhouetteReflections_Water()
{
    TESWaterSystem_bAutoWaterSilhouetteReflections.~SettingT();
}
}   // namespace f4m_142bbf800

// @f4 0x142bbf830
// `dynamic atexit destructor for 'TESWaterSystem::bForceHighDetailReflections''
namespace f4m_142bbf840 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceHighDetailReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bForceHighDetailReflections;

// Exit-time destructor of the INI setting "bForceHighDetailReflections:Water".  src: STRING "bForceHighDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceHighDetailReflections_Water()
{
    TESWaterSystem_bForceHighDetailReflections.~SettingT();
}
}   // namespace f4m_142bbf840

// @f4 0x142bbf870
// `dynamic atexit destructor for 'TESWaterSystem::bForceLowDetailReflections''
namespace f4m_142bbf880 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceLowDetailReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bForceLowDetailReflections;

// Exit-time destructor of the INI setting "bForceLowDetailReflections:Water".  src: STRING "bForceLowDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceLowDetailReflections_Water()
{
    TESWaterSystem_bForceLowDetailReflections.~SettingT();
}
}   // namespace f4m_142bbf880

// @f4 0x142bbf8b0
// `dynamic atexit destructor for 'TESWaterSystem::bReflectExplosions''
namespace f4m_142bbf8c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectExplosions:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectExplosions;

// Exit-time destructor of the INI setting "bReflectExplosions:Water".  src: STRING "bReflectExplosions:Water" (the setting's key)
void DestroyINISetting_bReflectExplosions_Water()
{
    TESWaterSystem_bReflectExplosions.~SettingT();
}
}   // namespace f4m_142bbf8c0

// @f4 0x142bbf8f0
// `dynamic atexit destructor for 'TESWaterSystem::bReflectLODLand''
namespace f4m_142bbf900 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODLand:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODLand;

// Exit-time destructor of the INI setting "bReflectLODLand:Water".  src: STRING "bReflectLODLand:Water" (the setting's key)
void DestroyINISetting_bReflectLODLand_Water()
{
    TESWaterSystem_bReflectLODLand.~SettingT();
}
}   // namespace f4m_142bbf900

// @f4 0x142bbf930
// `dynamic atexit destructor for 'TESWaterSystem::bReflectLODObjects''
namespace f4m_142bbf940 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODObjects:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODObjects;

// Exit-time destructor of the INI setting "bReflectLODObjects:Water".  src: STRING "bReflectLODObjects:Water" (the setting's key)
void DestroyINISetting_bReflectLODObjects_Water()
{
    TESWaterSystem_bReflectLODObjects.~SettingT();
}
}   // namespace f4m_142bbf940

// @f4 0x142bbf970
// `dynamic atexit destructor for 'TESWaterSystem::bReflectLODTrees''
namespace f4m_142bbf980 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODTrees:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODTrees;

// Exit-time destructor of the INI setting "bReflectLODTrees:Water".  src: STRING "bReflectLODTrees:Water" (the setting's key)
void DestroyINISetting_bReflectLODTrees_Water()
{
    TESWaterSystem_bReflectLODTrees.~SettingT();
}
}   // namespace f4m_142bbf980

// @f4 0x142bbf9b0
// `dynamic atexit destructor for 'TESWaterSystem::bReflectSky''
namespace f4m_142bbf9c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectSky:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectSky;

// Exit-time destructor of the INI setting "bReflectSky:Water".  src: STRING "bReflectSky:Water" (the setting's key)
void DestroyINISetting_bReflectSky_Water()
{
    TESWaterSystem_bReflectSky.~SettingT();
}
}   // namespace f4m_142bbf9c0

// @f4 0x142bbf9f0
// `dynamic atexit destructor for 'TESWaterSystem::bUseBulletWaterDisplacements''
namespace f4m_142bbfa00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseBulletWaterDisplacements:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseBulletWaterDisplacements;

// Exit-time destructor of the INI setting "bUseBulletWaterDisplacements:Water".  src: STRING "bUseBulletWaterDisplacements:Water" (the setting's key)
void DestroyINISetting_bUseBulletWaterDisplacements_Water()
{
    TESWaterSystem_bUseBulletWaterDisplacements.~SettingT();
}
}   // namespace f4m_142bbfa00

// @f4 0x142bbfa30
// `dynamic atexit destructor for 'TESWaterSystem::bUseCubeMapReflections''
namespace f4m_142bbfa40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseCubeMapReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseCubeMapReflections;

// Exit-time destructor of the INI setting "bUseCubeMapReflections:Water".  src: STRING "bUseCubeMapReflections:Water" (the setting's key)
void DestroyINISetting_bUseCubeMapReflections_Water()
{
    TESWaterSystem_bUseCubeMapReflections.~SettingT();
}
}   // namespace f4m_142bbfa40

// @f4 0x142bbfa70
// `dynamic atexit destructor for 'TESWaterSystem::bUsePerWorldSpaceWaterNoise''
namespace f4m_142bbfa80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUsePerWorldSpaceWaterNoise:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUsePerWorldSpaceWaterNoise;

// Exit-time destructor of the INI setting "bUsePerWorldSpaceWaterNoise:Water".  src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the setting's key)
void DestroyINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    TESWaterSystem_bUsePerWorldSpaceWaterNoise.~SettingT();
}
}   // namespace f4m_142bbfa80

// @f4 0x142bbfab0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWater''
namespace f4m_142bbfac0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWater:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWater;

// Exit-time destructor of the INI setting "bUseWater:Water".  src: STRING "bUseWater:Water" (the setting's key)
void DestroyINISetting_bUseWater_Water()
{
    TESWaterSystem_bUseWater.~SettingT();
}
}   // namespace f4m_142bbfac0

// @f4 0x142bbfaf0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterDepth''
namespace f4m_142bbfb00 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bUseWaterDepth:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterDepth;

void SettingDestructor_bUseWaterDepth_Water()
{
    TESWaterSystem_bUseWaterDepth = &DAT_142c556f0;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESWaterSystem_bUseWaterDepth);

    Setting_dtor(&TESWaterSystem_bUseWaterDepth);
}
}   // namespace f4m_142bbfb00

// @f4 0x142bbfb30
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterDisplacements''
namespace f4m_142bbfb40 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bUseWaterDisplacements:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterDisplacements;

void SettingDestructor_bUseWaterDisplacements_Water()
{
    TESWaterSystem_bUseWaterDisplacements = &DAT_142c556f0;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESWaterSystem_bUseWaterDisplacements);

    Setting_dtor(&TESWaterSystem_bUseWaterDisplacements);
}
}   // namespace f4m_142bbfb40

// @f4 0x142bbfb70
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterHDR''
namespace f4m_142bbfb80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterHDR".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterHDR;

// Exit-time destructor of the INI setting "bUseWaterHDR".  src: STRING "bUseWaterHDR" (the setting's key)
void DestroyINISetting_bUseWaterHDR()
{
    TESWaterSystem_bUseWaterHDR.~SettingT();
}
}   // namespace f4m_142bbfb80

// @f4 0x142bbfbb0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterHiRes''
namespace f4m_142bbfbc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterHiRes:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterHiRes;

// Exit-time destructor of the INI setting "bUseWaterHiRes:Water".  src: STRING "bUseWaterHiRes:Water" (the setting's key)
void DestroyINISetting_bUseWaterHiRes_Water()
{
    TESWaterSystem_bUseWaterHiRes.~SettingT();
}
}   // namespace f4m_142bbfbc0

// @f4 0x142bbfbf0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterLOD''
namespace f4m_142bbfc00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterLOD:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterLOD;

// Exit-time destructor of the INI setting "bUseWaterLOD:Water".  src: STRING "bUseWaterLOD:Water" (the setting's key)
void DestroyINISetting_bUseWaterLOD_Water()
{
    TESWaterSystem_bUseWaterLOD.~SettingT();
}
}   // namespace f4m_142bbfc00

// @f4 0x142bbfc30
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterReflectionBlur''
namespace f4m_142bbfc40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterReflectionBlur:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterReflectionBlur;

// Exit-time destructor of the INI setting "bUseWaterReflectionBlur:Water".  src: STRING "bUseWaterReflectionBlur:Water" (the setting's key)
void DestroyINISetting_bUseWaterReflectionBlur_Water()
{
    TESWaterSystem_bUseWaterReflectionBlur.~SettingT();
}
}   // namespace f4m_142bbfc40

// @f4 0x142bbfc70
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterReflections''
namespace f4m_142bbfc80 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bUseWaterReflections:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterReflections;

void SettingDestructor_bUseWaterReflections_Water()
{
    TESWaterSystem_bUseWaterReflections = &DAT_142c556f0;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESWaterSystem_bUseWaterReflections);

    Setting_dtor(&TESWaterSystem_bUseWaterReflections);
}
}   // namespace f4m_142bbfc80

// @f4 0x142bbfcb0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterRefractions''
namespace f4m_142bbfcc0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bUseWaterRefractions:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterRefractions;

void SettingDestructor_bUseWaterRefractions_Water()
{
    TESWaterSystem_bUseWaterRefractions = &DAT_142c556f0;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESWaterSystem_bUseWaterRefractions);

    Setting_dtor(&TESWaterSystem_bUseWaterRefractions);
}
}   // namespace f4m_142bbfcc0

// @f4 0x142bbfcf0
// `dynamic atexit destructor for 'TESWaterSystem::bUseWaterShader''
namespace f4m_142bbfd00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterShader:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterShader;

// Exit-time destructor of the INI setting "bUseWaterShader:Water".  src: STRING "bUseWaterShader:Water" (the setting's key)
void DestroyINISetting_bUseWaterShader_Water()
{
    TESWaterSystem_bUseWaterShader.~SettingT();
}
}   // namespace f4m_142bbfd00

// @f4 0x142bbfd30
// `dynamic atexit destructor for 'TESWaterSystem::fCubeMapRefreshRate''
namespace f4m_142bbfd40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fCubeMapRefreshRate:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fCubeMapRefreshRate;

// Exit-time destructor of the INI setting "fCubeMapRefreshRate:Water".  src: STRING "fCubeMapRefreshRate:Water" (the setting's key)
void DestroyINISetting_fCubeMapRefreshRate_Water()
{
    TESWaterSystem_fCubeMapRefreshRate.~SettingT();
}
}   // namespace f4m_142bbfd40

// @f4 0x142bbfd70
// `dynamic atexit destructor for 'TESWaterSystem::fExteriorWaterReflectionThreshold''
namespace f4m_142bbfd80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fExteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fExteriorWaterReflectionThreshold;

// Exit-time destructor of the INI setting "fExteriorWaterReflectionThreshold:Water".  src: STRING "fExteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water()
{
    TESWaterSystem_fExteriorWaterReflectionThreshold.~SettingT();
}
}   // namespace f4m_142bbfd80

// @f4 0x142bbfdb0
// `dynamic atexit destructor for 'TESWaterSystem::fInteriorWaterReflectionThreshold''
namespace f4m_142bbfdc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fInteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fInteriorWaterReflectionThreshold;

// Exit-time destructor of the INI setting "fInteriorWaterReflectionThreshold:Water".  src: STRING "fInteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fInteriorWaterReflectionThreshold_Water()
{
    TESWaterSystem_fInteriorWaterReflectionThreshold.~SettingT();
}
}   // namespace f4m_142bbfdc0

// @f4 0x142bbfdf0
// `dynamic atexit destructor for 'TESWaterSystem::fSurfaceTileSize''
namespace f4m_142bbfe00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSurfaceTileSize:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fSurfaceTileSize;

// Exit-time destructor of the INI setting "fSurfaceTileSize:Water".  src: STRING "fSurfaceTileSize:Water" (the setting's key)
void DestroyINISetting_fSurfaceTileSize_Water()
{
    TESWaterSystem_fSurfaceTileSize.~SettingT();
}
}   // namespace f4m_142bbfe00

// @f4 0x142bbfe30
// `dynamic atexit destructor for 'TESWaterSystem::fTileTextureDivisor''
namespace f4m_142bbfe40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTileTextureDivisor:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fTileTextureDivisor;

// Exit-time destructor of the INI setting "fTileTextureDivisor:Water".  src: STRING "fTileTextureDivisor:Water" (the setting's key)
void DestroyINISetting_fTileTextureDivisor_Water()
{
    TESWaterSystem_fTileTextureDivisor.~SettingT();
}
}   // namespace f4m_142bbfe40

// @f4 0x142bbfe70
// `dynamic atexit destructor for 'TESWaterSystem::fWadingWaterQuadSize''
namespace f4m_142bbfe80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWadingWaterQuadSize:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWadingWaterQuadSize;

// Exit-time destructor of the INI setting "fWadingWaterQuadSize:Water".  src: STRING "fWadingWaterQuadSize:Water" (the setting's key)
void DestroyINISetting_fWadingWaterQuadSize_Water()
{
    TESWaterSystem_fWadingWaterQuadSize.~SettingT();
}
}   // namespace f4m_142bbfe80

// @f4 0x142bbfeb0
// `dynamic atexit destructor for 'TESWaterSystem::fWadingWaterTextureRes''
namespace f4m_142bbfec0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWadingWaterTextureRes:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWadingWaterTextureRes;

// Exit-time destructor of the INI setting "fWadingWaterTextureRes:Water".  src: STRING "fWadingWaterTextureRes:Water" (the setting's key)
void DestroyINISetting_fWadingWaterTextureRes_Water()
{
    TESWaterSystem_fWadingWaterTextureRes.~SettingT();
}
}   // namespace f4m_142bbfec0

// @f4 0x142bbfef0
// `dynamic atexit destructor for 'TESWaterSystem::fWaterGroupHeightRange''
namespace f4m_142bbff00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterGroupHeightRange:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWaterGroupHeightRange;

// Exit-time destructor of the INI setting "fWaterGroupHeightRange:Water".  src: STRING "fWaterGroupHeightRange:Water" (the setting's key)
void DestroyINISetting_fWaterGroupHeightRange_Water()
{
    TESWaterSystem_fWaterGroupHeightRange.~SettingT();
}
}   // namespace f4m_142bbff00

// @f4 0x142bbff30
// `dynamic atexit destructor for 'TESWaterSystem::iAnimFPS''
namespace f4m_142bbff40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uSurfaceFPS:Water".
extern SettingT<INISettingCollection> TESWaterSystem_iAnimFPS;

// Exit-time destructor of the INI setting "uSurfaceFPS:Water".  src: STRING "uSurfaceFPS:Water" (the setting's key)
void DestroyINISetting_uSurfaceFPS_Water()
{
    TESWaterSystem_iAnimFPS.~SettingT();
}
}   // namespace f4m_142bbff40

// @f4 0x142bbff70
// `dynamic atexit destructor for 'TESWaterSystem::iWaterBlurAmount''
namespace f4m_142bbff80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iWaterBlurAmount:Water".
extern SettingT<INISettingCollection> TESWaterSystem_iWaterBlurAmount;

// Exit-time destructor of the INI setting "iWaterBlurAmount:Water".  src: STRING "iWaterBlurAmount:Water" (the setting's key)
void DestroyINISetting_iWaterBlurAmount_Water()
{
    TESWaterSystem_iWaterBlurAmount.~SettingT();
}
}   // namespace f4m_142bbff80

// @f4 0x142bbffb0
// `dynamic atexit destructor for 'TESWaterSystem::uMaxExteriorWaterReflections''
namespace f4m_142bbffc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxExteriorWaterReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_uMaxExteriorWaterReflections;

// Exit-time destructor of the INI setting "uMaxExteriorWaterReflections:Water".  src: STRING "uMaxExteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxExteriorWaterReflections_Water()
{
    TESWaterSystem_uMaxExteriorWaterReflections.~SettingT();
}
}   // namespace f4m_142bbffc0

// @f4 0x142bbfff0
// `dynamic atexit destructor for 'TESWaterSystem::uMaxInteriorWaterReflections''
namespace f4m_142bc0000 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxInteriorWaterReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_uMaxInteriorWaterReflections;

// Exit-time destructor of the INI setting "uMaxInteriorWaterReflections:Water".  src: STRING "uMaxInteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxInteriorWaterReflections_Water()
{
    TESWaterSystem_uMaxInteriorWaterReflections.~SettingT();
}
}   // namespace f4m_142bc0000
