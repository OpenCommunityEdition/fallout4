#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418e1e20
// hkbSequence::staticClass   hkbsequencereflection.cpp:181
namespace f4m_1418e1e30 {
extern unsigned char hkbSequenceClass_f[];

void* hkbSequence_staticClass()
{
    return hkbSequenceClass_f;
}
}   // namespace f4m_1418e1e30

// @f4 0x1418e1e30
// finishLoadedObjecthkbSequence   hkbsequencereflection.cpp:188
namespace f4m_1418e1e40 {
void hkbSequence_ctor(void* object);

void finishLoadedObjecthkbSequence_f(void* object)
{
    if (object != 0)
        hkbSequence_ctor(object);
}
}   // namespace f4m_1418e1e40

// @f4 0x1418e1e50
// cleanupLoadedObjecthkbSequence   hkbsequencereflection.cpp:194
namespace f4m_1418e1e60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSequence_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1e60

// @f4 0x1418e1e60
// getVtablehkbSequence   hkbsequencereflection.cpp:198
namespace f4m_1418e1e70 {
void hkbSequence_ctor(void* pObject, int flag);

void* getVtablehkbSequence_f()
{
    char object[0x100];
    hkbSequence_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418e1e70

// @f4 0x142ae2dc0
// `dynamic initializer for 'hkbSequenceClass''   hkbsequencereflection.cpp:178
namespace f4m_142ae2dd0 {
extern unsigned char hkbSequence_Members[];
extern unsigned char hkbSequence_Default[];
extern unsigned char hkbSequenceClass_f[];
extern unsigned char hkbModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSequenceClass()
{
    hkClass_ctor(hkbSequenceClass_f, "hkbSequence", hkbModifierClass, 256, 0, 0, 0, 0, hkbSequence_Members, 15, hkbSequence_Default, 0, 0, 0);
}
}   // namespace f4m_142ae2dd0

// @f4 0x142ae2e30
// `dynamic initializer for 'hkbSequenceTypeInfo''   hkbsequencereflection.cpp:220
namespace f4m_142ae2e40 {
extern const char* hkbSequenceTypeInfo_f;
extern const char* DAT_145b07a68;
extern void* DAT_145b07a70;
extern void* DAT_145b07a78;
extern void* DAT_145b07a80;
extern unsigned __int64 DAT_145b07a88;
void* getVtablehkbSequence_f();
void finishLoadedObjecthkbSequence_f(void* apObject);
void cleanupLoadedObjecthkbSequence_f(void* apObject);

void init_hkbSequenceTypeInfo()
{
	void* pType = getVtablehkbSequence_f();
	hkbSequenceTypeInfo_f = "hkbSequence";
	DAT_145b07a68 = "!hkbSequence";
	DAT_145b07a70 = finishLoadedObjecthkbSequence_f;
	DAT_145b07a78 = cleanupLoadedObjecthkbSequence_f;
	DAT_145b07a80 = pType;
	DAT_145b07a88 = 0x100;
}
}   // namespace f4m_142ae2e40
