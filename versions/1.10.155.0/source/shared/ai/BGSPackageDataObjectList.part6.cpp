#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>

// @f4 0x1406ae520
// ObjectListItem::~ObjectListItem   bgspackagedataobjectlist.cpp:46
namespace f4m_1406ae530 {
extern float DAT_14371b438;

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData {
public:
    virtual ~IPackageData() {}
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};
struct ObjectHandle {
    unsigned int handle;
    ObjectHandle &operator=(const ObjectHandle &rhs) { handle = rhs.handle; return *this; }
};
extern ObjectHandle BSUntypedPointerHandle_hNull;
class ObjectListItem : public IAITarget {
public:
    ObjectHandle hRef;
    void *pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
    virtual ~ObjectListItem();
};

// src: PC_PDB_2019 0x1406ae530
ObjectListItem::~ObjectListItem()
{
    hRef = BSUntypedPointerHandle_hNull;
    pObject = 0;
    iAmount = 0;
    uiAcquireType = 0xffffffff;
    fSortDist = 0.0f;
    fRadius = DAT_14371b438;
}
}   // namespace f4m_1406ae530

// @f4 0x1406b0900
// ObjectListItem::`scalar deleting destructor'
namespace f4m_1406b0910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    int m28; // +0x28
    float m2c; // +0x2c
};

extern float DAT_14371b438;
extern int DAT_1438cce00;
extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];
extern unsigned char DAT_142ceef98[];
extern unsigned char DAT_142cef008[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ObjectListItem_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ceef98;
    apArg1->m8 = DAT_142cef008;
    (&apArg1->m10)[0] = BSUntypedPointerHandle_hNull;
    apArg1->m24 = 0xffffffff;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m2c = DAT_14371b438;
    apArg1->m8 = DAT_142cee048;
    apArg1->m0 = DAT_142cee0b8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406b0910
