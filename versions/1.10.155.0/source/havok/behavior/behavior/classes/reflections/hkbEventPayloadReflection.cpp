#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141986070
// hkbStringEventPayload::staticClass   hkbeventpayloadreflection.cpp:689
namespace f4m_141986080 {
extern unsigned char hkbStringEventPayloadClass_f[];

void* hkbStringEventPayload_staticClass()
{
    return hkbStringEventPayloadClass_f;
}
}   // namespace f4m_141986080

// @f4 0x141986080
// hkbNamedEventPayload::staticClass   hkbeventpayloadreflection.cpp:294
namespace f4m_141986090 {
extern unsigned char hkbNamedEventPayloadClass_f[];

void* hkbNamedEventPayload_staticClass()
{
    return hkbNamedEventPayloadClass_f;
}
}   // namespace f4m_141986090

// @f4 0x141986090
// hkbNamedRealEventPayload::staticClass   hkbeventpayloadreflection.cpp:452
namespace f4m_1419860a0 {
extern unsigned char hkbNamedRealEventPayloadClass_f[];

void* hkbNamedRealEventPayload_staticClass()
{
    return hkbNamedRealEventPayloadClass_f;
}
}   // namespace f4m_1419860a0

// @f4 0x1419860a0
// hkbNamedIntEventPayload::staticClass   hkbeventpayloadreflection.cpp:373
namespace f4m_1419860b0 {
extern unsigned char hkbNamedIntEventPayloadClass_f[];

void* hkbNamedIntEventPayload_staticClass()
{
    return hkbNamedIntEventPayloadClass_f;
}
}   // namespace f4m_1419860b0

// @f4 0x1419860b0
// hkbNamedStringEventPayload::staticClass   hkbeventpayloadreflection.cpp:531
namespace f4m_1419860c0 {
extern unsigned char hkbNamedStringEventPayloadClass_f[];

void* hkbNamedStringEventPayload_staticClass()
{
    return hkbNamedStringEventPayloadClass_f;
}
}   // namespace f4m_1419860c0

// @f4 0x1419860c0
// hkbEventPayloadList::staticClass   hkbeventpayloadreflection.cpp:136
namespace f4m_1419860d0 {
extern unsigned char hkbEventPayloadListClass_f[];

void* hkbEventPayloadList_staticClass()
{
    return hkbEventPayloadListClass_f;
}
}   // namespace f4m_1419860d0

// @f4 0x1419860d0
// finishLoadedObjecthkbEventPayload   hkbeventpayloadreflection.cpp:64
namespace f4m_1419860e0 {
extern uint8_t DAT_142dbecb0;

void finishLoadedObjecthkbEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbecb0;
    }
}
}   // namespace f4m_1419860e0

// @f4 0x1419860f0
// cleanupLoadedObjecthkbEventPayload   hkbeventpayloadreflection.cpp:70
namespace f4m_141986100 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986100

// @f4 0x141986100
// getVtablehkbEventPayload   hkbeventpayloadreflection.cpp:74
namespace f4m_141986110 {
extern unsigned char DAT_142dbecb0[];

void* getVtablehkbEventPayload_f()
{
    return DAT_142dbecb0;
}
}   // namespace f4m_141986110

// @f4 0x141986110
// finishLoadedObjecthkbEventPayloadList   hkbeventpayloadreflection.cpp:143
namespace f4m_141986120 {
extern uint8_t DAT_142dcc208;

void finishLoadedObjecthkbEventPayloadList_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dcc208;
    }
}
}   // namespace f4m_141986120

// @f4 0x141986130
// cleanupLoadedObjecthkbEventPayloadList   hkbeventpayloadreflection.cpp:149
namespace f4m_141986140 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventPayloadList_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986140

// @f4 0x141986140
// getVtablehkbEventPayloadList   hkbeventpayloadreflection.cpp:153
namespace f4m_141986150 {
extern unsigned char DAT_142dcc208[];

void* getVtablehkbEventPayloadList_f()
{
    return DAT_142dcc208;
}
}   // namespace f4m_141986150

// @f4 0x141986150
// finishLoadedObjecthkbIntEventPayload   hkbeventpayloadreflection.cpp:222
namespace f4m_141986160 {
extern uint8_t DAT_142de1be0;

void finishLoadedObjecthkbIntEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de1be0;
    }
}
}   // namespace f4m_141986160

// @f4 0x141986170
// cleanupLoadedObjecthkbIntEventPayload   hkbeventpayloadreflection.cpp:228
namespace f4m_141986180 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbIntEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986180

// @f4 0x141986180
// getVtablehkbIntEventPayload   hkbeventpayloadreflection.cpp:232
namespace f4m_141986190 {
extern unsigned char DAT_142de1be0[];

void* getVtablehkbIntEventPayload_f()
{
    return DAT_142de1be0;
}
}   // namespace f4m_141986190

// @f4 0x141986190
// finishLoadedObjecthkbNamedEventPayload   hkbeventpayloadreflection.cpp:301
namespace f4m_1419861a0 {
extern void* DAT_142de1c08;

void hkStringPtr_ctor(void* p);

void finishLoadedObjecthkbNamedEventPayload_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142de1c08;
        hkStringPtr_ctor((char*)self + 0x10);
    }
}
}   // namespace f4m_1419861a0

// @f4 0x1419861c0
// cleanupLoadedObjecthkbNamedEventPayload   hkbeventpayloadreflection.cpp:307
namespace f4m_1419861d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbNamedEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419861d0

// @f4 0x1419861d0
// getVtablehkbNamedEventPayload   hkbeventpayloadreflection.cpp:311
namespace f4m_1419861e0 {
// src: PC_PDB_2019 0x1419861e0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNamedEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[8];
    hkStringPtr m_name;
};

const void* getVtablehkbNamedEventPayload()
{
    hkbNamedEventPayload u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_1419861e0

// @f4 0x141986200
// finishLoadedObjecthkbNamedIntEventPayload   hkbeventpayloadreflection.cpp:380
namespace f4m_141986210 {
// src: PC_PDB_2019 0x141986210
extern "C" void hkStringPtr_ctor(void* self);
extern const unsigned char DAT_142de1c08[];
extern const unsigned char DAT_142de1c58[];

struct hkbNamedIntEventPayload {
    const void* m_vtable;       // +0x00
    const void* m_pad;          // +0x08
    const void* m_name;         // +0x10
};

void finishLoadedObjecthkbNamedIntEventPayload_f(hkbNamedIntEventPayload* p)
{
    if (!p)
        return;
    p->m_vtable = DAT_142de1c08;
    hkStringPtr_ctor(&p->m_name);
    p->m_vtable = DAT_142de1c58;
}
}   // namespace f4m_141986210

// @f4 0x141986240
// cleanupLoadedObjecthkbNamedIntEventPayload   hkbeventpayloadreflection.cpp:386
namespace f4m_141986250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedIntEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986250

// @f4 0x141986250
// getVtablehkbNamedIntEventPayload   hkbeventpayloadreflection.cpp:390
namespace f4m_141986260 {
extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c58[];

// src: PC_PDB_2019 0x141986260
extern "C" void* hkStringPtr_ctor(void* out, int zero);

struct U_141986260 {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* getVtablehkbNamedIntEventPayload_f()
{
    U_141986260 u;
    u.vt = DAT_142de1c08;
    hkStringPtr_ctor(u.rest, 0);
    return DAT_142de1c58;
}
}   // namespace f4m_141986260

// @f4 0x141986280
// finishLoadedObjecthkbNamedRealEventPayload   hkbeventpayloadreflection.cpp:459
namespace f4m_141986290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c30[];
void hkStringPtr_ctor(void*);

void finishLoadedObjecthkbNamedRealEventPayload_f(Object* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142de1c08;
        hkStringPtr_ctor(&apArg1->m10);
        apArg1->m0 = DAT_142de1c30;
    }
}
}   // namespace f4m_141986290

// @f4 0x1419862c0
// cleanupLoadedObjecthkbNamedRealEventPayload   hkbeventpayloadreflection.cpp:465
namespace f4m_1419862d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedRealEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419862d0

// @f4 0x1419862d0
// getVtablehkbNamedRealEventPayload   hkbeventpayloadreflection.cpp:469
namespace f4m_1419862e0 {
extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c30[];

// src: PC_PDB_2019 0x1419862e0
extern "C" void* hkStringPtr_ctor(void* out, int zero);

struct U_1419862e0 {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* getVtablehkbNamedRealEventPayload_f()
{
    U_1419862e0 u;
    u.vt = DAT_142de1c08;
    hkStringPtr_ctor(u.rest, 0);
    return DAT_142de1c30;
}
}   // namespace f4m_1419862e0

// @f4 0x141986300
// finishLoadedObjecthkbNamedStringEventPayload   hkbeventpayloadreflection.cpp:538
namespace f4m_141986310 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw() : hkbNamedEventPayload(flag), m_data(flag) {}
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986310
void finishLoadedObjecthkbNamedStringEventPayload(void* p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    if (p)
        new (p) hkbNamedStringEventPayload(flag);
}
}   // namespace f4m_141986310

// @f4 0x141986350
// cleanupLoadedObjecthkbNamedStringEventPayload   hkbeventpayloadreflection.cpp:544
namespace f4m_141986360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNamedStringEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986360

// @f4 0x141986360
// getVtablehkbNamedStringEventPayload   hkbeventpayloadreflection.cpp:548
namespace f4m_141986370 {
// addr: 0x141986370
// src: RTTI (hkbNamedStringEventPayload finish-constructed vtable getter)

struct hkFinishLoadedObjectFlag_141986370
{
    int m_finishing;
};

struct NamedStringEventPayload_141986370
{
    const void* vtable;
    uint64_t m_memSizeAndRefCount;
    const char* m_name;
    const char* m_data;
};

extern "C" {
    void hkStringPtr_ctor(void* self, hkFinishLoadedObjectFlag_141986370 flag);
    extern const void* const DAT_142de1c08[];
    extern const void* const DAT_142de1c80[];
}

const void* getVtablehkbNamedStringEventPayload_f()
{
    NamedStringEventPayload_141986370 payload;
    hkFinishLoadedObjectFlag_141986370 flag;

    flag.m_finishing = 0;
    payload.vtable = DAT_142de1c08;
    hkStringPtr_ctor(&payload.m_name, flag);
    payload.vtable = DAT_142de1c80;
    hkStringPtr_ctor(&payload.m_data, flag);
    return payload.vtable;
}
}   // namespace f4m_141986370

// @f4 0x1419863b0
// finishLoadedObjecthkbRealEventPayload   hkbeventpayloadreflection.cpp:617
namespace f4m_1419863c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de1bb8;

void finishLoadedObjecthkbRealEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de1bb8;
    }
}
}   // namespace f4m_1419863c0

// @f4 0x1419863d0
// cleanupLoadedObjecthkbRealEventPayload   hkbeventpayloadreflection.cpp:623
namespace f4m_1419863e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRealEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419863e0

// @f4 0x1419863e0
// getVtablehkbRealEventPayload   hkbeventpayloadreflection.cpp:627
namespace f4m_1419863f0 {
extern unsigned char DAT_142de1bb8[];

void* getVtablehkbRealEventPayload_f()
{
    return DAT_142de1bb8;
}
}   // namespace f4m_1419863f0

// @f4 0x1419863f0
// finishLoadedObjecthkbStringEventPayload   hkbeventpayloadreflection.cpp:696
namespace f4m_141986400 {
extern void* DAT_142dbecd8;

void hkStringPtr_ctor(void* p);

void finishLoadedObjecthkbStringEventPayload_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142dbecd8;
        hkStringPtr_ctor((char*)self + 0x10);
    }
}
}   // namespace f4m_141986400

// @f4 0x141986420
// cleanupLoadedObjecthkbStringEventPayload   hkbeventpayloadreflection.cpp:702
namespace f4m_141986430 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbStringEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986430

// @f4 0x1419864e0
// hkbNamedIntEventPayload::hkbNamedIntEventPayload   hkbeventpayload.h:182
namespace f4m_1419864f0 {
// src: PC_PDB_2019 0x1419864f0
// hkbNamedRealEventPayload's constructor (the same code serves the int payload, whose vtable is stored last).
class hkFinishLoadedObjectFlag {
public:
	int m_finishing;
};

class hkStringPtr {
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
	const char *m_stringAndFlag;
};

class hkbEventPayload {
public:
	virtual ~hkbEventPayload();
	void *refCountAndSize;
};

class hkbNamedEventPayload : public hkbEventPayload {
public:
	hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
	hkStringPtr m_name;
};

class hkbNamedIntEventPayload : public hkbNamedEventPayload {
public:
	hkbNamedIntEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag) {}
	int m_data;
};

hkbNamedIntEventPayload *hkbNamedIntEventPayload_ctor(hkbNamedIntEventPayload *self, hkFinishLoadedObjectFlag flag)
{
	self->hkbNamedIntEventPayload::hkbNamedIntEventPayload(flag);
	return self;
}
}   // namespace f4m_1419864f0

// @f4 0x141986510
// hkbNamedRealEventPayload::hkbNamedRealEventPayload   hkbeventpayload.h:161
namespace f4m_141986520 {
// src: PC_PDB_2019 0x141986520

// hkStringPtr's finish-loaded constructor: an empty string pointer.
extern "C" void hkStringPtr_ctor(void* self);

// The two vtables, written out because the staging pack declares no shared types for this unit.
extern const void* const DAT_142de1c08[];
extern const void* const DAT_142de1c30[];

struct hkFinishLoadedObjectFlag {
    int m_finishing;
};

struct hkbNamedEventPayload {
    virtual ~hkbNamedEventPayload();
    void* unk08;
};

struct hkStringPtr {
    void* unk00;
};

struct hkbNamedRealEventPayload : hkbNamedEventPayload {
    hkStringPtr m_name;
    float m_data;
    hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag);
};

// A finish-loaded constructor: the base vtable is installed, the name's string pointer is
// constructed in place, then the final vtable replaces the base one before returning this.
hkbNamedRealEventPayload::hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag)
{
    *(const void**)(this) = DAT_142de1c08;
    hkStringPtr_ctor(&m_name);
    *(const void**)(this) = DAT_142de1c30;
}
}   // namespace f4m_141986520

// @f4 0x141986540
// hkbNamedStringEventPayload::hkbNamedStringEventPayload   hkbeventpayload.h:203
namespace f4m_141986550 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986550
hkbNamedStringEventPayload::hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw()
    : hkbNamedEventPayload(flag), m_data(flag)
{
}
}   // namespace f4m_141986550

// @f4 0x1419865d0
// hkbNamedEventPayload::~hkbNamedEventPayload
namespace f4m_1419865e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbNamedEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419865e0

// @f4 0x141986600
// hkbNamedIntEventPayload::~hkbNamedIntEventPayload
namespace f4m_141986610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbNamedIntEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986610

// @f4 0x141986630
// hkbNamedRealEventPayload::~hkbNamedRealEventPayload
namespace f4m_141986640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbNamedRealEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986640

// @f4 0x141986660
// hkbNamedStringEventPayload::~hkbNamedStringEventPayload
namespace f4m_141986670 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbNamedStringEventPayload_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986670

// @f4 0x141986730
// hkbIntEventPayload::operator delete   hkbeventpayload.h:76
namespace f4m_141986740 {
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

void hkbIntEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986740

// @f4 0x141986780
// hkbNamedEventPayload::operator delete   hkbeventpayload.h:128
namespace f4m_141986790 {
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

void hkbNamedEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986790

// @f4 0x1419867d0
// hkbNamedIntEventPayload::operator delete   hkbeventpayload.h:170
namespace f4m_1419867e0 {
// src: PC_PDB_2019 0x1419867e0

// Thread-local storage lookup, imported from the system DLL.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface: a payload is handed back with blockFree.
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();                    // 0x00
    virtual void* BlockAlloc(int numBytes);        // 0x08
    virtual void BlockFree(void* p, int numBytes); // 0x10
};

// The per-thread memory state; the allocator the thread allocates from hangs
// off it.
class ThreadMemory
{
public:
    unsigned char unknown_00[0x58]; // 0x00: thread memory state
    MemoryAllocator* pAllocator;    // 0x58
};

// The TLS index of the thread memory state.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbNamedIntEventPayload
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

private:
    unsigned char unknown_00[0x0a]; // 0x00: event payload header
    unsigned short m_sizeHint;      // 0x0a
    unsigned char unknown_0c[0x0c]; // 0x0c
    int m_data;                     // 0x18
};

// Returns the payload's block to the thread's allocator, with the size the
// payload itself records when it carries one.
void hkbNamedIntEventPayload::operator delete(void* p, unsigned __int64 nbytes)
{
    hkbNamedIntEventPayload* pThis = static_cast<hkbNamedIntEventPayload*>(p);
    unsigned int numBytes = static_cast<unsigned int>(nbytes);
    unsigned short hint = pThis->m_sizeHint;
    if (hint != 0xFFFF)
        numBytes = hint;

    ThreadMemory* pThreadMemory = static_cast<ThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    pThreadMemory->pAllocator->BlockFree(p, numBytes);
}
}   // namespace f4m_1419867e0

// @f4 0x141986820
// hkbNamedRealEventPayload::operator delete   hkbeventpayload.h:149
namespace f4m_141986830 {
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

void hkbNamedRealEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986830

// @f4 0x141986870
// hkbNamedStringEventPayload::operator delete   hkbeventpayload.h:191
namespace f4m_141986880 {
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

void hkbNamedStringEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986880

// @f4 0x1419868c0
// hkbRealEventPayload::operator delete   hkbeventpayload.h:55
namespace f4m_1419868d0 {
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

void hkbRealEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419868d0

// @f4 0x141986910
// hkbIntEventPayload::`scalar deleting destructor'
namespace f4m_141986920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141986920(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141986920

// @f4 0x1419869e0
// hkbNamedIntEventPayload::`scalar deleting destructor'
namespace f4m_1419869f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbNamedIntEventPayload;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkbNamedIntEventPayload
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x1419869f0 (hkbNamedIntEventPayload vector deleting destructor)
void* hkbNamedIntEventPayload_VectorDeletingDestructor(hkbNamedIntEventPayload* self, int flags)
{
    hkStringPtr_dtor(&self->m10, flags);
    self->m0 = DAT_142c4a7c0;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace f4m_1419869f0

// @f4 0x141986a50
// hkbNamedRealEventPayload::`scalar deleting destructor'
namespace f4m_141986a60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbNamedRealEventPayload_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace f4m_141986a60

// @f4 0x141986b30
// hkbRealEventPayload::`scalar deleting destructor'
namespace f4m_141986b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141986b40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141986b40

// @f4 0x142ae3480
// `dynamic initializer for 'hkbEventPayloadClass''   hkbeventpayloadreflection.cpp:54
namespace f4m_142ae3490 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventPayloadClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbEventPayloadClass()
{
    hkClass_ctor(hkbEventPayloadClass_f, "hkbEventPayload", hkReferencedObjectClass_f, 16,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3490

// @f4 0x142ae34e0
// `dynamic initializer for 'hkbEventPayloadListClass''   hkbeventpayloadreflection.cpp:133
namespace f4m_142ae34f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbEventPayloadListClass_f;
extern const hkClass hkbEventPayloadClass_f;
extern hkClassMember const hkbEventPayloadListClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventPayloadList"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventPayloadList()
{
    hkClass_ctor(&hkbEventPayloadListClass_f, "hkbEventPayloadList", &hkbEventPayloadClass_f, 0x20, 0, 0,
                  0, 0, hkbEventPayloadListClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae34f0

// @f4 0x142ae3550
// `dynamic initializer for 'hkbEventPayloadListTypeInfo''   hkbeventpayloadreflection.cpp:175
namespace f4m_142ae3560 {
extern const char* hkbEventPayloadListTypeInfo_f;
extern const char* DAT_145b07f88;
extern void* DAT_145b07f90;
extern void* DAT_145b07f98;
extern void* DAT_145b07fa0;
extern unsigned __int64 DAT_145b07fa8;
void* getVtablehkbEventPayloadList_f();
void finishLoadedObjecthkbEventPayloadList_f(void* apObject);
void cleanupLoadedObjecthkbEventPayloadList_f(void* apObject);

void init_hkbEventPayloadListTypeInfo()
{
	void* pType = getVtablehkbEventPayloadList_f();
	hkbEventPayloadListTypeInfo_f = "hkbEventPayloadList";
	DAT_145b07f88 = "!hkbEventPayloadList";
	DAT_145b07f90 = finishLoadedObjecthkbEventPayloadList_f;
	DAT_145b07f98 = cleanupLoadedObjecthkbEventPayloadList_f;
	DAT_145b07fa0 = pType;
	DAT_145b07fa8 = 0x20;
}
}   // namespace f4m_142ae3560

// @f4 0x142ae35b0
// `dynamic initializer for 'hkbEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:96
namespace f4m_142ae35c0 {
void cleanupLoadedObjecthkbEventPayload_f(void* object);
void finishLoadedObjecthkbEventPayload_f(void* object);
void* getVtablehkbEventPayload_f();

struct TypeInfo_142ae35c0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142ae35c0 hkbEventPayloadTypeInfo_f;

// Registers the Havok type info for hkbEventPayload (src: STRING "hkbEventPayload").
void init_hkbEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbEventPayload_f();
    hkbEventPayloadTypeInfo_f.name = "hkbEventPayload";
    hkbEventPayloadTypeInfo_f.scopedName = "!hkbEventPayload";
    hkbEventPayloadTypeInfo_f.finishLoaded = finishLoadedObjecthkbEventPayload_f;
    hkbEventPayloadTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbEventPayload_f;
    hkbEventPayloadTypeInfo_f.classInfo = classInfo;
    hkbEventPayloadTypeInfo_f.size = 0x10;
}
}   // namespace f4m_142ae35c0

// @f4 0x142ae3610
// `dynamic initializer for 'hkbIntEventPayloadClass''   hkbeventpayloadreflection.cpp:212
namespace f4m_142ae3620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbIntEventPayloadClass_f;
extern const hkClass hkbEventPayloadClass_f;
extern hkClassMember const hkbIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntEventPayload()
{
    hkClass_ctor(&hkbIntEventPayloadClass_f, "hkbIntEventPayload", &hkbEventPayloadClass_f, 0x18, 0, 0,
                  0, 0, hkbIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3620

// @f4 0x142ae3680
// `dynamic initializer for 'hkbIntEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:254
namespace f4m_142ae3690 {
extern const char* hkbIntEventPayloadTypeInfo_f;
extern const char* DAT_145b08008;
extern void* DAT_145b08010;
extern void* DAT_145b08018;
extern void* DAT_145b08020;
extern unsigned __int64 DAT_145b08028;
void* getVtablehkbIntEventPayload_f();
void finishLoadedObjecthkbIntEventPayload_f(void* apObject);
void cleanupLoadedObjecthkbIntEventPayload_f(void* apObject);

void init_hkbIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbIntEventPayload_f();
	hkbIntEventPayloadTypeInfo_f = "hkbIntEventPayload";
	DAT_145b08008 = "!hkbIntEventPayload";
	DAT_145b08010 = finishLoadedObjecthkbIntEventPayload_f;
	DAT_145b08018 = cleanupLoadedObjecthkbIntEventPayload_f;
	DAT_145b08020 = pType;
	DAT_145b08028 = 0x18;
}
}   // namespace f4m_142ae3690

// @f4 0x142ae36e0
// `dynamic initializer for 'hkbNamedEventPayloadClass''   hkbeventpayloadreflection.cpp:291
namespace f4m_142ae36f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedEventPayloadClass_f;
extern const hkClass hkbEventPayloadClass_f;
extern hkClassMember const hkbNamedEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedEventPayload()
{
    hkClass_ctor(&hkbNamedEventPayloadClass_f, "hkbNamedEventPayload", &hkbEventPayloadClass_f, 0x18, 0, 0,
                  0, 0, hkbNamedEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae36f0

// @f4 0x142ae3750
// `dynamic initializer for 'hkbNamedEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:333
namespace f4m_142ae3760 {
struct hkbNamedEventPayload
{
    const void* vtable;
    uint16_t memorySizeAndFlags;
    int16_t referenceCount;
    const char* name;
};


const void* getVtablehkbNamedEventPayload_f();
void finishLoadedObjecthkbNamedEventPayload_f(hkbNamedEventPayload* payload, int finishing);
void cleanupLoadedObjecthkbNamedEventPayload_f(hkbNamedEventPayload* payload);

extern const char* hkbNamedEventPayloadTypeInfo_f;
extern const char* DAT_145b08088;
extern void (*DAT_145b08090)(hkbNamedEventPayload*, int);
extern void (*DAT_145b08098)(hkbNamedEventPayload*);
extern const void* DAT_145b080a0;
extern size_t DAT_145b080a8;

void init_hkbNamedEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbNamedEventPayload_f();
    hkbNamedEventPayloadTypeInfo_f = "hkbNamedEventPayload";
    DAT_145b08088 = "!hkbNamedEventPayload";
    DAT_145b08090 = finishLoadedObjecthkbNamedEventPayload_f;
    DAT_145b08098 = cleanupLoadedObjecthkbNamedEventPayload_f;
    DAT_145b080a0 = payloadVtable;
    DAT_145b080a8 = sizeof(hkbNamedEventPayload);
}
}   // namespace f4m_142ae3760

// @f4 0x142ae37b0
// `dynamic initializer for 'hkbNamedIntEventPayloadClass''   hkbeventpayloadreflection.cpp:370
namespace f4m_142ae37c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedIntEventPayloadClass_f;
extern const hkClass hkbNamedEventPayloadClass_f;
extern hkClassMember const hkbNamedIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedIntEventPayload()
{
    hkClass_ctor(&hkbNamedIntEventPayloadClass_f, "hkbNamedIntEventPayload", &hkbNamedEventPayloadClass_f, 0x20, 0, 0,
                  0, 0, hkbNamedIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae37c0

// @f4 0x142ae3820
// `dynamic initializer for 'hkbNamedIntEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:412
namespace f4m_142ae3830 {
extern const char* hkbNamedIntEventPayloadTypeInfo_f;
extern const char* DAT_145b08108;
extern void* DAT_145b08110;
extern void* DAT_145b08118;
extern void* DAT_145b08120;
extern unsigned __int64 DAT_145b08128;
void* getVtablehkbNamedIntEventPayload_f();
void finishLoadedObjecthkbNamedIntEventPayload_f(void* apObject);
void cleanupLoadedObjecthkbNamedIntEventPayload_f(void* apObject);

void init_hkbNamedIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedIntEventPayload_f();
	hkbNamedIntEventPayloadTypeInfo_f = "hkbNamedIntEventPayload";
	DAT_145b08108 = "!hkbNamedIntEventPayload";
	DAT_145b08110 = finishLoadedObjecthkbNamedIntEventPayload_f;
	DAT_145b08118 = cleanupLoadedObjecthkbNamedIntEventPayload_f;
	DAT_145b08120 = pType;
	DAT_145b08128 = 0x20;
}
}   // namespace f4m_142ae3830

// @f4 0x142ae3880
// `dynamic initializer for 'hkbNamedRealEventPayloadClass''   hkbeventpayloadreflection.cpp:449
namespace f4m_142ae3890 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedRealEventPayloadClass_f;
extern const hkClass hkbNamedEventPayloadClass_f;
extern hkClassMember const hkbNamedRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedRealEventPayload()
{
    hkClass_ctor(&hkbNamedRealEventPayloadClass_f, "hkbNamedRealEventPayload", &hkbNamedEventPayloadClass_f, 0x20, 0, 0,
                  0, 0, hkbNamedRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3890

// @f4 0x142ae38f0
// `dynamic initializer for 'hkbNamedRealEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:491
namespace f4m_142ae3900 {
extern const char* hkbNamedRealEventPayloadTypeInfo_f;
extern const char* DAT_145b08188;
extern void* DAT_145b08190;
extern void* DAT_145b08198;
extern void* DAT_145b081a0;
extern unsigned __int64 DAT_145b081a8;
void* getVtablehkbNamedRealEventPayload_f();
void finishLoadedObjecthkbNamedRealEventPayload_f(void* apObject);
void cleanupLoadedObjecthkbNamedRealEventPayload_f(void* apObject);

void init_hkbNamedRealEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedRealEventPayload_f();
	hkbNamedRealEventPayloadTypeInfo_f = "hkbNamedRealEventPayload";
	DAT_145b08188 = "!hkbNamedRealEventPayload";
	DAT_145b08190 = finishLoadedObjecthkbNamedRealEventPayload_f;
	DAT_145b08198 = cleanupLoadedObjecthkbNamedRealEventPayload_f;
	DAT_145b081a0 = pType;
	DAT_145b081a8 = 0x20;
}
}   // namespace f4m_142ae3900

// @f4 0x142ae3950
// `dynamic initializer for 'hkbNamedStringEventPayloadClass''   hkbeventpayloadreflection.cpp:528
namespace f4m_142ae3960 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedStringEventPayloadClass_f;
extern const hkClass hkbNamedEventPayloadClass_f;
extern hkClassMember const hkbNamedStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedStringEventPayload()
{
    hkClass_ctor(&hkbNamedStringEventPayloadClass_f, "hkbNamedStringEventPayload", &hkbNamedEventPayloadClass_f, 0x20, 0, 0,
                  0, 0, hkbNamedStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3960

// @f4 0x142ae39c0
// `dynamic initializer for 'hkbNamedStringEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:570
namespace f4m_142ae39d0 {
extern const char* hkbNamedStringEventPayloadTypeInfo_f;
extern const char* DAT_145b08208;
extern void* DAT_145b08210;
extern void* DAT_145b08218;
extern void* DAT_145b08220;
extern unsigned __int64 DAT_145b08228;
void* getVtablehkbNamedStringEventPayload_f();
void finishLoadedObjecthkbNamedStringEventPayload_f(void* apObject);
void cleanupLoadedObjecthkbNamedStringEventPayload_f(void* apObject);

void init_hkbNamedStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedStringEventPayload_f();
	hkbNamedStringEventPayloadTypeInfo_f = "hkbNamedStringEventPayload";
	DAT_145b08208 = "!hkbNamedStringEventPayload";
	DAT_145b08210 = finishLoadedObjecthkbNamedStringEventPayload_f;
	DAT_145b08218 = cleanupLoadedObjecthkbNamedStringEventPayload_f;
	DAT_145b08220 = pType;
	DAT_145b08228 = 0x20;
}
}   // namespace f4m_142ae39d0

// @f4 0x142ae3a20
// `dynamic initializer for 'hkbRealEventPayloadClass''   hkbeventpayloadreflection.cpp:607
namespace f4m_142ae3a30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbRealEventPayloadClass_f;
extern const hkClass hkbEventPayloadClass_f;
extern hkClassMember const hkbRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealEventPayload()
{
    hkClass_ctor(&hkbRealEventPayloadClass_f, "hkbRealEventPayload", &hkbEventPayloadClass_f, 0x18, 0, 0,
                  0, 0, hkbRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3a30

// @f4 0x142ae3a90
// `dynamic initializer for 'hkbRealEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:649
namespace f4m_142ae3aa0 {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry hkbRealEventPayloadTypeInfo_f;
// Returns the hkClass of hkbRealEventPayload.
void* getVtablehkbRealEventPayload_f();
void finishLoadedObjecthkbRealEventPayload_2(void* object);
void cleanupLoadedObjecthkbRealEventPayload_2(void* object);

// src: string "hkbRealEventPayload" - static initializer of its class entry.
void init_hkbRealEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbRealEventPayload_f();
    hkbRealEventPayloadTypeInfo_f.name = "hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo_f.scopedName = "!hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo_f.finishFunction = finishLoadedObjecthkbRealEventPayload_2;
    hkbRealEventPayloadTypeInfo_f.cleanupFunction = cleanupLoadedObjecthkbRealEventPayload_2;
    hkbRealEventPayloadTypeInfo_f.classInfo = classInfo;
    hkbRealEventPayloadTypeInfo_f.size = 0x18;
}
}   // namespace f4m_142ae3aa0

// @f4 0x142ae3af0
// `dynamic initializer for 'hkbStringEventPayloadClass''   hkbeventpayloadreflection.cpp:686
namespace f4m_142ae3b00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStringEventPayloadClass_f;
extern const hkClass hkbEventPayloadClass_f;
extern hkClassMember const hkbStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStringEventPayload()
{
    hkClass_ctor(&hkbStringEventPayloadClass_f, "hkbStringEventPayload", &hkbEventPayloadClass_f, 0x18, 0, 0,
                  0, 0, hkbStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3b00

// @f4 0x142ae3b60
// `dynamic initializer for 'hkbStringEventPayloadTypeInfo''   hkbeventpayloadreflection.cpp:728
namespace f4m_142ae3b70 {
extern const char* hkbStringEventPayloadTypeInfo_f;
extern const char* DAT_145b08308;
extern void* DAT_145b08310;
extern void* DAT_145b08318;
extern void* DAT_145b08320;
extern unsigned __int64 DAT_145b08328;
void* getVtablehkbStringEventPayload();
void finishLoadedObjecthkbStringEventPayload_f(void* apObject);
void cleanupLoadedObjecthkbStringEventPayload_f(void* apObject);

void init_hkbStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbStringEventPayload();
	hkbStringEventPayloadTypeInfo_f = "hkbStringEventPayload";
	DAT_145b08308 = "!hkbStringEventPayload";
	DAT_145b08310 = finishLoadedObjecthkbStringEventPayload_f;
	DAT_145b08318 = cleanupLoadedObjecthkbStringEventPayload_f;
	DAT_145b08320 = pType;
	DAT_145b08328 = 0x18;
}
}   // namespace f4m_142ae3b70
