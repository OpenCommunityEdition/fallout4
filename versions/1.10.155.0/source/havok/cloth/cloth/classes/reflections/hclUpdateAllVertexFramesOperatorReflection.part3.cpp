#include "f4_common.h"


// @f4 0x141e04110
// cleanupLoadedObjecthclUpdateAllVertexFramesOperator   hclupdateallvertexframesoperatorreflection.cpp:83
namespace f4m_141e04120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclUpdateAllVertexFramesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04120

// @f4 0x141e04150
// hclUpdateAllVertexFramesOperator::hclUpdateAllVertexFramesOperator   hclupdateallvertexframesoperator.h:127
namespace f4m_141e04160 {
// The default constructor of hclUpdateAllVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (12).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04160 {
    NameString_141e04160() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e04160   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator();
    virtual ~hclUpdateAllVertexFramesOperator();
};

hclUpdateAllVertexFramesOperator::hclUpdateAllVertexFramesOperator()
{
    type = 12;
}
}   // namespace f4m_141e04160

// @f4 0x142b0fbd0
// `dynamic initializer for 'hclUpdateAllVertexFramesOperatorClass''   hclupdateallvertexframesoperatorreflection.cpp:67
namespace f4m_142b0fbe0 {
extern const char DAT_142ddf4c8[];  // "hclUpdateAllVertexFramesOperator"
extern const unsigned char hclUpdateAllVertexFramesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclUpdateAllVertexFramesOperatorClass_f[];

extern "C" void hkClass_ctor(void*, const char*, void*, int,
    void*, int, void*, int, const void*, int, void*, void*, int, int);  // hkClass::hkClass

// src: PDB 1.10.155 - dynamic initializer for hclUpdateAllVertexFramesOperatorClass
void init_hclUpdateAllVertexFramesOperatorClass()
{
    hkClass_ctor(hclUpdateAllVertexFramesOperatorClass_f, DAT_142ddf4c8, hclOperatorClass, 0x90,
        nullptr, 0, nullptr, 0, hclUpdateAllVertexFramesOperatorClass_Members, 0xb,
        nullptr, nullptr, 0, 3);
}
}   // namespace f4m_142b0fbe0

// @f4 0x142b0fc40
// `dynamic initializer for 'hclUpdateAllVertexFramesOperatorTypeInfo''   hclupdateallvertexframesoperatorreflection.cpp:109
namespace f4m_142b0fc50 {
extern const void* hclUpdateAllVertexFramesOperatorTypeInfo_f;
extern const void* DAT_146573fd8;
extern void (*DAT_146573fe0)();
extern void (*DAT_146573fe8)();
extern void* DAT_146573ff0;
extern unsigned __int64 DAT_146573ff8;
extern char DAT_142ddf4c8[];
extern char DAT_142e8f2b0[];
void* getVtablehclUpdateAllVertexFramesOperator();
void finishLoadedObjecthclUpdateAllVertexFramesOperator();
void cleanupLoadedObjecthclUpdateAllVertexFramesOperator_f();

void init_hclUpdateAllVertexFramesOperatorTypeInfo()
{
	void* pResult = getVtablehclUpdateAllVertexFramesOperator();
	hclUpdateAllVertexFramesOperatorTypeInfo_f = DAT_142ddf4c8;
	DAT_146573fd8 = DAT_142e8f2b0;
	DAT_146573fe0 = finishLoadedObjecthclUpdateAllVertexFramesOperator;
	DAT_146573fe8 = cleanupLoadedObjecthclUpdateAllVertexFramesOperator_f;
	DAT_146573ff0 = pResult;
	DAT_146573ff8 = 0x90;
}
}   // namespace f4m_142b0fc50
