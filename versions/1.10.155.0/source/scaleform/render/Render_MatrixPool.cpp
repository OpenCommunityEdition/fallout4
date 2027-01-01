#include "f4_common.h"
#include <atomic>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14233f140
// Scaleform::Render::MatrixPoolImpl::MatrixPool::MatrixPool   render_matrixpool.cpp:401
namespace f4m_14233f150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    char padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb868[];

Object* MatrixPoolImpl_MatrixPool_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    void* ownVtable = DAT_142eeb868;
    apArg1->m0 = ownVtable;
    (&apArg1->m30)[0] = apArg2;
    apArg1->m38 = apArg1;
    Object2* sub;
    sub = (Object2*)&apArg1->m40;
    sub->m0 = &apArg1->m40;
    (&sub->m8)[0] = sub;
    Object3* sub2 = (Object3*)&apArg1->m50;
    sub2->m0 = &apArg1->m50;
    (&sub2->m8)[0] = sub2;
    Object4* sub3 = (Object4*)&apArg1->m60;
    sub3->m0 = &apArg1->m60;
    sub3->m8 = sub3;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    return apArg1;
}
}   // namespace f4m_14233f150

// @f4 0x14233f1b0
// Scaleform::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool,73>::~RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool,73>
namespace f4m_14233f1c0 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_14233f1c0

// @f4 0x14233f1c0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,73>::~RefCountBaseStatImpl<Scaleform::RefCountImpl,73>
namespace f4m_14233f1d0 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBaseStatImpl_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_14233f1d0

// @f4 0x14233f1d0
// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::~EntryHandleTable   render_matrixpool.cpp:168
namespace f4m_14233f1e0 {
// Does nothing (an empty override or callback).
void MatrixPoolImpl_EntryHandleTable_dtor()
{
}
}   // namespace f4m_14233f1e0

// @f4 0x14233f1e0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::~MatrixPool   render_matrixpool.cpp:405
namespace f4m_14233f1f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    Object3* m68; // +0x68
    uint8_t pad70[0x10];
    void* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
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
    virtual void vf12(void*);
};

extern Object6* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eeb868[];
void Scaleform_RefCountImplCore_dtor(Object*);

void MatrixPoolImpl_MatrixPool_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eeb868;
    Object2* sub = (Object2*)&apArg1->m60;
    if ((void*)sub->m8 != (void*)sub)
    {
        Object3* value2;
        do
        {
            value2 = apArg1->m68;
            apArg1->m68->m0->m8 = apArg1->m68->m8;
            value2->m8->m0 = value2->m0;
            (*(__int64*)&value2->m0) = -1;
            (*(__int64*)&value2->m8) = -1;
            void* value6 = apArg1->m80;
            apArg1->m18 += -0xfe0;
            --apArg1->m20;
            if (value6 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value6);
            }
            apArg1->m80 = value2;
        } while ((void*)sub->m8 != (void*)sub);
    }
    if (apArg1->m80 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m80);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_14233f1f0

// @f4 0x14233f2c0
// Scaleform::Render::MatrixPoolImpl::HMatrix::operator=   render_matrixpool.cpp:384
namespace f4m_14233f2d0 {
struct SharedOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int64_t freeBytes;
};

// The header of the block a shared entry lives in.
struct SharedPage {
    void* unk00;
    void* unk08;
    SharedOwner* owner;
    uint16_t unk18;
    uint16_t freeUnits;
};

// A reference-counted entry inside a pooled block.
struct SharedEntry {
    void* text;
    int32_t refCount;
    int16_t pageOffset;
    uint8_t units;

    SharedPage* GetPage() { return reinterpret_cast<SharedPage*>(reinterpret_cast<uint8_t*>(this) + pageOffset); }
};

struct SharedNode {
    SharedEntry* entry;
};

extern SharedNode MatrixPoolImpl_HMatrix_NullHandle;

void MatrixPoolImpl_EntryHandle_ReleaseHandle(void* text);

// A handle to a shared node; the static empty node is not counted.
struct SharedHandle {
    SharedNode* node;

    void MatrixPoolImpl_HMatrix_op_assign(const SharedHandle& other);
};

// Copies another handle, taking a reference on its entry and dropping the old one.
void SharedHandle::MatrixPoolImpl_HMatrix_op_assign(const SharedHandle& other) {
    if (other.node != &MatrixPoolImpl_HMatrix_NullHandle)
        ++other.node->entry->refCount;
    if (node != &MatrixPoolImpl_HMatrix_NullHandle) {
        SharedEntry* entry = node->entry;
        if (--entry->refCount == 0) {
            SharedPage* page = entry->GetPage();
            page->freeUnits += static_cast<uint16_t>(entry->units << 4);
            page->owner->freeBytes += entry->units << 4;
            MatrixPoolImpl_EntryHandle_ReleaseHandle(entry->text);
            entry->text = 0;
        }
    }
    node = other.node;
}
}   // namespace f4m_14233f2d0

// @f4 0x14233f360
// Scaleform::Render::operator==   render_matrix2x4.h:310
namespace f4m_14233f370 {
extern "C" {
    int32_t memcmp_f(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_op_equals(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_f(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_14233f370

// @f4 0x14233f380
// Scaleform::Render::operator==   render_matrix3x4.h:270
namespace f4m_14233f390 {
extern "C" {
    int32_t memcmp_f(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_op_equals_2(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x30;
    int32_t result = memcmp_f(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_14233f390

// @f4 0x14233f3a0
// Scaleform::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool,73>::`scalar deleting destructor'
namespace f4m_14233f3b0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f3b0

// @f4 0x14233f3e0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,73>::`scalar deleting destructor'
namespace f4m_14233f3f0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f3f0

// @f4 0x14233f420
// Scaleform::Render::MatrixPoolImpl::MatrixPool::`scalar deleting destructor'
namespace f4m_14233f430 {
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
void MatrixPoolImpl_MatrixPool_dtor(void* apThis);

void* MatrixPoolImpl_MatrixPool_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	MatrixPoolImpl_MatrixPool_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f430

// @f4 0x14233f490
// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::AllocEntry   render_matrixpool.cpp:211
namespace f4m_14233f4a0 {
struct MatrixPoolListNode
{
    MatrixPoolListNode* pPrev;
    MatrixPoolListNode* pNext;

    bool IsEmpty() const { return pNext == this; }
};

struct MatrixPoolEntryHandle
{
    void* pHeader;
};

struct MatrixPoolHandlePage : MatrixPoolListNode
{
    int UseCount;
    MatrixPoolEntryHandle* pFreeList;
};

struct MatrixPoolEntryHandleTable
{
    char pad0[0x10];
    MatrixPoolListNode FullPages;
    MatrixPoolListNode PartiallyFreePages;
};

extern "C" bool MatrixPoolImpl_EntryHandleTable_allocEntryPage(MatrixPoolEntryHandleTable* table);

// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::AllocEntry  // src: PDB 1.10.155
MatrixPoolEntryHandle* MatrixPoolImpl_EntryHandleTable_AllocEntry(MatrixPoolEntryHandleTable* table, void* header)
{
    if (table->PartiallyFreePages.IsEmpty() && !MatrixPoolImpl_EntryHandleTable_allocEntryPage(table))
        return nullptr;

    MatrixPoolHandlePage* page = (MatrixPoolHandlePage*)table->PartiallyFreePages.pNext;
    MatrixPoolEntryHandle* freeEntry = (MatrixPoolEntryHandle*)page->pFreeList;
    void* nextHeader = freeEntry->pHeader;
    ++page->UseCount;
    page->pFreeList = (MatrixPoolEntryHandle*)nextHeader;
    if (freeEntry->pHeader == nullptr)
    {
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        page->pPrev = (MatrixPoolListNode*)-1;
        page->pNext = (MatrixPoolListNode*)-1;

        page->pPrev = (MatrixPoolListNode*)table->FullPages.pPrev;
        page->pNext = (MatrixPoolListNode*)&table->FullPages;
        table->FullPages.pPrev->pNext = (MatrixPoolListNode*)page;
        table->FullPages.pPrev = (MatrixPoolListNode*)page;
    }
    freeEntry->pHeader = header;
    return freeEntry;
}
}   // namespace f4m_14233f4a0

// @f4 0x14233f530
// Scaleform::Render::MatrixPoolImpl::DataPage::CopyData   render_matrixpool.cpp:115
namespace f4m_14233f540 {
extern "C" void* memmove_f(void* dest, const void* src, size_t count);

struct Node_14233f540 {
    Node_14233f540* prev;
    uint32_t unk08;
    uint16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
};

extern "C" void MatrixPoolImpl_DataPage_CopyData(Node_14233f540* self, Node_14233f540* dest, Node_14233f540* src)
{
    if (dest == src) {
        return;
    }
    uint32_t size = static_cast<uint32_t>(src->unk0e) << 4;
    memmove_f(dest, src, static_cast<int64_t>(static_cast<int32_t>(size)));
    Node_14233f540* prev = dest->prev;
    dest->unk0c = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(self) - reinterpret_cast<uintptr_t>(dest));
    *reinterpret_cast<Node_14233f540**>(prev) = dest;
}
}   // namespace f4m_14233f540

// @f4 0x14233f5b0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::CreateMatrix   render_matrixpool.cpp:479
namespace f4m_14233f5c0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 MatrixPoolImpl_MatrixPool_createMatrixHelper(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* MatrixPoolImpl_MatrixPool_CreateMatrix(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = MatrixPoolImpl_MatrixPool_createMatrixHelper(auiArg0, auiArg2, auiArg3, (unsigned int)auiArg4);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f5c0

// @f4 0x14233f5e0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::CreateMatrix   render_matrixpool.cpp:471
namespace f4m_14233f5f0 {
extern unsigned char Render_Cxform_Identity[];

// The result object holds the handle returned by the pool.  // src: PDB 1.10.155
typedef void* HMatrix;

// src: PDB 1.10.155
void* MatrixPoolImpl_MatrixPool_createMatrixHelper(void* pPool, const void* pMatrix, const unsigned char* pCxform, unsigned int formatBits);

HMatrix* MatrixPoolImpl_MatrixPool_CreateMatrix_2(void* pPool, HMatrix* pResult, const void* pMatrix, unsigned int formatBits)
{
    *pResult = MatrixPoolImpl_MatrixPool_createMatrixHelper(pPool, pMatrix, Render_Cxform_Identity, formatBits);
    return pResult;
}
}   // namespace f4m_14233f5f0

// @f4 0x14233f610
// Scaleform::Render::MatrixPoolImpl::MatrixPool::CreateMatrix   render_matrixpool.cpp:483
namespace f4m_14233f620 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 MatrixPoolImpl_MatrixPool_createMatrixHelper_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* MatrixPoolImpl_MatrixPool_CreateMatrix_3(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = MatrixPoolImpl_MatrixPool_createMatrixHelper_2(auiArg0, auiArg2, auiArg3, (unsigned int)auiArg4);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f620

// @f4 0x14233f640
// Scaleform::Render::MatrixPoolImpl::MatrixPool::CreateMatrix   render_matrixpool.cpp:475
namespace f4m_14233f650 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern char Render_Cxform_Identity[];
unsigned __int64 MatrixPoolImpl_MatrixPool_createMatrixHelper_2(unsigned __int64, unsigned __int64, void*);

Arg1* MatrixPoolImpl_MatrixPool_CreateMatrix_4(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = MatrixPoolImpl_MatrixPool_createMatrixHelper_2(auiArg0, auiArg2, Render_Cxform_Identity);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f650

// @f4 0x14233f670
// Scaleform::Render::MatrixPoolImpl::MatrixPool::CreateMatrix   render_matrixpool.cpp:467
namespace f4m_14233f680 {
extern uint8_t Render_Matrix2x4_Identity[]; // the type descriptor
extern uint8_t Render_Cxform_Identity[]; // the type name

// src: reasoned (a handle returned by value)
struct Handle_14233f680
{
    Handle_14233f680(void* p) : pointer(p) {}

    void* pointer;
};

// src: reasoned
struct Registry_14233f680
{
    Handle_14233f680 MatrixPoolImpl_MatrixPool_CreateMatrix_5(uint32_t flags);
    void*            MatrixPoolImpl_MatrixPool_createMatrixHelper(void* type, void* name, uint32_t flags);
};

// Looks the registered type up and returns its handle.
Handle_14233f680 Registry_14233f680::MatrixPoolImpl_MatrixPool_CreateMatrix_5(uint32_t flags)
{
    return Handle_14233f680(MatrixPoolImpl_MatrixPool_createMatrixHelper(Render_Matrix2x4_Identity, Render_Cxform_Identity, flags));
}
}   // namespace f4m_14233f680

// @f4 0x14233f7c0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::MemorySqueeze   render_matrixpool.cpp:488
namespace f4m_14233f7d0 {
extern "C" bool MatrixPoolImpl_MatrixPool_squeezeMemoryRange(void* self, void* a, void* b, uint32_t c);

struct Cls_14233f7d0 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    uint64_t unk28;
    uint8_t unk30[0x38];
    void* unk68;
    uint8_t unk70[8];
    void* unk78;
};

extern "C" bool MatrixPoolImpl_MatrixPool_MemorySqueeze(Cls_14233f7d0* self, uint32_t mode)
{
    if (mode != 2) {
        uint64_t r8 = (self->unk18 + self->unk18 * 2) >> 5;
        if (self->unk28 < r8) {
            return false;
        }
    }
    if (mode == 0) {
        void* rdx = self->unk78;
        if (rdx != nullptr) {
            void** r8 = static_cast<void**>(self->unk68);
            if (MatrixPoolImpl_MatrixPool_squeezeMemoryRange(self, rdx, *r8, 0)) {
                return true;
            }
        }
    }
    void* rdx = self->unk68;
    void* r8 = *static_cast<void**>(rdx);
    return MatrixPoolImpl_MatrixPool_squeezeMemoryRange(self, rdx, r8, mode);
}
}   // namespace f4m_14233f7d0

// @f4 0x14233f8f0
// Scaleform::Render::MatrixPoolImpl::DataHeader::Release   render_matrixpool.cpp:244
namespace f4m_14233f900 {
extern "C" void MatrixPoolImpl_EntryHandle_ReleaseHandle(void* self);

struct FUN_14233f900_Struct {
    void* unk00;
    uint32_t unk08;
    int16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
    uint8_t unk10[0x0a];
    int16_t unk1a;
};

extern "C" void MatrixPoolImpl_DataHeader_Release(FUN_14233f900_Struct* self)
{
    if (--self->unk08 == 0) {
        uint16_t ax = (uint16_t)self->unk0e << 4;
        int64_t rdx = self->unk0c;
        int16_t* p1 = reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(self) + rdx + 0x1a);
        *p1 += static_cast<int16_t>(ax);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t eax = (uint32_t)self->unk0e << 4;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + rdx + 0x10);
        uint64_t* p2 = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x28);
        *p2 += static_cast<int64_t>(static_cast<int32_t>(eax));
        MatrixPoolImpl_EntryHandle_ReleaseHandle(self->unk00);
        self->unk00 = nullptr;
    }
}
}   // namespace f4m_14233f900

// @f4 0x14233f940
// Scaleform::Render::MatrixPoolImpl::EntryHandle::ReleaseHandle   render_matrixpool.cpp:136
namespace f4m_14233f950 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Node_14233f950 {
    Node_14233f950* prev;
    Node_14233f950* next;
    uint32_t count;
    uint32_t unk14;
    Node_14233f950* unk18;
    Node_14233f950* unk20;
};

extern "C" void MatrixPoolImpl_EntryHandle_ReleaseHandle(Node_14233f950* self)
{
    Node_14233f950* r8 = reinterpret_cast<Node_14233f950*>(reinterpret_cast<uintptr_t>(self) & 0xfffffffffffff800ULL);
    Node_14233f950* r9 = self;

    if (r8->unk18 == nullptr) {
        Node_14233f950* rdx = r8->prev;
        Node_14233f950* rax = r8->next;
        rdx->next = rax;
        rax = r8->prev;
        rdx = r8->next;
        rdx->prev = rax;
        Node_14233f950* rcx = r8->unk20;
        r8->prev = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
        r8->next = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
        rax = *reinterpret_cast<Node_14233f950**>(reinterpret_cast<uint8_t*>(rcx) + 0x28);
        rcx = reinterpret_cast<Node_14233f950*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        r8->next = rax;
        r8->prev = rcx;
        rax = rcx->next;
        rax->prev = r8;
        rcx->next = r8;
    }

    Node_14233f950* rax = r8->unk18;
    r9->prev = rax;
    --r8->count;
    r8->unk18 = r9;

    if (r8->count != 0) {
        return;
    }

    Node_14233f950* rcx = r8->prev;
    rax = r8->next;
    rcx->next = rax;
    rcx = r8->next;
    rax = r8->prev;
    rcx->prev = rax;
    r8->prev = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
    r8->next = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
    rcx = static_cast<Node_14233f950*>(Scaleform_Memory_pGlobalHeap);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    reinterpret_cast<void(*)(void*, Node_14233f950*)>(vtbl[0xc])(rcx, r8);
}
}   // namespace f4m_14233f950

// @f4 0x14233f9e0
// Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::DataPage>::RemoveNode   sf_list.h:49
namespace f4m_14233f9f0 {
// A node of an intrusive doubly linked list: next at +0, previous at +8.
struct ListNode
{
	ListNode* m_next;
	ListNode* m_prev;

	void Scaleform_ListNode_RemoveNode();
};

// Takes the node out of its list and marks its links as unlinked.
void ListNode::Scaleform_ListNode_RemoveNode()
{
	m_next->m_prev = m_prev;
	m_prev->m_next = m_next;
	m_next = reinterpret_cast<ListNode*>(-1);
	m_prev = reinterpret_cast<ListNode*>(-1);
}
}   // namespace f4m_14233f9f0

// @f4 0x14233fa10
// Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::HandlePageBase>::RemoveNode   sf_list.h:49
namespace f4m_14233fa20 {
struct ListNode {
    ListNode* prev;
    ListNode* next;
};

void Scaleform_ListNode_RemoveNode_2(ListNode* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode*)-1;
    node->next = (ListNode*)-1;
}
}   // namespace f4m_14233fa20

// @f4 0x14233fa40
// Scaleform::Render::MatrixPoolImpl::HMatrix::SetCxform   render_matrixpool.cpp:339
namespace f4m_14233fa50 {
struct ValueData {
    uint64_t header;
    uint32_t size;
    uint16_t capacity;
    uint8_t subtype;
    uint8_t flags;
};

struct ValueHandle {
    ValueData* data;
};

struct ValuePool;
struct PoolOwner {
    void* allocator;
    ValuePool* pool;
};

struct ValuePage {
    uint8_t pageHeader[0x20];
    PoolOwner* owner;
};

struct VectorPair {
    __m128 first;
    __m128 second;
};

extern const VectorPair Render_Cxform_Identity;
extern const uint8_t MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[][5];

bool Render_Cxform_op_equals(const VectorPair*, const VectorPair*);
void MatrixPoolImpl_MatrixPool_reallocMatrixData(ValuePool*, ValueHandle*, uint32_t);

struct ValueBuffer {
    ValueHandle* handle;

    void MatrixPoolImpl_HMatrix_SetCxform(const VectorPair& value);
};

void ValueBuffer::MatrixPoolImpl_HMatrix_SetCxform(const VectorPair& value)
{
    if (!(handle->data->flags & 1)) {
        if (Render_Cxform_op_equals(&value, &Render_Cxform_Identity)) {
            return;
        }

        ValueHandle* current = handle;
        const uint32_t flags = current->data->flags | 1;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(current) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        MatrixPoolImpl_MatrixPool_reallocMatrixData(page->owner->pool, current, flags);
    }

    ValueData* data = handle->data;
    const size_t slot = MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[data->flags & 0xf][0] + size_t(1);
    __m128* destination = reinterpret_cast<__m128*>(data) + slot;
    destination[0] = value.first;
    destination[1] = value.second;
}
}   // namespace f4m_14233fa50

// @f4 0x14233fc50
// Scaleform::Render::MatrixPoolImpl::HMatrix::SetMatrix3D   render_matrixpool.cpp:327
namespace f4m_14233fc60 {
struct Block_14233fc60
{
    uint8_t pad[0xf];
    uint8_t type : 4;       // 0xf
    uint8_t dirty : 1;
    uint8_t pad2 : 3;
    uint8_t data[1];        // 0x10
};

struct Mat_14233fc60
{
    uint32_t m[12];

    Mat_14233fc60& operator=(const Mat_14233fc60& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        return *this;
    }
};

struct Row_14233fc60
{
    uint8_t pad[0x10];
    Mat_14233fc60 mat;
};

struct Context_14233fc60
{
    char pad[8];
    void* owner;            // 0x08
};

struct Page_14233fc60
{
    char pad[0x20];
    Context_14233fc60* context;     // 0x20
};

extern uint8_t Render_Matrix3x4_Identity[];
extern uint8_t DAT_143872fd4[];

void MatrixPoolImpl_MatrixPool_reallocMatrixData(void* owner, Block_14233fc60** slot, uint32_t flags);

struct Holder_14233fc60
{
    Block_14233fc60** slot;

    void MatrixPoolImpl_HMatrix_SetMatrix3D(const Mat_14233fc60* src);
};

void Holder_14233fc60::MatrixPoolImpl_HMatrix_SetMatrix3D(const Mat_14233fc60* src)
{
    Block_14233fc60** s = slot;
    uint8_t flags = ((uint8_t*)*s)[0xf];
    if (!(flags & 0x10))
    {
        if (memcmp(src, Render_Matrix3x4_Identity, 0x30) == 0)
            return;
        Page_14233fc60* page = (Page_14233fc60*)((uint64_t)s & 0xfffffffffffff800ull);
        MatrixPoolImpl_MatrixPool_reallocMatrixData(page->context->owner, s, flags | 0x10);
    }
    Block_14233fc60* block = *slot;
    Row_14233fc60* row = (Row_14233fc60*)((char*)block + (int)(DAT_143872fd4[block->type * 5] << 4));
    row->mat = *src;
}
}   // namespace f4m_14233fc60

// @f4 0x14233fd40
// Scaleform::Render::MatrixPoolImpl::HMatrix::SetTextureMatrix   render_matrixpool.cpp:351
namespace f4m_14233fd50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233fd50
extern "C" int memcmp(const void* a, const void* b, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Render_Matrix2x4_Identity;
    inline void        SetMatrix(const Matrix2x4 &m);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend bool                operator == (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
        return memcmp(m1.M, m2.M, sizeof(Matrix2x4<T>)) == 0;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
struct HandlePage;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline HandlePage* GetHandlePage();
    void ReallocToFormat(unsigned formatBits);
    void ReallocAddElement(ElementIndex index);
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
    inline bool      FormatHasElement(ElementIndex index) const;
};
class EntryHandleTable
{
    friend struct EntryHandle;
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static ElementIndex toTextureElementIndex(unsigned index)
    {
        return (ElementIndex)(Element_T0 + index);
    }
public:
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
    friend struct EntryHandle;
private:
    bool        reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct HandlePageBase : ListNode<HandlePageBase>
{
    unsigned          UseCount;
    EntryHandle*      pFreeList;
    EntryHandleTable* pTable;
};
struct HandlePage : HandlePageBase
{
};
inline HandlePage* EntryHandle::GetHandlePage()
{
    return (HandlePage*)(UPInt(this) & ~UPInt(Pool_HandlePageMask));
}
void EntryHandle::ReallocToFormat(unsigned formatBits)
{
    GetHandlePage()->pTable->pPool->reallocMatrixData(this, formatBits);
}
void EntryHandle::ReallocAddElement(ElementIndex index)
{
    ReallocToFormat(pHeader->GetFormatBits() | (1 << index));
}
void HMatrix::SetTextureMatrix(const Matrix2F& m, unsigned index)
{
    ElementIndex e = toTextureElementIndex(index);
    if (!pHandle->FormatHasElement(e))
    {
        if (m == Matrix2F::Render_Matrix2x4_Identity)
            return;
        pHandle->ReallocAddElement(e);
    }
    *pHandle->GetTextureMatrixPtr(e) = m;
}
}}}
}   // namespace f4m_14233fd50

// @f4 0x14233fe40
// Scaleform::Render::MatrixPoolImpl::HMatrix::SetUserData   render_matrixpool.cpp:364
namespace f4m_14233fe50 {
struct ValueData
{
    uint64_t header;
    uint32_t size;
    union
    {
        uint32_t attributes;
        struct
        {
            uint16_t capacity;
            uint8_t subtype;
            uint8_t flags;
        } fields;
    };
};

struct ValueHandle
{
    ValueData* data;
};

struct ValuePool;
struct PoolOwner
{
    void* allocator;
    ValuePool* pool;
};

struct ValuePage
{
    unsigned char pageHeader[0x20];
    PoolOwner* owner;
};

extern const uint8_t DAT_143872fd3[][5];
void MatrixPoolImpl_MatrixPool_reallocMatrixData(ValuePool* pool, ValueHandle* handle, uint32_t flags);

struct ValueBuffer
{
    ValueHandle* handle;

    void MatrixPoolImpl_HMatrix_SetUserData(const void* source, size_t size);
};

void ValueBuffer::MatrixPoolImpl_HMatrix_SetUserData(const void* source, size_t size)
{
    if (!(handle->data->fields.flags & 8))
    {
        if (!source)
            return;

        const uint32_t flags = (handle->data->attributes >> 24) | 8;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(handle) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        MatrixPoolImpl_MatrixPool_reallocMatrixData(page->owner->pool, handle, flags);
    }

    ValueData* data = handle->data;
    const int offset = DAT_143872fd3[data->fields.flags & 0xf][0] * 16;
    unsigned char* destination = reinterpret_cast<unsigned char*>(data + 1) + offset;
    if (source)
    {
        memcpy(destination, source, size);
        return;
    }
    memset(destination, 0, size);
}
}   // namespace f4m_14233fe50

// @f4 0x14233fef0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::allocData   render_matrixpool.cpp:566
namespace f4m_14233ff00 {
extern "C" bool MatrixPoolImpl_MatrixPool_ensureAllocSpace(void* self, uint64_t size);

struct Cls_14233ff00 {
    uint8_t unk00[0x70];
    uint8_t* unk70;
};

extern "C" void* MatrixPoolImpl_MatrixPool_allocData(Cls_14233ff00* self, uint64_t size, void* ptr)
{
    uint8_t* rax = self->unk70;
    uint64_t rdi = size + 0x10;
    if (rax != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(rax + 0x18);
        if (static_cast<uint64_t>(v) >= rdi) {
            goto alloc;
        }
    }
    if (!MatrixPoolImpl_MatrixPool_ensureAllocSpace(self, rdi)) {
        return nullptr;
    }
alloc:
    {
        uint8_t* rcx = self->unk70;
        uint64_t rbx = size >> 4;
        uint16_t ax = *reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint16_t* r8 = reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint8_t* rdx = rcx - ax + 0x1000;
        uint8_t bl = static_cast<uint8_t>(rbx) + 1;
        uint16_t cx = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(rcx) - reinterpret_cast<uintptr_t>(rdx));
        *reinterpret_cast<uint16_t*>(rdx + 0xc) = cx;
        *reinterpret_cast<void**>(rdx) = ptr;
        *reinterpret_cast<uint32_t*>(rdx + 8) = 1;
        *reinterpret_cast<uint8_t*>(rdx + 0xe) = bl;
        *reinterpret_cast<uint8_t*>(rdx + 0xf) = 0;
        *r8 = static_cast<uint16_t>(*r8 - static_cast<uint16_t>(rdi));
        return rdx;
    }
}
}   // namespace f4m_14233ff00

// @f4 0x14233ff90
// Scaleform::Render::MatrixPoolImpl::MatrixPool::allocDataPage   render_matrixpool.cpp:511
namespace f4m_14233ffa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233ffa0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)                          { return heap->Alloc(size, align); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct DataPage;
struct HandlePage;
struct HandlePageBase;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
};
class EntryHandleTable
{
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    MemoryHeap* pHeap;
    UPInt       AllocatedSpace;
    UPInt       DataPageCount;
    UPInt       FreedSpace;
    EntryHandleTable HandleTable;
    List<DataPage> DataPages;
    DataPage* pAllocPage;
    DataPage* pSqueezePage;
    DataPage* pLastFreedPage;
    bool        allocDataPage();
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;
    static inline UPInt  GetDataSize()
    { return Pool_DataPageSize - sizeof(DataPage); }
    void Init(MatrixPool* pool)
    {
        pPool     = pool;
        FreeTail  = (UInt16)DataPage::GetDataSize();
        FreeMiddle= 0;
    }
};
bool MatrixPool::allocDataPage()
{
    DataPage* page;
    if (!pLastFreedPage)
    {
        page = (DataPage*)Scaleform::Memory::AllocInHeap((pHeap),(Pool_DataPageSize),(Pool_DataPageAlign));
        if (!page) return false;
    }
    else
    {
        page = pLastFreedPage;
        pLastFreedPage = 0;
    }
    page->Init(this);
    DataPages.PushBack(page);
    AllocatedSpace += DataPage::GetDataSize();
    DataPageCount++;
    pAllocPage = page;
    return true;
}
}}}
}   // namespace f4m_14233ffa0

// @f4 0x142340020
// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::allocEntryPage   render_matrixpool.cpp:189
namespace f4m_142340030 {
// src: reasoned name. Adds a page to a fixed-size block pool: allocates a 0x7f0-byte page (2 KB aligned) from the
// pool's allocator, threads its 0xf9 eight-byte blocks into a free list, and links the page at the front of the
// pool's page list. Returns false when the allocation fails.

class PoolAllocator142340030
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void* Alloc(size_t size, size_t alignment, void* info);   // slot 9
};

struct PageLink142340030
{
    PageLink142340030* next;   // 00
    PageLink142340030* prev;   // 08
};

struct Pool142340030;

struct Page142340030
{
    PageLink142340030 link;        // 00
    uint32_t usedCount;            // 10
    void* freeList;                // 18
    Pool142340030* owner;          // 20
    void* blocks[0xf9];            // 28
};

struct Pool142340030
{
    bool AddPage();

    PoolAllocator142340030* allocator;   // 00
    char unk08[0x20 - 0x08];
    PageLink142340030 pages;             // 20
};

bool Pool142340030::AddPage()
{
    Page142340030* page = (Page142340030*)allocator->Alloc(0x7f0, 0x800, 0);
    if (!page)
        return false;
    page->owner = this;
    page->usedCount = 0;
    void* next = 0;
    void** slot = &page->blocks[0xf8];
    for (int i = 0; i < 0xf9; ++i) {
        *slot = next;
        next = slot;
        --slot;
    }
    PageLink142340030* head = &pages;
    page->freeList = next;
    PageLink142340030* first = head->next;
    page->link.prev = head;
    page->link.next = first;
    head->next->prev = &page->link;
    head->next = &page->link;
    return true;
}
}   // namespace f4m_142340030

// @f4 0x1423400a0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::allocMatrixData   render_matrixpool.cpp:587
namespace f4m_1423400b0 {
struct SizeClassInfo {
    uint8_t size;
    uint8_t unk01[4];
};

extern SizeClassInfo DAT_143872fd4[];

struct PoolBlock {
    uint8_t* memory;
};

struct BlockList;
PoolBlock* MatrixPoolImpl_EntryHandleTable_AllocEntry(BlockList* list, void* unused);
void MatrixPoolImpl_EntryHandle_ReleaseHandle(PoolBlock* block);

struct BlockPool {
    PoolBlock* MatrixPoolImpl_MatrixPool_allocMatrixData(uint32_t flags);
    uint8_t* MatrixPoolImpl_MatrixPool_allocData(uint32_t size, PoolBlock* block);

    uint8_t unk00[0x30];
    BlockList* list;
};

// Allocates a block whose size follows the flags' size class.
PoolBlock* BlockPool::MatrixPoolImpl_MatrixPool_allocMatrixData(uint32_t flags) {
    uint32_t sizeClass = DAT_143872fd4[flags & 0xf].size;
    PoolBlock* block = MatrixPoolImpl_EntryHandleTable_AllocEntry(reinterpret_cast<BlockList*>(&list), 0);
    if (!block) {
        return 0;
    }
    uint32_t sizeIndex = (((flags & 0x10) | 0x20) >> 4) + sizeClass;
    uint8_t* memory = MatrixPoolImpl_MatrixPool_allocData(sizeIndex * 16, block);
    block->memory = memory;
    if (!memory) {
        MatrixPoolImpl_EntryHandle_ReleaseHandle(block);
        return 0;
    }
    memory[0xf] = static_cast<uint8_t>(flags);
    return block;
}
}   // namespace f4m_1423400b0

// @f4 0x142340130
// Scaleform::Render::MatrixPoolImpl::MatrixPool::createMatrixHelper   render_matrixpool.cpp:419
namespace f4m_142340140 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340140
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix2F* GetMatrixPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle MatrixPoolImpl_HMatrix_NullHandle_2;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrixPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::MatrixPoolImpl_HMatrix_NullHandle_2;
    }
    return h;
}
}}}
}   // namespace f4m_142340140

// @f4 0x1423402f0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::createMatrixHelper   render_matrixpool.cpp:444
namespace f4m_142340300 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340300
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     void     SetIdentity();
};
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix3F* GetMatrix3DPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix3F*   GetMatrix3DPtr()    { return (Matrix3F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix3F* EntryHandle::GetMatrix3DPtr()      { return pHeader->GetMatrix3DPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle MatrixPoolImpl_HMatrix_NullHandle_2;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrix3DPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::MatrixPoolImpl_HMatrix_NullHandle_2;
    }
    return h;
}
}}}
}   // namespace f4m_142340300

// @f4 0x1423404d0
// Scaleform::Render::MatrixPoolImpl::MatrixPool::ensureAllocSpace   render_matrixpool.cpp:546
namespace f4m_1423404e0 {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataPage
{
    DataPage* pPrev;            // 0x00
    DataPage* pNext;            // 0x08
    char pad10[8];
    uint16_t FreeSpace;         // 0x18
};

struct DataPageList
{
    DataPage* GetFirst() const { return Root.pNext; }
    DataPage* GetLast() const { return Root.pPrev; }
    bool IsEmpty() const { return Root.pNext == (DataPage*)&Root; }

    struct { DataPage* pPrev; DataPage* pNext; } Root;
};

class MatrixPool
{
public:
    enum SqueezeType { Squeeze_Dummy };

    bool ensureAllocSpace(unsigned __int64 size);

private:
    bool allocDataPage();
    bool squeezeMemoryRange(DataPage* apFrom, DataPage* apTo, SqueezeType aeType);

    char pad00[0x18];
    unsigned __int64 AllocatedSpace;        // 0x18
    unsigned __int64 DataPageCount;         // 0x20
    unsigned __int64 FreedSpace;            // 0x28
    char pad30[0x30];
    DataPageList DataPages;                 // 0x60
    DataPage* pAllocPage;                   // 0x70
    DataPage* pSqueezePage;                 // 0x78
    DataPage* pLastFreedPage;               // 0x80
};

// src: PC_PDB_2019 0x1423404e0
bool MatrixPool::ensureAllocSpace(unsigned __int64 size)
{
    DataPage* pLast = DataPages.GetLast();
    if (pAllocPage != pLast && !DataPages.IsEmpty()) {
        pAllocPage = pLast;
        if (pAllocPage->FreeSpace >= size)
            return true;
    }
    if (FreedSpace >= AllocatedSpace * 3 / 32) {
        if (!pSqueezePage || !squeezeMemoryRange(pSqueezePage, DataPages.GetFirst()->pPrev, Squeeze_Dummy))
            squeezeMemoryRange(DataPages.GetFirst(), DataPages.GetFirst()->pPrev, Squeeze_Dummy);
    }
    if (pAllocPage && pAllocPage->FreeSpace >= size)
        return true;
    return allocDataPage();
}

}
}
}
}   // namespace f4m_1423404e0

// @f4 0x142340580
// Scaleform::Render::MatrixPoolImpl::MatrixPool::freeDataPage   render_matrixpool.cpp:535
namespace f4m_142340590 {
class DispatchInterface142340590_56 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t MatrixPoolImpl_MatrixPool_freeDataPage(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(value4) = value5;
    *reinterpret_cast<uint64_t*>(arg2) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0xffffffffffffffffULL;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + 0xfffffffffffff020ULL);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x20) - 1);
    if (!(value9 == 0)) {
        const uint64_t value12 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface142340590_56*>(value12)->Invoke(value9, value4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
    return value5;
}
}   // namespace f4m_142340590

// @f4 0x142340650
// Scaleform::Render::MatrixPoolImpl::MatrixPool::reallocMatrixData   render_matrixpool.cpp:605
namespace f4m_142340660 {
// src: PC_PDB_2019 0x142340660 (function name)
// src: PDB 1.10.155 (class, member, method, enum and parameter names, layouts)
namespace Scaleform
{
namespace Render
{

template<typename T> class Matrix2x4Data;
template<typename T> class Matrix3x4Data;

// the float matrices keep their rows 16-byte aligned, as the library declares them
template<> class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

template<> class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (base, SetMatrix, assignment, Identity)
template<typename T> class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void SetMatrix(const Matrix2x4& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];
        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& other)
    {
        SetMatrix(other);
        return *this;
    }
};

// src: PDB 1.10.155 (base, the constructor from a 2D matrix, Set, assignment)
template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    // a 2D matrix as a 3D one: its two rows, then the unit z row
    Matrix3x4(const Matrix2x4<T>& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];

        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];

        this->M[2][0] = 0;
        this->M[2][1] = 0;
        this->M[2][2] = 1.0f;
        this->M[2][3] = 0;
    }

    void Set(const T* values, int count) { memcpy(this->M, values, count * sizeof(T)); }
    void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

    const Matrix3x4& operator=(const Matrix3x4& other)
    {
        Set(other);
        return *this;
    }
};

// src: PDB 1.10.155 (members, Identity); rows 16-byte aligned, as the library declares them
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

// Cxform::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Cxform Render_Cxform_Identity;
// Matrix2x4<float>::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Matrix2x4<float> Render_Matrix2x4_Identity;

namespace MatrixPoolImpl
{

struct EntryHandle;
class DataHeader;

// the pool's data unit and the user data's size, in bytes
enum
{
    DataUnitBytes = 16,
    UserDataBytes = 64
};

// src: PDB 1.10.155 (ElementIndex, FormatBits, ElementsInfo, GetFormatDataSize)
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform = 0,
        Element_T0 = 1,
        Element_T1 = 2,
        Element_UserData = 3,
        Element_Matrix = 4,
        Element_Last_Index = 4
    };

    // one bit per element; a 2D matrix has no bit
    enum FormatBits
    {
        Has_Cxform = 1,
        Has_T0 = 2,
        Has_T1 = 4,
        Has_UserData = 8,
        Has_3D = 0x10
    };

    // the element offsets, in data units, of one format; the last is the matrix's
    struct ElementsInfo
    {
        unsigned char Offsets[Element_Last_Index + 1];
    };

    static unsigned GetFormatDataSize(unsigned formatBits);
};

// HMatrixConstants::MatrixElementSizeTable (src: PDB 1.10.155), indexed by the low four format bits; the shared map
// does not name it
extern HMatrixConstants::ElementsInfo MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

// the data's size: the units before the matrix, then two rows for a 2D matrix or three for a 3D one
inline unsigned HMatrixConstants::GetFormatDataSize(unsigned formatBits)
{
    unsigned frontUnits = MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[formatBits & 15].Offsets[Element_Last_Index];
    return (frontUnits + ((formatBits & Has_3D) ? 3 : 2)) * DataUnitBytes;
}

// src: PDB 1.10.155 (member)
struct EntryHandle
{
    DataHeader* pHeader;
};

// HMatrix::NullHandle (src: PDB 1.10.155), a static member the shared map does not name
extern EntryHandle MatrixPoolImpl_HMatrix_NullHandle;

// src: PDB 1.10.155 (members); a private stand-in
struct DataPage
{
    uint8_t unknown000[0x1a];
    unsigned short FreeMiddle;
};

// src: PDB 1.10.155 (base, members, the data accessors, GetElementInfo, GetDataPage)
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned long RefCount;
    short DataPageOffset;
    unsigned char UnitSize;
    unsigned char Format;

    // the elements follow the header's own unit
    unsigned char* GetDataStart() { return (unsigned char*)this + DataUnitBytes; }
    void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * DataUnitBytes; }

    void* GetUserDataPtr() { return GetData(Element_UserData); }
    Matrix2x4<float>* GetMatrixPtr() { return (Matrix2x4<float>*)GetData(Element_Matrix); }
    Matrix3x4<float>* GetMatrix3DPtr() { return (Matrix3x4<float>*)GetData(Element_Matrix); }
    Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
    Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex index) { return (Matrix2x4<float>*)GetData(index); }

    const ElementsInfo& GetElementInfo() const { return MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & 15]; }

    // the page sits at a signed byte offset from its header
    DataPage* GetDataPage() { return (DataPage*)((unsigned char*)this + DataPageOffset); }
};

// src: PDB 1.10.155 (members, allocData, reallocMatrixData); a private stand-in
class MatrixPool : public HMatrixConstants
{
private:
    uint8_t unknown000[0x28];
    size_t FreedSpace;

    DataHeader* allocData(size_t size, EntryHandle* handle);
    bool reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};

// Moves the handle's matrix data to a block of the new format: the elements both formats have are copied, a 2D
// matrix becomes 3D with the unit z row, elements only the new format has start as identities (user data as zeros),
// and the old block is marked free.
bool MatrixPool::reallocMatrixData(EntryHandle* handle, unsigned formatBits)
{
    size_t dataSize = GetFormatDataSize(formatBits);
    DataHeader* newHeader = allocData(dataSize, handle);
    if (!newHeader)
        return false;

    // the old header is read only now, as allocating can move the data
    DataHeader* oldHeader = handle->pHeader;
    newHeader->Format = (unsigned char)formatBits;
    newHeader->RefCount = oldHeader->RefCount;

    unsigned char previousFormat = oldHeader->Format;
    if (formatBits & Has_3D)
    {
        if (oldHeader->Format & Has_3D)
        {
            const Matrix3x4<float>* oldMatrix = oldHeader->GetMatrix3DPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
        else
        {
            const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
    }
    else
    {
        const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
        *newHeader->GetMatrixPtr() = *oldMatrix;
    }

    if (formatBits & Has_Cxform)
    {
        const Cxform* oldCxform = (previousFormat & Has_Cxform) ? oldHeader->GetCxformPtr() : &Render_Cxform_Identity;
        *newHeader->GetCxformPtr() = *oldCxform;
    }
    if (formatBits & Has_T0)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T0) ? oldHeader->GetTextureMatrixPtr(Element_T0) : &Render_Matrix2x4_Identity;
        *newHeader->GetTextureMatrixPtr(Element_T0) = *oldTexture;
    }
    if (formatBits & Has_T1)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T1) ? oldHeader->GetTextureMatrixPtr(Element_T1) : &Render_Matrix2x4_Identity;
        *newHeader->GetTextureMatrixPtr(Element_T1) = *oldTexture;
    }
    if (formatBits & Has_UserData)
    {
        void* userData = newHeader->GetUserDataPtr();
        if (previousFormat & Has_UserData)
            memcpy(userData, oldHeader->GetUserDataPtr(), UserDataBytes);
        else
            memset(userData, 0, UserDataBytes);
    }

    // the old block is free from now on (the null handle's shared block never is)
    if (oldHeader->pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
    {
        unsigned short freedBytes = (unsigned short)(oldHeader->UnitSize * DataUnitBytes);

        oldHeader->pHandle = 0;
        oldHeader->RefCount = 0;
        unsigned short& pageFreeMiddle = oldHeader->GetDataPage()->FreeMiddle;
        pageFreeMiddle = pageFreeMiddle + freedBytes;
        FreedSpace += freedBytes;
    }

    handle->pHeader = newHeader;
    return true;
}

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142340660

// @f4 0x142340b50
// Scaleform::Render::MatrixPoolImpl::MatrixPool::squeezeMemoryRange   render_matrixpool.cpp:685
namespace f4m_142340b60 {
// src: PC_PDB_2019 0x142340b60
// Scaleform::Render::MatrixPoolImpl::MatrixPool::squeezeMemoryRange,
// from Scaleform/Render/Render_MatrixPool.cpp.

namespace Scaleform {

// The game links its own memmove; declare it unadorned so the call is direct.
namespace MemoryOps {
extern "C" void* __cdecl memmove(void* dest, const void* source, size_t count);
}

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

// The global heap's virtual Free is at vtable slot 12; its pointer is the
// process-wide Memory::pGlobalHeap.
class MemoryHeap
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* p);
    virtual ~MemoryHeap();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Ref-counted base: vfptr, reference count and padding.
template<class C, int Stat>
class RefCountBase
{
protected:
    volatile int RefCount;

public:
    virtual ~RefCountBase();
};

namespace Render {
namespace MatrixPoolImpl {

enum {
    Pool_DataUnitSize  = 16,
    Pool_DataUnitAlign = 16,
    Pool_DataUnitMask  = Pool_DataUnitAlign - 1,

    Pool_DataPageSize  = 4096,
    Pool_DataPageAlign = Pool_DataUnitAlign
};

// Base for classes that expose the matrix element layout constants.
class HMatrixConstants
{
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)~(UPInt)0;
        pNext = (T*)~(UPInt)0;
    }
};

template<class T, class B = T>
class List
{
public:
    List()
    {
        Root.pNext = Root.pPrev = (T*)&Root;
    }

    bool IsNull(const T* p) const
    {
        return p == (const T*)(const B*)&Root;
    }

private:
    ListNode<B> Root;
};

class MatrixPool;
class DataHeader;

struct EntryHandle
{
    DataHeader* pHeader;
};

class DataHeader
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;

    DataHeader* GetNextHeader(unsigned unitSize)
    {
        return (DataHeader*)((UByte*)this + Pool_DataUnitSize * unitSize);
    }
};

struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;

    static UPInt GetDataSize()
    {
        return Pool_DataPageSize - sizeof(DataPage);
    }

    UByte* GetData()
    {
        return (UByte*)(this + 1);
    }

    DataHeader* GetFirstHeader()
    {
        return (DataHeader*)GetData();
    }

    DataHeader* GetHeaderTailEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize() - FreeTail);
    }

    DataHeader* GetHeaderBufferEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize());
    }

    void CopyData(DataHeader* dest, DataHeader* source)
    {
        if (dest != source)
        {
            MemoryOps::memmove(dest, source, source->UnitSize * Pool_DataUnitSize);
            dest->DataPageOffset = (SInt16)((UByte*)this - (UByte*)dest);
            dest->pHandle->pHeader = dest;
        }
    }
};

struct HandlePageBase;
struct HandlePage;

class EntryHandleTable
{
    MemoryHeap* pHeap;
    MatrixPool* pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};

class MatrixPool : public RefCountBase<MatrixPool, 73>, public HMatrixConstants
{
public:
    enum SqueezeType
    {
        Squeeze_Incremental,
        Squeeze_Full,
        Squeeze_Force
    };

private:
    bool squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                            SqueezeType type);

    void freeDataPage(DataPage* page)
    {
        page->RemoveNode();
        AllocatedSpace -= DataPage::GetDataSize();
        DataPageCount--;
        if (pLastFreedPage)
            Scaleform_Memory_pGlobalHeap->Free(pLastFreedPage);
        pLastFreedPage = page;
    }

    MemoryHeap*              pHeap;
    UPInt                    AllocatedSpace;
    UPInt                    DataPageCount;
    UPInt                    FreedSpace;
    EntryHandleTable         HandleTable;
    List<DataPage, DataPage> DataPages;
    DataPage*                pAllocPage;
    DataPage*                pSqueezePage;
    DataPage*                pLastFreedPage;
};

bool MatrixPool::squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                                    MatrixPool::SqueezeType type)
{
    bool freedData = false;

    enum {
        // 5% squeeze
        SquezePageThreshold        = (Pool_DataPageSize - sizeof(DataPage)) / 20,
        FreeTailTerminateThreshold = (Pool_DataPageSize - sizeof(DataPage)) / 4
    };

    // These will be re-assigned later on.
    pAllocPage   = 0;
    pSqueezePage = 0;

    // Destination is initialized on-demand in the loop.
    DataPage*   sourcePage = squeezeStart;
    DataPage*   destPage = 0;
    DataHeader *destHeader = 0, *destBufferEnd = 0;

    while(sourcePage != squeezeEnd)
    {
        // Only include pages that needs squeezing.
        if ((sourcePage->FreeMiddle + sourcePage->FreeTail) <= SquezePageThreshold)
        {
            sourcePage = sourcePage->pNext;
            continue;
        }

        // Copy to destination page, advancing the later as needed.
        // We stop processing page once we hit sourceEnd.
        DataHeader* sourceHeader = sourcePage->GetFirstHeader();
        DataHeader* sourceEnd    = sourcePage->GetHeaderTailEnd();
        UInt16      middleFreed = sourcePage->FreeMiddle;

        if (!destPage)
        {
            destPage = sourcePage;
            destHeader = destPage->GetFirstHeader();
            destBufferEnd = destPage->GetHeaderBufferEnd();

            if (sourcePage->FreeMiddle == 0)
            {
                sourceHeader = sourceEnd;
                destHeader = sourceEnd;
            }
        }

        // Store advanceUnitSize since it can be overwritten by data move.
        unsigned advanceUnitSize = 0;
        for(; sourceHeader != sourceEnd;
              sourceHeader = sourceHeader->GetNextHeader(advanceUnitSize))
        {
            advanceUnitSize = sourceHeader->UnitSize;
            if (!sourceHeader->RefCount) // Skip empty space.
                continue;

            // Ensure that there should be enough space in destination.
            // If destPage isn't initialized, then it will begin at the same page.
            if ((destHeader->GetNextHeader(advanceUnitSize)) > destBufferEnd)
            {
                // This destination page is done; record FreeTail.
                destPage->FreeTail = (UInt16)((UByte*)destBufferEnd - (UByte*)destHeader);

                // Since source would've skipped any non-eligible pages in
                // between and freed empty ones, move directly to source.
                destPage = sourcePage;
                destHeader = destPage->GetFirstHeader();
                destBufferEnd = destPage->GetHeaderBufferEnd();
            }

            // Copy to destination & advance pointers.
            destPage->CopyData(destHeader, sourceHeader);
            destHeader = destHeader->GetNextHeader(advanceUnitSize);
        }

        // Squeeze of a source page eliminates its middle space.
        FreedSpace -= sourcePage->FreeMiddle;
        sourcePage->FreeMiddle = 0;

        // We are done with source page; it may be empty or not.
        if ((destPage != sourcePage) ||
            (destHeader == destPage->GetFirstHeader()))
        {
            if (destPage == sourcePage)
                destPage = 0;
            // Page is fully empty as all data fit into earlier page.
            DataPage *oldPage = sourcePage;
            sourcePage = sourcePage->pNext;
            freeDataPage(oldPage);

            freedData = true;
            // If page freed, ok to terminate.
            if (type == Squeeze_Incremental)
                break;
            continue;
        }

        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        if (middleFreed && (freeSpaceInPage >= FreeTailTerminateThreshold))
        {
            freedData = true;
            if (type == Squeeze_Incremental)
                break;
        }

        sourcePage = sourcePage->pNext;
    }

    // If we were writing into destination page, update it now that we are done.
    if (destPage)
    {
        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        destPage->FreeTail = (UInt16)freeSpaceInPage;

        // This can now be an allocation page.
        pAllocPage   = destPage;
        pSqueezePage = destPage;
    }
    else
    {
        pAllocPage = 0;
        if (!DataPages.IsNull(sourcePage))
            pSqueezePage = sourcePage;
    }

    return freedData;
}

}} // MatrixPoolImpl
}  // Render
}   // namespace f4m_142340b60

// @f4 0x142b24b40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   render_matrix3x4.h:137
namespace f4m_142b24b50 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24b50

// @f4 0x142b24b80
// Scaleform::Render::MatrixPoolImpl::`dynamic initializer for 'HMatrix_DefaultMatrixData''   render_matrixpool.cpp:310
namespace f4m_142b24b90 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
};

extern float Render_Matrix2x4_Identity;
extern float DAT_1436d4304;
extern float DAT_1436d4308;
extern float DAT_1436d430c;
extern float DAT_1436d4310;
extern float DAT_1436d4314;
extern float DAT_1436d4318;
extern float DAT_1436d431c;
extern unsigned char DAT_143872fd4;
extern unsigned char DAT_143873038[];

void* Render_MatrixPoolImpl_init_HMatrix_DefaultMatrixData()
{
    Object* sub;
    auto t1 = (uint8_t*)DAT_143873038;
    sub = (Object*)(t1 + ((__int64)(DAT_143872fd4 << 4)));
    sub->m0 = Render_Matrix2x4_Identity;
    sub->m4 = DAT_1436d4304;
    sub->m8 = DAT_1436d4308;
    sub->mc = DAT_1436d430c;
    sub->m10 = DAT_1436d4310;
    sub->m14 = DAT_1436d4314;
    sub->m18 = DAT_1436d4318;
    sub->m1c = DAT_1436d431c;
    return DAT_143873038;
}
}   // namespace f4m_142b24b90
