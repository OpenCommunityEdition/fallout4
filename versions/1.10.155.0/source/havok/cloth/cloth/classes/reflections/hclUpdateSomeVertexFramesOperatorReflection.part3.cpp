#include "f4_common.h"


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
