#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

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
