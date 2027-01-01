#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02140
// hclStandardLinkConstraintSet::staticClass   hclstandardlinkconstraintsetreflection.cpp:111
namespace f4m_141e02150 {
extern char hclStandardLinkConstraintSetClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclStandardLinkConstraintSet_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclStandardLinkConstraintSet_staticClass() const
{
    return &hclStandardLinkConstraintSetClass_f;
}
}   // namespace f4m_141e02150

// @f4 0x141e02150
// hclStandardLinkConstraintSet::Link::staticClass   hclstandardlinkconstraintsetreflection.cpp:63
namespace f4m_141e02160 {
extern char hclStandardLinkConstraintSetLinkClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclStandardLinkConstraintSet_Link_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclStandardLinkConstraintSet_Link_staticClass() const
{
    return &hclStandardLinkConstraintSetLinkClass_f;
}
}   // namespace f4m_141e02160

// @f4 0x141e02160
// cleanupLoadedObjecthclStandardLinkConstraintSetLink   hclstandardlinkconstraintsetreflection.cpp:70
namespace f4m_141e02170 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetLink_f()
{
}
}   // namespace f4m_141e02170

// @f4 0x141e021b0
// cleanupLoadedObjecthclStandardLinkConstraintSet   hclstandardlinkconstraintsetreflection.cpp:124
namespace f4m_141e021c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStandardLinkConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e021c0

// @f4 0x141e02220
// hclStandardLinkConstraintSet::hclStandardLinkConstraintSet   hclstandardlinkconstraintset.h:86
namespace f4m_141e02230 {
// The default constructor of hclStandardLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02230 {
    NameString_141e02230() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02230   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet();
    virtual ~hclStandardLinkConstraintSet();
};

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet()
{
    type = 1;
}
}   // namespace f4m_141e02230

// @f4 0x141e02390
// hclStandardLinkConstraintSet::`scalar deleting destructor'
namespace f4m_141e023a0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();Owner* hclStandardLinkConstraintSet_scalar_deleting_destructor(unsigned);};Owner* Owner::hclStandardLinkConstraintSet_scalar_deleting_destructor(unsigned flags){array.release(12);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141e023a0

// @f4 0x142b0eba0
// `dynamic initializer for 'hclStandardLinkConstraintSetClass''   hclstandardlinkconstraintsetreflection.cpp:108
namespace f4m_142b0ebb0 {
extern unsigned char hclStandardLinkConstraintSetClass_Members[];
extern unsigned char hclStandardLinkConstraintSetClass_f[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetClass_f, "hclStandardLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclStandardLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ebb0

// @f4 0x142b0ec10
// `dynamic initializer for 'hclStandardLinkConstraintSetLinkClass''   hclstandardlinkconstraintsetreflection.cpp:60
namespace f4m_142b0ec20 {
extern unsigned char hclStandardLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclStandardLinkConstraintSetLinkClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetLinkClass_f, "hclStandardLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, hclStandardLinkConstraintSet_LinkClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ec20

// @f4 0x142b0ec70
// `dynamic initializer for 'hclStandardLinkConstraintSetTypeInfo''   hclstandardlinkconstraintsetreflection.cpp:150
namespace f4m_142b0ec80 {
extern const char* hclStandardLinkConstraintSetTypeInfo_f;
extern const char* DAT_146573588;
extern void* DAT_146573590;
extern void* DAT_146573598;
extern void* DAT_1465735a0;
extern unsigned __int64 DAT_1465735a8;
void* getVtablehclStandardLinkConstraintSet();
void finishLoadedObjecthclStandardLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSet_f(void* apObject);

void init_hclStandardLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSet();
	hclStandardLinkConstraintSetTypeInfo_f = "hclStandardLinkConstraintSet";
	DAT_146573588 = "!hclStandardLinkConstraintSet";
	DAT_146573590 = finishLoadedObjecthclStandardLinkConstraintSet;
	DAT_146573598 = cleanupLoadedObjecthclStandardLinkConstraintSet_f;
	DAT_1465735a0 = pType;
	DAT_1465735a8 = 0x30;
}
}   // namespace f4m_142b0ec80
