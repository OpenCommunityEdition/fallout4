#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf8a0
// finishLoadedObjecthkbStateChooserWrapper   hkbstatechooserreflection.cpp:96
namespace f4m_141ddf8b0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e47a10;

void finishLoadedObjecthkbStateChooserWrapper_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e47a10;
    }
}
}   // namespace f4m_141ddf8b0

// @f4 0x141ddf8c0
// cleanupLoadedObjecthkbStateChooserWrapper   hkbstatechooserreflection.cpp:102
namespace f4m_141ddf8d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateChooserWrapper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddf8d0

// @f4 0x141ddf8d0
// getVtablehkbStateChooserWrapper   hkbstatechooserreflection.cpp:106
namespace f4m_141ddf8e0 {
extern unsigned char DAT_142e47a10[];

void* getVtablehkbStateChooserWrapper_f()
{
    return DAT_142e47a10;
}
}   // namespace f4m_141ddf8e0

// @f4 0x141ddf8e0
// hkbCustomIdSelector::hkbCustomIdSelector   hkbcustomidselector.h:50
namespace f4m_141ddf8f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e479d8[];

Object* hkbCustomIdSelector_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e479d8;
    return apArg1;
}
}   // namespace f4m_141ddf8f0

// @f4 0x141ddf8f0
// hkbStateChooserWrapper::hkbStateChooserWrapper   hkbstatechooser.h:83
namespace f4m_141ddf900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47a10[];

Object* hkbStateChooserWrapper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47a10;
    return apArg1;
}
}   // namespace f4m_141ddf900

// @f4 0x141ddf910
// hkbStateChooserWrapper::~hkbStateChooserWrapper   hkbstatechooser.h:56
namespace f4m_141ddf920 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e47a10[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbStateChooserWrapper_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47a10;
    HkRemoveReference(apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf920

// @f4 0x141ddfaf0
// hkbStateChooserWrapper::canSelect   hkbstatechooser.h:62
namespace f4m_141ddfb00 {
enum hkbNodeType { StateChooserNode = 8 };
class hkbStateChooserWrapper { public: virtual bool canSelect(hkbNodeType nodeType); };
// src: PC_PDB_2019 0x141ddfb00
bool hkbStateChooserWrapper::canSelect(hkbNodeType nodeType) { return nodeType == StateChooserNode; }
}   // namespace f4m_141ddfb00

// @f4 0x141ddfb00
// hkbStateChooserWrapper::selectCustomId   hkbstatechooser.h:72
namespace f4m_141ddfb10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hkbStateChooserWrapper_selectCustomId(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace f4m_141ddfb10

// @f4 0x142af97b0
// `dynamic initializer for 'hkbStateChooserClass''   hkbstatechooserreflection.cpp:54
namespace f4m_142af97c0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbStateChooserClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbStateChooserClass()
{
    hkClass_ctor(hkbStateChooserClass_f, "hkbStateChooser", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af97c0

// @f4 0x142af9810
// `dynamic initializer for 'hkbStateChooserWrapperClass''   hkbstatechooserreflection.cpp:86
namespace f4m_142af9820 {
extern unsigned char hkbStateChooserWrapper_Members[];
extern unsigned char hkbCustomIdSelectorClass[];
extern unsigned char hkbStateChooserWrapperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbStateChooserWrapperClass()
{
    hkClass_ctor(hkbStateChooserWrapperClass_f, "hkbStateChooserWrapper", hkbCustomIdSelectorClass, 24, 0, 0, 0, 0, hkbStateChooserWrapper_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9820

// @f4 0x142af9880
// `dynamic initializer for 'hkbStateChooserWrapperTypeInfo''   hkbstatechooserreflection.cpp:128
namespace f4m_142af9890 {
extern const char* hkbStateChooserWrapperTypeInfo_f;
extern const char* DAT_146565968;
extern void* DAT_146565970;
extern void* DAT_146565978;
extern void* DAT_146565980;
extern unsigned __int64 DAT_146565988;
void* getVtablehkbStateChooserWrapper_f();
void finishLoadedObjecthkbStateChooserWrapper_f(void* apObject);
void cleanupLoadedObjecthkbStateChooserWrapper_f(void* apObject);

void init_hkbStateChooserWrapperTypeInfo()
{
	void* pType = getVtablehkbStateChooserWrapper_f();
	hkbStateChooserWrapperTypeInfo_f = "hkbStateChooserWrapper";
	DAT_146565968 = "!hkbStateChooserWrapper";
	DAT_146565970 = finishLoadedObjecthkbStateChooserWrapper_f;
	DAT_146565978 = cleanupLoadedObjecthkbStateChooserWrapper_f;
	DAT_146565980 = pType;
	DAT_146565988 = 0x18;
}
}   // namespace f4m_142af9890
