#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef1180
// hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifier.cpp:17
namespace f4m_141ef1190 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t pad5c[0x4];
    uint8_t m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern unsigned char DAT_142ea01f8[];
void hkStringPtr_ctor(void*);
void hkbNode_ctor(void*, int);

void* hkbMoveBoneAttachmentModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x53);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea01f8;
    (&apArg1->m58)[0] = 0xffffffff;
    hkStringPtr_ctor(&apArg1->m60);
    hkStringPtr_ctor(&apArg1->m68);
    return apArg1;
}
}   // namespace f4m_141ef1190

// @f4 0x141ef11d0
// hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifier.cpp:25
namespace f4m_141ef11e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea01f8[];
void hkStringPtr_ctor_2(void*, void*);
void hkbNode_ctor_2(void*, void*);

void* hkbMoveBoneAttachmentModifier_ctor_2(Object2* apArg1, Object* apArg2)
{
    hkbNode_ctor_2(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142ea01f8;
    apArg1->m58 = apArg2->m58;
    hkStringPtr_ctor_2(&apArg1->m60, &apArg2->m60);
    hkStringPtr_ctor_2(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace f4m_141ef11e0

// @f4 0x141ef1240
// hkbMoveBoneAttachmentModifier::cloneNode   hkbmoveboneattachmentmodifier.cpp:41
namespace f4m_141ef1250 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbMoveBoneAttachmentModifier_ctor_2(uint64_t, uint64_t);

void hkbMoveBoneAttachmentModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbMoveBoneAttachmentModifier_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef1250

// @f4 0x141ef1480
// hkbMoveBoneAttachmentModifier::isValid   hkbmoveboneattachmentmodifier.cpp:95
namespace f4m_141ef1490 {
struct ActivateEvent_141ef1490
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
    int32_t eventType;          
    uint32_t unk5c;
    uint64_t attachment;        
    uint64_t localFrame;        
};

int hkString_strLen(uint64_t handle);
void hkStringPtr_op_assign(void* errorSink, const char* message);

bool hkbMoveBoneAttachmentModifier_isValid(ActivateEvent_141ef1490* event, void* unused, void* errorSink)
{
    if (event->eventType == -1)
    {
        hkStringPtr_op_assign(errorSink, "An activate event must be specified.");
        return false;
    }

    uint64_t localFrame = event->localFrame & ~1ull;
    if (localFrame == 0 || hkString_strLen(localFrame) < 1)
    {
        hkStringPtr_op_assign(errorSink, "A local frame must be specified.");
        return false;
    }

    uint64_t attachment = event->attachment & ~1ull;
    if (attachment == 0 || hkString_strLen(attachment) < 1)
    {
        hkStringPtr_op_assign(errorSink, "An attachment must be specified.");
        return false;
    }

    return true;
}
}   // namespace f4m_141ef1490

// @f4 0x141ef1500
// hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifier.cpp:32
namespace f4m_141ef1510 {
// src: PC_PDB_2019 0x141ef1510

extern char DAT_142ea01f8[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x1c];
};

struct hkStringPtr
{
    void* data;
};

extern void hkbNode_ctor_3(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void hkStringPtr_ctor_3(hkStringPtr* string, hkFinishLoadedObjectFlag flag);

struct hkbMoveBoneAttachmentModifier
{
    hkbNode base;
    hkStringPtr attachment;
    hkStringPtr localFrame;
    unsigned char tail[0x18];

    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_3(&base, flag);
    base.vtable = DAT_142ea01f8;
    hkStringPtr_ctor_3(&attachment, flag);
    hkStringPtr_ctor_3(&localFrame, flag);
    if (flag.m_finishing != 0)
        base.flags = 0x53;
}
}   // namespace f4m_141ef1510

// @f4 0x141ef1550
// hkbMoveBoneAttachmentModifier::~hkbMoveBoneAttachmentModifier
namespace f4m_141ef1560 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

void hkStringPtr_dtor(void*);
void hkbNode_dtor(void*);

void hkbMoveBoneAttachmentModifier_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m68);
    hkStringPtr_dtor(&apArg1->m60);
    hkbNode_dtor(apArg1);
}
}   // namespace f4m_141ef1560

// @f4 0x141ef1580
// hkbMoveBoneAttachmentModifier::operator new   hkbmoveboneattachmentmodifier.h:21
namespace f4m_141ef1590 {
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

void hkbMoveBoneAttachmentModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef1590

// @f4 0x141ef15b0
// hkbMoveBoneAttachmentModifier::operator delete   hkbmoveboneattachmentmodifier.h:21
namespace f4m_141ef15c0 {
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

void hkbMoveBoneAttachmentModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef15c0

// @f4 0x141ef1620
// hkbMoveBoneAttachmentModifier::`scalar deleting destructor'
namespace f4m_141ef1630 {
struct Object_141ef1630
{
    void* vtable;                 
    uint8_t unk08[2];             
    uint16_t allocSize;           
    uint8_t unk0c[0x54];          
    void* member60;               
    uint8_t unk68[0x08];          
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* member);
void hkbNode_dtor(Object_141ef1630* object);

Object_141ef1630* hkbMoveBoneAttachmentModifier_scalar_deleting_destructor(Object_141ef1630* object, unsigned int deleteFlags)
{
    hkStringPtr_dtor(&object->unk68[0]);
    hkStringPtr_dtor(&object->member60);
    hkbNode_dtor(object);
    if (deleteFlags & 1)
    {
        uint32_t size = 0x70;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *(void**)((char*)tls + 0x58);
        void** vtbl = *(void***)allocator;
        ((void(__fastcall*)(void*, Object_141ef1630*, uint32_t))vtbl[2])(allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ef1630
