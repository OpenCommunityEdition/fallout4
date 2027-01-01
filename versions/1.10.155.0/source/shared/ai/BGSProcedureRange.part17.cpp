#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x14001f820
// hkBaseObject::hkBaseObject   hkbaseobject.h:43
namespace f4m_14001f820 {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject hkBaseObject_ctor()
{
    return hkBaseObject();
}
}   // namespace f4m_14001f820

// @f4 0x14001f830
// hkBool::hkBool   hkbasetypes.h:611
namespace f4m_14001f830 {
// Hands the object pointer straight back.
void* hkBool_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f830

// @f4 0x1400204e0
// hknpCollisionQueryCollector::operator delete   hknpcollisionquerycollector.h:31
namespace f4m_1400204e0 {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpCollisionQueryCollector_op_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x20);
}
}   // namespace f4m_1400204e0

// @f4 0x140021080
// NiPointer<NiAVObject>::`vector deleting destructor'
namespace f4m_140021080 {
// src: PC_PDB_2019 0x140021080

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiAVObject
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiAVObject* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiAVObject*))vt[1])(o);
        }
    }
}

void* DestroyNiAVObjectPointers(NiPointer<NiAVObject>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<NiAVObject>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_140021080

// @f4 0x140021b40
// hkBaseObject::`scalar deleting destructor'
namespace f4m_140021b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

Object* hkBaseObject_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return apArg1;
}
}   // namespace f4m_140021b40

// @f4 0x140021bd0
// operator delete[]   newoverloads.inl:125
namespace f4m_140021bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void op_delete_array(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140021bd0

// @f4 0x140022d50
// NiPoint3A::Dot   nipoint3.h:302
namespace f4m_140022d50 {
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
    float NiPoint3A_Dot(Vec4* b);
};

float Vec4::NiPoint3A_Dot(Vec4* b)
{
    __m128 t = _mm_mul_ps(_mm_load_ps((float*)this), _mm_load_ps((float*)b));
    __m128 u = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, u);
    u = _mm_shuffle_ps(u, u, 0x55);
    t = _mm_add_ss(t, u);
    return _mm_cvtss_f32(t);
}
}   // namespace f4m_140022d50

// @f4 0x140022f10
// MovementParameters::GetAcceleration   movementparameters.h:94
namespace f4m_140022f10 {
// MovementParameters_GetAcceleration: float getter at offset 0x20.
// src: reasoned â€” movss getter shape.
struct Self140022f10 {
    void* f00; void* f08; void* f10; void* f18;
    float value;
};
float MovementParameters_GetAcceleration(Self140022f10* self) { return self->value; }
}   // namespace f4m_140022f10

// @f4 0x140022f30
// MovementParameters::GetAngleAcceleration   movementparameters.h:106
namespace f4m_140022f30 {
class MovementParameters;

float MovementParameters_GetAngleAcceleration(const MovementParameters* parameters)
{
    const char* fields = reinterpret_cast<const char*>(parameters);
    return *reinterpret_cast<const float*>(fields + 0x28);
}
}   // namespace f4m_140022f30

// @f4 0x140023420
// MovementParameters::GetDeceleration   movementparameters.h:98
namespace f4m_140023420 {
// MovementParameters_GetDeceleration: float getter at offset 0x24.
// src: reasoned â€” movss getter shape.
struct Self140023420 {
    void* f00; void* f08; void* f10; void* f18;
    int   f20;
    float value;
};
float MovementParameters_GetDeceleration(Self140023420* self) { return self->value; }
}   // namespace f4m_140023420

// @f4 0x140023470
// TESForm::GetDisabledOrDeleted   tesform.h:619
namespace f4m_140023470 {
class TESFileArray;
bool TESForm_GetDisabledOrDeleted(const TESForm* form)
{
    const uint8_t disabled = static_cast<uint8_t>(form->iFormFlags >> 11);
    const uint8_t deleted = static_cast<uint8_t>(form->iFormFlags >> 5);
    return (disabled & 1) || (deleted & 1);
}
}   // namespace f4m_140023470

// @f4 0x1400234c0
// TESForm::GetFormID   tesform.h:903
namespace f4m_1400234c0 {
// Object read by this accessor: the word of interest sits at 0x14.
struct Source14
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t TESForm_GetFormID(Source14* self)
{
    return self->unk14;
}
}   // namespace f4m_1400234c0

// @f4 0x140023560
// MovementParameters::GetMaxSpeed   movementparameters.h:90
namespace f4m_140023560 {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float MovementParameters_GetMaxSpeed();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::MovementParameters_GetMaxSpeed() {
    return unk1C;
}
}   // namespace f4m_140023560

// @f4 0x140023720
// MovementParameters::GetRotationSpeedMult   movementparameters.h:102
namespace f4m_140023720 {
struct Value
{
    uint32_t elements[3];
};

struct Source
{
    char prefix[16];
    Value value;
};

void MovementParameters_GetRotationSpeedMult(const Source* source, Value* destination)
{
    *destination = source->value;
}
}   // namespace f4m_140023720

// @f4 0x140023aa0
// Main::GetWorldSceneGraph   main.h:228
namespace f4m_140023aa0 {
// Global pointer this accessor returns.
extern void* Main_spWorldRoot;

// Returns the global pointer.
void* Main_GetWorldSceneGraph()
{
    return Main_spWorldRoot;
}
}   // namespace f4m_140023aa0

// @f4 0x1400248e0
// TESRace::QAngleTolerance   tesrace.h:542
namespace f4m_1400248e0 {
struct Obj {
    char m_pad_0x0[0x1d4];
    float m_value;
};

float TESRace_QAngleTolerance(Obj* self) { return self->m_value; }
}   // namespace f4m_1400248e0

// @f4 0x140024a10
// BSPathingRequest::QGoal   bspathingrequest.h:281
namespace f4m_140024a10 {
struct Object_140024a10
{
    uint8_t unk00[0x48];
    uint8_t value; // 0x48
};

// Returns the address of the member at offset 0x48.
uint8_t* BSPathingRequest_QGoal(Object_140024a10* object)
{
    return &object->value;
}
}   // namespace f4m_140024a10

// @f4 0x140025db0
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:87
namespace f4m_140025db0 {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void BGSSaveGameBuffer_ExpandBuffer(Arr* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer_SaveData(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            BGSSaveGameBuffer_ExpandBuffer(self, n);
        *(uint32_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, arg2, type, 4, arg5);
    }
}
}   // namespace f4m_140025db0

// @f4 0x140026160
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140026160 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_2(S* self, void* a, void* b)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    void* tmp;
    BSTBTreePolicy_InsertEntry(self, &self->cur, a, b, &tmp, false);
}
}   // namespace f4m_140026160

// @f4 0x140026a20
// NiPoint3A::Unitize   nipoint3.h:272
namespace f4m_140026a20 {
extern __m128 DirectX_g_XMInfinity;

void NiPoint3A_Unitize(void* p)
{
    float* pf = (float*)p;
    __m128 v = _mm_load_ps(pf);
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(s, s, 0x99);
    s = _mm_add_ss(s, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    s = _mm_add_ss(s, t);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(s, s, 0));
    __m128 zero = _mm_setzero_ps();
    __m128 cd = _mm_load_ps((float*)&DirectX_g_XMInfinity);
    __m128 m1 = _mm_cmpneq_ps(len, zero);
    __m128 m2 = _mm_cmpneq_ps(cd, len);
    __m128 r = _mm_and_ps(_mm_div_ps(v, len), m1);
    r = _mm_and_ps(r, m2);
    _mm_store_ps(pf, r);
}
}   // namespace f4m_140026a20

// @f4 0x140026ed0
// hkBaseObject::__first_virtual_table_function__   hkbaseobject.h:38
namespace f4m_140026ed0 {
class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
};

// src: PC_PDB_2019 0x140026ed0
void hkBaseObject::__first_virtual_table_function__()
{
}
}   // namespace f4m_140026ed0

// @f4 0x140027210
// hkMemoryRouter::getInstance   hkmemoryrouter.h:150
namespace f4m_140027210 {
// src: PC_PDB_2019 0x140027210

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
};

hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}
}   // namespace f4m_140027210

// @f4 0x140027270
// hkMemoryRouter::heap   hkmemoryrouter.h:96
namespace f4m_140027270 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
};

class hkLifoAllocator {
public:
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
};

class hkMemoryRouter {
public:
    hkLifoAllocator m_stack;             // 0x00, 80 bytes
    hkMemoryAllocator* m_temp;           // 0x50
    hkMemoryAllocator* m_heap;           // 0x58
    hkMemoryAllocator* m_debug;          // 0x60
    hkMemoryAllocator* m_solver;         // 0x68
    void* m_userData;                    // 0x70
    unsigned int m_refObjLocalStore;     // 0x78
    hkMemoryAllocator& heap();
};

// src: PC_PDB_2019 0x140027270
hkMemoryAllocator& hkMemoryRouter::heap() {
    return *m_heap;
}
}   // namespace f4m_140027270

// @f4 0x1429a0e00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a0e10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a0e10

// @f4 0x1429a15b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a15c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a15c0

// @f4 0x1429a15d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a15e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a15e0
