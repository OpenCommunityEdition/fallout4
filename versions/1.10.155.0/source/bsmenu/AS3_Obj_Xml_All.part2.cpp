#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x142417c00
// Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::XMLNode   as3_obj_xml_xmlnode.cpp:45
namespace f4m_142417c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20]; // +0x8
    Object2* m28; // +0x28
    uint8_t pad30[0x10]; // +0x30
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4]; // +0x64
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x80]; // +0x0
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10]; // +0x0
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208]; // +0x0
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40]; // +0x0
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18]; // +0x0
    int m18; // +0x18
};

extern unsigned char DAT_142f19800[];
void fl_Object_ctor_3(Object*, void*, void*, void*);

void* fl_xml_XMLNode_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    fl_Object_ctor_3(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142f19800;
    (&apArg1->m40)[0] = 0;
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    Object5* nameStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m58 = nameStr;
    ++((Object6*)nameStr)->m18;
    apArg1->m60 = 0;
    Object5* valueStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m68 = valueStr;
    ++((Object6*)valueStr)->m18;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace f4m_142417c10

// @f4 0x1424181e0
// Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::`scalar deleting destructor'
namespace f4m_1424181f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_xml_XMLNode_dtor(void* apThis);

void* fl_xml_XMLNode_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_xml_XMLNode_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424181f0
