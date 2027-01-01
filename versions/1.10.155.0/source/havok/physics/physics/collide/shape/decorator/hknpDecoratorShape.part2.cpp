#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"

// @f4 0x1418976c0
// hknpDecoratorShape::hknpDecoratorShape   hknpdecoratorshape.cpp:17
namespace f4m_1418976d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x13];
    unsigned char m13; // +0x13
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    unsigned char m13; // +0x13
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

extern unsigned char DAT_142dcd738[];

Object2* hknpDecoratorShape_ctor(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m13;
    apArg1->m8 = 0xffff0001;
    apArg1->m13 = value;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dcd738;
    apArg1->m12 = 0;
    apArg1->m18 = 0;
    apArg1->m14 = 0;
    apArg1->m10 = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace f4m_1418976d0

// @f4 0x141897750
// hknpDecoratorShape::getMutationSignals   hknpdecoratorshape.cpp:170
namespace f4m_141897760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void hknpDecoratorShape_getMutationSignals(Object* apArg1)
{
    apArg1->m30->vf7();
}
}   // namespace f4m_141897760

// @f4 0x141897830
// hknpDecoratorShape::getFaceVertices   hknpdecoratorshape.cpp:88
namespace f4m_141897840 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void hknpDecoratorShape_getFaceVertices(Object* apArg1)
{
    apArg1->m30->vf14();
}
}   // namespace f4m_141897840
