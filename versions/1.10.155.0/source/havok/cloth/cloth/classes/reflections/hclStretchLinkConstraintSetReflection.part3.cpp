#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e02e80
// cleanupLoadedObjecthclStretchLinkConstraintSetLink   hclstretchlinkconstraintsetreflection.cpp:70
namespace f4m_141e02e90 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetLink_f()
{
}
}   // namespace f4m_141e02e90

// @f4 0x141e02ed0
// cleanupLoadedObjecthclStretchLinkConstraintSet   hclstretchlinkconstraintsetreflection.cpp:124
namespace f4m_141e02ee0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStretchLinkConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02ee0

// @f4 0x141e02f40
// hclStretchLinkConstraintSet::hclStretchLinkConstraintSet   hclstretchlinkconstraintset.h:81
namespace f4m_141e02f50 {
// The default constructor of hclStretchLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (2).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02f50 {
    NameString_141e02f50() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02f50   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet();
    virtual ~hclStretchLinkConstraintSet();
};

hclStretchLinkConstraintSet::hclStretchLinkConstraintSet()
{
    type = 2;
}
}   // namespace f4m_141e02f50

// @f4 0x141e030b0
// hclStretchLinkConstraintSet::`scalar deleting destructor'
namespace f4m_141e030c0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();Owner* hclStretchLinkConstraintSet_scalar_deleting_destructor(unsigned);};Owner* Owner::hclStretchLinkConstraintSet_scalar_deleting_destructor(unsigned flags){array.release(12);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141e030c0

// @f4 0x142b0f220
// `dynamic initializer for 'hclStretchLinkConstraintSetClass''   hclstretchlinkconstraintsetreflection.cpp:108
namespace f4m_142b0f230 {
extern unsigned char hclStretchLinkConstraintSetClass_Members[];
extern unsigned char hclStretchLinkConstraintSetClass_f[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetClass_f, "hclStretchLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclStretchLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f230

// @f4 0x142b0f290
// `dynamic initializer for 'hclStretchLinkConstraintSetLinkClass''   hclstretchlinkconstraintsetreflection.cpp:60
namespace f4m_142b0f2a0 {
extern unsigned char hclStretchLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclStretchLinkConstraintSetLinkClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetLinkClass_f, "hclStretchLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, hclStretchLinkConstraintSet_LinkClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f2a0

// @f4 0x142b0f2f0
// `dynamic initializer for 'hclStretchLinkConstraintSetTypeInfo''   hclstretchlinkconstraintsetreflection.cpp:150
namespace f4m_142b0f300 {
extern const char* hclStretchLinkConstraintSetTypeInfo_f;
extern const char* DAT_1465739e8;
extern void* DAT_1465739f0;
extern void* DAT_1465739f8;
extern void* DAT_146573a00;
extern unsigned __int64 DAT_146573a08;
void* getVtablehclStretchLinkConstraintSet();
void finishLoadedObjecthclStretchLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclStretchLinkConstraintSet_f(void* apObject);

void init_hclStretchLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclStretchLinkConstraintSet();
	hclStretchLinkConstraintSetTypeInfo_f = "hclStretchLinkConstraintSet";
	DAT_1465739e8 = "!hclStretchLinkConstraintSet";
	DAT_1465739f0 = finishLoadedObjecthclStretchLinkConstraintSet;
	DAT_1465739f8 = cleanupLoadedObjecthclStretchLinkConstraintSet_f;
	DAT_146573a00 = pType;
	DAT_146573a08 = 0x30;
}
}   // namespace f4m_142b0f300
