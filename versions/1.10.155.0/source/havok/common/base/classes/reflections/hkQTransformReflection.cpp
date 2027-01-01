#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b80
// hkQTransform::staticClass   hkqtransformreflection.cpp:56
namespace f4m_141de8b90 {
extern unsigned char hkQTransformClass_f[];

void* hkQTransform_staticClass()
{
    return hkQTransformClass_f;
}
}   // namespace f4m_141de8b90

// @f4 0x141de8b90
// finishLoadedObjecthkQTransform   hkqtransformreflection.cpp:63
namespace f4m_141de8ba0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransform_f() {
}
}   // namespace f4m_141de8ba0

// @f4 0x141de8ba0
// cleanupLoadedObjecthkQTransform   hkqtransformreflection.cpp:69
namespace f4m_141de8bb0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransform_f() {
}
}   // namespace f4m_141de8bb0

// @f4 0x141de8bb0
// hkQTransform::hkQTransform   hkqtransform.inl:30
namespace f4m_141de8bc0 {
// src: PC_PDB_2019 0x141de8bc0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkQTransform {
public:
    hkQTransform(class hkFinishLoadedObjectFlag);
};

hkQTransform::hkQTransform(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de8bc0

// @f4 0x141de8bc0
// hkQTransformf::hkQTransformf   hkqtransformf.inl:31
namespace f4m_141de8bd0 {
struct Obj_141de8bd0
{
    void* hkQTransformf_ctor();
};

void* Obj_141de8bd0::hkQTransformf_ctor()
{
    return this;
}
}   // namespace f4m_141de8bd0

// @f4 0x141de8bd0
// hkQTransform::operator new   hkqtransform.h:25
namespace f4m_141de8be0 {
// src: PC_PDB_2019 0x141de8be0
class hkQTransform {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransform::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8be0

// @f4 0x142b00960
// `dynamic initializer for 'hkQTransformClass''   hkqtransformreflection.cpp:53
namespace f4m_142b00970 {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkQTransformClass_f;
extern char hkQTransformfClass;

// Static initializer: registers the hkQTransform class description.
void init_hkQTransformClass()
{
    hkClass_ctor(&hkQTransformClass_f, "hkQTransform", &hkQTransformfClass, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142b00970
