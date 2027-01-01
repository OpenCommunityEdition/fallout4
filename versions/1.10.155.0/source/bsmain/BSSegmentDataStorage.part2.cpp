#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf9bd0
// BSSegmentDataStorage::CreateClone   bssegmentdatastorage.cpp:77
namespace f4m_141cf9be0 {
class BSSegmentDataStorage;

BSSegmentDataStorage* BSSegmentDataStorage_CreateClone(BSSegmentDataStorage* self)
{
    return self;
}
}   // namespace f4m_141cf9be0

// @f4 0x141cf9be0
// BSSegmentDataStorage::CopyMembers   bssegmentdatastorage.cpp:87
namespace f4m_141cf9bf0 {
// Does nothing (an empty override or callback).
void BSSegmentDataStorage_CopyMembers()
{
}
}   // namespace f4m_141cf9bf0

// @f4 0x141cf9bf0
// BSSegmentDataStorage::ApplyTo   bssegmentdatastorage.cpp:32
namespace f4m_141cf9c00 {
class Target_141cf9c00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void* Slot60(void* value);
};

struct Object_141cf9c00 {
    char unk00[0x18];
    void* value;  // 18
};

// src: reasoned; slot 60 of the target with this object +0x18 value. Name unknown.
void* BSSegmentDataStorage_ApplyTo(const Object_141cf9c00* object, Target_141cf9c00* target)
{
    return target->Slot60(object->value);
}
}   // namespace f4m_141cf9c00

// @f4 0x141cf9c10
// BSSegmentDataStorage::Restore   bssegmentdatastorage.cpp:42
namespace f4m_141cf9c20 {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* type);
extern "C" void* BSSegmentDataStorage_TagS;

extern "C" void BSSegmentDataStorage_Restore(void* self)
{
    if (self == nullptr) {
        return;
    }
    void* obj = NiObjectNET_GetExtraData(self, &BSSegmentDataStorage_TagS);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(self);
        void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x3C])(self, arg);
    }
}
}   // namespace f4m_141cf9c20

// @f4 0x141cf9c50
// BSSegmentDataStorage::HasExtra   bssegmentdatastorage.cpp:57
namespace f4m_141cf9c60 {
extern char BSSegmentDataStorage_TagS;

void* NiObjectNET_GetExtraData(void* object, void* table);

// src: reasoned; true when NiObjectNET_GetExtraData finds the object in the global table. Name unknown.
bool BSSegmentDataStorage_HasExtra(void* object)
{
    return NiObjectNET_GetExtraData(object, &BSSegmentDataStorage_TagS) != 0;
}
}   // namespace f4m_141cf9c60

// @f4 0x142af57e0
// `dynamic initializer for 'BSSegmentDataStorage::TagS''   bssegmentdatastorage.cpp:25
namespace f4m_142af57f0 {
class BSFixedString;

extern BSFixedString BSSegmentDataStorage_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeSEGDATAFixedString()
{
    BSFixedString_ctor(&BSSegmentDataStorage_TagS, "SEGDATA");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af57f0

// @f4 0x142af5810
// `dynamic initializer for 'BSSegmentDataStorage::ms_RTTI''   bssegmentdatastorage.cpp:23
namespace f4m_142af5820 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSegmentDataStorage_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSegmentDataStorage type by name.  src: STRING "BSSegmentDataStorage"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSSegmentDataStorage_ms_RTTI, "BSSegmentDataStorage", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5820

// @f4 0x142bfec10
// `dynamic atexit destructor for 'BSSegmentDataStorage::TagS''
namespace f4m_142bfec20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSSegmentDataStorage_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSSegmentDataStorage_TagS); }
}   // namespace f4m_142bfec20
