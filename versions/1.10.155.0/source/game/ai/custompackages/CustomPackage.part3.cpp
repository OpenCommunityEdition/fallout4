#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f51f80
// CustomActorPackageData::SaveGame   custompackage.cpp:85
namespace f4m_140f51f90 {
struct Buffer;
struct PackageData;
struct ProcState;

struct Buffer
{
    virtual void s0();
    virtual void* s1();
    char* m8;
    unsigned int m10;
    unsigned int m14;
};

struct PackageData
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned short m38;
};

struct ProcState
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void* s5();
    virtual void s6(void*, void*);
};

struct VersionSink
{
    volatile unsigned int value;
};

extern unsigned char DAT_142c4bb83[];

unsigned char TESForm_IsCreated(void*);
void BGSPackageDataList_SaveGame(void*, void*, void*);
void BGSPackageDataList_SaveGameAllData(void*, void*);
void* TESPackage_GetCustomPackageData(void*);
void BGSSaveGameBuffer_SaveString(void*, const char*, unsigned int);
void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
void* BSFixedString_QString(void*);

void CustomActorPackageData_SaveGame(char* thisPtr, Buffer* buffer)
{
    void* form = buffer->s1();
    PackageData* pkg = (PackageData*)TESPackage_GetCustomPackageData(form);
    unsigned int uiversion = pkg->m38;
    VersionSink sink;
    sink.value = uiversion;
    unsigned int size = buffer->m14 + 4;
    if (size > buffer->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    unsigned int offset = buffer->m14;
    char* data = buffer->m8;
    *(unsigned int*)(data + offset) = uiversion;
    buffer->m14 = size;
    if (TESForm_IsCreated(form))
    {
        BGSPackageDataList_SaveGameAllData(thisPtr + 8, buffer);
    }
    else
    {
        BGSPackageDataList_SaveGame(thisPtr + 8, buffer, (char*)pkg + 8);
    }
    if (*(void**)(thisPtr + 0x20) != 0)
    {
        void* name = ((ProcState*)*(void**)(thisPtr + 0x20))->s5();
        const char* str = (const char*)BSFixedString_QString(name);
        BGSSaveGameBuffer_SaveString(buffer, str, 0);
        ((ProcState*)*(void**)(thisPtr + 0x20))->s6(buffer, thisPtr);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(buffer, (const char*)DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_140f51f90

// @f4 0x140f52370
// CustomActorPackageData::ClearProcedureExecState   custompackage.cpp:64
namespace f4m_140f52380 {
// src: reasoned layout from this function: the package data's object (slot 5 gives its type key)
class CustomPackageObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void* v05();
};

// src: reasoned layout from this function: the handler for that type (slot 2 takes the object)
class CustomPackageHandler {
public:
    virtual void v00(); virtual void v01();
    virtual void v02(CustomPackageObject* object);
};

class CustomPackageRegistry;
CustomPackageRegistry* BSTSingletonImplicit_QInstance();                                          // the handler registry
CustomPackageHandler* BSTFactoryManager_GetFactory(CustomPackageRegistry* registry, void* key);  // finds the handler for a key

// src: RTTI (.?AVCustomActorPackageData@@); fields from this function
struct CustomActorPackageDataView {
    uint8_t unk00[0x20];
    CustomPackageObject* object;   // 20
};

// src: RTTI (slot 4 of CustomActorPackageData's vtable); the function's name is not known. Hands the object at
// +0x20 to the registry's handler for its type (slot 5 key), then clears the pointer.
void CustomActorPackageData_ClearProcedureExecState(CustomActorPackageDataView* data)
{
    CustomPackageObject* object = data->object;
    if (object) {
        void* key = object->v05();
        CustomPackageHandler* handler = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), key);
        if (handler) {
            handler->v02(object);
        }
    }
    data->object = 0;
}
}   // namespace f4m_140f52380
