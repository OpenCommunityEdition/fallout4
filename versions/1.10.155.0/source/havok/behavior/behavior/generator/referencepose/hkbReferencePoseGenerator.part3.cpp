#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a5080
// hkbReferencePoseGenerator::hkbReferencePoseGenerator   hkbreferenceposegenerator.cpp:20
namespace f4m_1418a5090 {
// addr: 0x1418a5090
// src: reasoned constructor layout for hkbReferencePoseGenerator

extern void hkbNode_ctor(void* self, int type);
extern void hkbGeneratorPartitionInfo_ctor(void* self);

extern const void* DAT_142dc2218[];
extern const void* DAT_142dcdda8[];

struct GeneratorObject_1418a5090 {
    const void* vtable;
    uint8_t pad08[0x48];
    uint8_t partitionInfo[0x28];
    void* syncInfo;
    uint8_t pad80[8];
    const void* skeleton;
};

GeneratorObject_1418a5090* hkbReferencePoseGenerator_ctor(GeneratorObject_1418a5090* self)
{
    hkbNode_ctor(self, 7);
    self->vtable = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(self->partitionInfo);
    self->syncInfo = 0;
    self->vtable = DAT_142dcdda8;
    self->skeleton = 0;
    return self;
}
}   // namespace f4m_1418a5090

// @f4 0x1418a50d0
// hkbReferencePoseGenerator::hkbReferencePoseGenerator   hkbreferenceposegenerator.cpp:26
namespace f4m_1418a50e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dcdda8[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor(void*, int);

void* hkbReferencePoseGenerator_ctor_2(Object* apArg1, void* apArg2)
{
    hkbNode_ctor(apArg1, 7);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = DAT_142dcdda8;
    apArg1->m88 = apArg2;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace f4m_1418a50e0

// @f4 0x1418a5130
// hkbReferencePoseGenerator::hkbReferencePoseGenerator   hkbreferenceposegenerator.cpp:32
namespace f4m_1418a5140 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dcdda8[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_2(void*, void*);

void* hkbReferencePoseGenerator_ctor_3(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor_2(apArg1, apArg2);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = DAT_142dcdda8;
    apArg1->m78 = 0;
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace f4m_1418a5140

// @f4 0x1418a5190
// hkbReferencePoseGenerator::cloneNode   hkbreferenceposegenerator.cpp:45
namespace f4m_1418a51a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbReferencePoseGenerator_ctor_3(uint64_t, uint64_t);

void hkbReferencePoseGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbReferencePoseGenerator_ctor_3((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418a51a0

// @f4 0x1418a51e0
// hkbReferencePoseGenerator::generate   hkbreferenceposegenerator.cpp:53
namespace f4m_1418a51f0 {
struct Chain_1418a51f0 {
    char unk00[0x30];        
    uint32_t unk30;          
    uint32_t unk34;          
    void* unk38;             
};

struct Leaf_1418a51f0 {
    char unk00[0x14];        
    int16_t unk14;           
};

struct Table30_1418a51f0 {
    Leaf_1418a51f0* leaf;    
};

struct BranchNode_1418a51f0 {
    char unk00[0x20];        
    Chain_1418a51f0* chain;  
};

struct Holder_1418a51f0 {
    char unk00[0x30];                 
    Table30_1418a51f0* table;         
    char unk38[0x40];                 
    BranchNode_1418a51f0* branch;     
};

struct FirstArg_1418a51f0 {
    char unk00[0x88];        
    Chain_1418a51f0* chain;  
};

void hkbReferencePoseGeneratorUtils_generateInternal(const char* data, void* value, uint32_t flags);

void hkbReferencePoseGenerator_generate(FirstArg_1418a51f0* first, Holder_1418a51f0** second)
{
    Chain_1418a51f0* chain = first->chain;
    if (!chain)
        chain = (*second)->branch->chain;

    Holder_1418a51f0* holder = *second;
    uint32_t flags = chain->unk30;
    void* value = chain->unk38;
    Table30_1418a51f0* table = holder->table;
    Leaf_1418a51f0* leaf = table->leaf;
    const char* data = (const char*)leaf + (int64_t)leaf->unk14;

    return hkbReferencePoseGeneratorUtils_generateInternal(data, value, flags);
}
}   // namespace f4m_1418a51f0

// @f4 0x1418a5270
// hkbReferencePoseGenerator::operator new   hkbreferenceposegenerator.h:23
namespace f4m_1418a5280 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbReferencePoseGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418a5280

// @f4 0x1418a52a0
// hkbReferencePoseGenerator::operator delete   hkbreferenceposegenerator.h:23
namespace f4m_1418a52b0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkbReferencePoseGenerator : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418a52b0
void hkbReferencePoseGenerator::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_1418a52b0

// @f4 0x1418a52f0
// hkbReferencePoseGenerator::`scalar deleting destructor'
namespace f4m_1418a5300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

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

hkObj* target_1418a5300(hkObj* self, uint32_t flags) {
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418a5300
