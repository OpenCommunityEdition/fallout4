#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8c90
// hkSimplePropertyValue::staticClass   hksimplepropertyreflection.cpp:114
namespace f4m_141de8ca0 {
extern unsigned char hkSimplePropertyValueClass_f[];

void* hkSimplePropertyValue_staticClass()
{
    return hkSimplePropertyValueClass_f;
}
}   // namespace f4m_141de8ca0

// @f4 0x141de8ca0
// hkSimpleProperty::staticClass   hksimplepropertyreflection.cpp:63
namespace f4m_141de8cb0 {
extern unsigned char hkSimplePropertyClass_f[];

void* hkSimpleProperty_staticClass()
{
    return hkSimplePropertyClass_f;
}
}   // namespace f4m_141de8cb0

// @f4 0x141de8cb0
// finishLoadedObjecthkSimpleProperty   hksimplepropertyreflection.cpp:70
namespace f4m_141de8cc0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSimpleProperty_f() {
}
}   // namespace f4m_141de8cc0

// @f4 0x141de8cc0
// cleanupLoadedObjecthkSimpleProperty   hksimplepropertyreflection.cpp:76
namespace f4m_141de8cd0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimpleProperty_f() {
}
}   // namespace f4m_141de8cd0

// @f4 0x141de8cd0
// cleanupLoadedObjecthkSimplePropertyValue   hksimplepropertyreflection.cpp:121
namespace f4m_141de8ce0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimplePropertyValue_f() {
}
}   // namespace f4m_141de8ce0

// @f4 0x141de8ce0
// hkSimpleProperty::hkSimpleProperty   hksimpleproperty.h:79
namespace f4m_141de8cf0 {
struct Obj_141de8cf0
{
    void* hkSimpleProperty_ctor();
};

void* Obj_141de8cf0::hkSimpleProperty_ctor()
{
    return this;
}
}   // namespace f4m_141de8cf0

// @f4 0x141de8cf0
// hkSimplePropertyValue::hkSimplePropertyValue   hksimpleproperty.h:31
namespace f4m_141de8d00 {
class hkSimplePropertyValue {
public:
    hkSimplePropertyValue();
};

hkSimplePropertyValue::hkSimplePropertyValue()
{
}
}   // namespace f4m_141de8d00

// @f4 0x141de8d00
// hkSimpleProperty::operator new   hksimpleproperty.h:53
namespace f4m_141de8d10 {
// src: PC_PDB_2019 0x141de8d10
class hkSimpleProperty {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkSimpleProperty::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8d10

// @f4 0x142b00af0
// `dynamic initializer for 'hkSimplePropertyClass''   hksimplepropertyreflection.cpp:60
namespace f4m_142b00b00 {
extern unsigned char hkSimplePropertyClass_Members[];
extern unsigned char hkSimplePropertyClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyClass()
{
    hkClass_ctor(hkSimplePropertyClass_f, "hkSimpleProperty", 0, 16, 0, 0, 0, 0, hkSimplePropertyClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b00b00

// @f4 0x142b00b60
// `dynamic initializer for 'hkSimplePropertyValueClass''   hksimplepropertyreflection.cpp:111
namespace f4m_142b00b70 {
extern unsigned char hkSimplePropertyValueClass_Members[];
extern unsigned char hkSimplePropertyValueClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyValueClass()
{
    hkClass_ctor(hkSimplePropertyValueClass_f, "hkSimplePropertyValue", 0, 8, 0, 0, 0, 0, hkSimplePropertyValueClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b00b70
