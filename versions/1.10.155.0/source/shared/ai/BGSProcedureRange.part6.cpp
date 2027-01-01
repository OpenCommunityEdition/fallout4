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

// @f4 0x14001f380
// BSTObjectArenaScrapAlloc::BSTObjectArenaScrapAlloc   bstobjectarena.h:617
namespace f4m_14001f380 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

void* BSTObjectArenaScrapAlloc_ctor(void* first)
{
    BSTObjectArenaScrapAllocBase_ctor(first);
    return first;
}
}   // namespace f4m_14001f380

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

// @f4 0x1400202d0
// BSTObjectArenaScrapAlloc::~BSTObjectArenaScrapAlloc   bstobjectarena.h:620
namespace f4m_1400202d0 {
extern void BSTObjectArenaScrapAllocBase_dtor();

void BSTObjectArenaScrapAlloc_dtor()
{
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace f4m_1400202d0

// @f4 0x1400204a0
// hknpClosestHitCollector::operator delete   hknpclosesthitcollector.h:22
namespace f4m_1400204a0 {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpClosestHitCollector_op_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x90);
}
}   // namespace f4m_1400204a0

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

// @f4 0x140027200
// hknpClosestHitCollector::getHits   hknpclosesthitcollector.inl:38
namespace f4m_140027200 {
class hknpCollisionResult;
class hknpClosestHitCollector { public: unsigned __int64 prefix[3]; unsigned char hitStorage[1]; virtual const hknpCollisionResult* getHits() const; };
// src: PC_PDB_2019 0x140027200
const hknpCollisionResult* hknpClosestHitCollector::getHits() const {
 return reinterpret_cast<const hknpCollisionResult*>(hitStorage);
}
}   // namespace f4m_140027200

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
