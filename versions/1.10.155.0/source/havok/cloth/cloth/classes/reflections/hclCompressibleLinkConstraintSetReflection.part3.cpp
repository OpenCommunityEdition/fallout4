#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa390
// cleanupLoadedObjecthclCompressibleLinkConstraintSetLink   hclcompressiblelinkconstraintsetreflection.cpp:71
namespace f4m_141dfa3a0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetLink_f()
{
}
}   // namespace f4m_141dfa3a0

// @f4 0x141dfa3e0
// cleanupLoadedObjecthclCompressibleLinkConstraintSet   hclcompressiblelinkconstraintsetreflection.cpp:125
namespace f4m_141dfa3f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa3f0

// @f4 0x141dfa450
// hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet   hclcompressiblelinkconstraintset.h:91
namespace f4m_141dfa460 {
// The default constructor of hclCompressibleLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (20).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa460 {
    NameString_141dfa460() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa460   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet();
    virtual ~hclCompressibleLinkConstraintSet();
};

hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet()
{
    type = 20;
}
}   // namespace f4m_141dfa460

// @f4 0x141dfa5c0
// hclCompressibleLinkConstraintSet::`scalar deleting destructor'
namespace f4m_141dfa5d0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();Owner* hclCompressibleLinkConstraintSet_scalar_deleting_destructor(unsigned);};Owner* Owner::hclCompressibleLinkConstraintSet_scalar_deleting_destructor(unsigned flags){array.release(16);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141dfa5d0

// @f4 0x142b0c020
// `dynamic initializer for 'hclCompressibleLinkConstraintSetClass''   hclcompressiblelinkconstraintsetreflection.cpp:109
namespace f4m_142b0c030 {
extern unsigned char hclCompressibleLinkConstraintSetClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetClass_f[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetClass_f, "hclCompressibleLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclCompressibleLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c030

// @f4 0x142b0c090
// `dynamic initializer for 'hclCompressibleLinkConstraintSetLinkClass''   hclcompressiblelinkconstraintsetreflection.cpp:61
namespace f4m_142b0c0a0 {
extern unsigned char hclCompressibleLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetLinkClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetLinkClass_f, "hclCompressibleLinkConstraintSetLink", 0, 16, 0, 0, 0, 0, hclCompressibleLinkConstraintSet_LinkClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c0a0

// @f4 0x142b0c0f0
// `dynamic initializer for 'hclCompressibleLinkConstraintSetTypeInfo''   hclcompressiblelinkconstraintsetreflection.cpp:151
namespace f4m_142b0c100 {
extern const char* hclCompressibleLinkConstraintSetTypeInfo_f;
extern const char* DAT_146571878;
extern void* DAT_146571880;
extern void* DAT_146571888;
extern void* DAT_146571890;
extern unsigned __int64 DAT_146571898;
void* getVtablehclCompressibleLinkConstraintSet();
void finishLoadedObjecthclCompressibleLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSet_f(void* apObject);

void init_hclCompressibleLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSet();
	hclCompressibleLinkConstraintSetTypeInfo_f = "hclCompressibleLinkConstraintSet";
	DAT_146571878 = "!hclCompressibleLinkConstraintSet";
	DAT_146571880 = finishLoadedObjecthclCompressibleLinkConstraintSet;
	DAT_146571888 = cleanupLoadedObjecthclCompressibleLinkConstraintSet_f;
	DAT_146571890 = pType;
	DAT_146571898 = 0x30;
}
}   // namespace f4m_142b0c100
