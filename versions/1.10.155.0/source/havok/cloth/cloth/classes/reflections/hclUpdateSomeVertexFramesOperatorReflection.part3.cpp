#include "f4_common.h"


// @f4 0x141e04540
// cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle   hclupdatesomevertexframesoperatorreflection.cpp:67
namespace f4m_141e04550 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle_f()
{
}
}   // namespace f4m_141e04550

// @f4 0x141e04590
// cleanupLoadedObjecthclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperatorreflection.cpp:134
namespace f4m_141e045a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e045a0

// @f4 0x141e04600
// hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperator.h:153
namespace f4m_141e04610 {
// The default constructor of hclUpdateSomeVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04610 {
    NameString_141e04610() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e04610   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator();
    virtual ~hclUpdateSomeVertexFramesOperator();
};

hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator()
{
    type = 13;
}
}   // namespace f4m_141e04610

// @f4 0x141e046b0
// hclUpdateSomeVertexFramesOperator::~hclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperator.h:36
namespace f4m_141e046c0 {
// src: RTTI hclUpdateSomeVertexFramesOperator -> hclOperator -> hkBaseObject; FNV owned-array teardown reference.
extern const unsigned char DAT_142e8f6c8[];
extern const unsigned char DAT_142e858f8[];
extern const unsigned char DAT_142c4a7c0[];
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple{unsigned short a,b,c;};template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Member{void* value;void hkStringPtr_dtor();};struct OperatorView{const void* vptr;void* field8;Member member;void* field18;Array<Triple> array20;Array<unsigned short> array30,array40,array50;Array<unsigned char> array60;Array<unsigned short> array70;Array<unsigned> array80,array90,arraya0;void hclUpdateSomeVertexFramesOperator_dtor();};
void OperatorView::hclUpdateSomeVertexFramesOperator_dtor(){vptr=DAT_142e8f6c8;arraya0.Clear(hkContainerHeapAllocator_s_alloc);array90.Clear(hkContainerHeapAllocator_s_alloc);array80.Clear(hkContainerHeapAllocator_s_alloc);array70.Clear(hkContainerHeapAllocator_s_alloc);array60.Clear(hkContainerHeapAllocator_s_alloc);array50.Clear(hkContainerHeapAllocator_s_alloc);array40.Clear(hkContainerHeapAllocator_s_alloc);array30.Clear(hkContainerHeapAllocator_s_alloc);array20.Clear(hkContainerHeapAllocator_s_alloc);vptr=DAT_142e858f8;member.hkStringPtr_dtor();vptr=DAT_142c4a7c0;}
}   // namespace f4m_141e046c0

// @f4 0x142b0fd70
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorClass''   hclupdatesomevertexframesoperatorreflection.cpp:118
namespace f4m_142b0fd80 {
extern unsigned char hclUpdateSomeVertexFramesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclUpdateSomeVertexFramesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclUpdateSomeVertexFramesOperatorClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorClass_f, "hclUpdateSomeVertexFramesOperator", hclOperatorClass, 192, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperatorClass_Members, 14, 0, 0, 0, 3);
}
}   // namespace f4m_142b0fd80

// @f4 0x142b0fde0
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorTriangleClass''   hclupdatesomevertexframesoperatorreflection.cpp:57
namespace f4m_142b0fdf0 {
extern unsigned char hclUpdateSomeVertexFramesOperator_TriangleClass_Members[];
extern unsigned char hclUpdateSomeVertexFramesOperatorTriangleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclUpdateSomeVertexFramesOperatorTriangleClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorTriangleClass_f, "hclUpdateSomeVertexFramesOperatorTriangle", 0, 6, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperator_TriangleClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fdf0

// @f4 0x142b0fe40
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorTypeInfo''   hclupdatesomevertexframesoperatorreflection.cpp:160
namespace f4m_142b0fe50 {
extern const void* hclUpdateSomeVertexFramesOperatorTypeInfo_f;
extern const void* DAT_146574128;
extern void (*DAT_146574130)();
extern void (*DAT_146574138)();
extern void* DAT_146574140;
extern unsigned __int64 DAT_146574148;
extern char DAT_142e8f790[];
extern char DAT_142e8f7b8[];
void* getVtablehclUpdateSomeVertexFramesOperator();
void finishLoadedObjecthclUpdateSomeVertexFramesOperator();
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f();

void init_hclUpdateSomeVertexFramesOperatorTypeInfo()
{
	void* pResult = getVtablehclUpdateSomeVertexFramesOperator();
	hclUpdateSomeVertexFramesOperatorTypeInfo_f = DAT_142e8f790;
	DAT_146574128 = DAT_142e8f7b8;
	DAT_146574130 = finishLoadedObjecthclUpdateSomeVertexFramesOperator;
	DAT_146574138 = cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f;
	DAT_146574140 = pResult;
	DAT_146574148 = 0xc0;
}
}   // namespace f4m_142b0fe50
