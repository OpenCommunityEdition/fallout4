#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1418bc6f0
// BSiStateTaggingGenerator::staticClass   bsistatetagginggeneratorreflection.cpp:116
namespace f4m_1418bc700 {
extern unsigned char BSiStateTaggingGeneratorClass_f[];

void* BSiStateTaggingGenerator_staticClass()
{
    return BSiStateTaggingGeneratorClass_f;
}
}   // namespace f4m_1418bc700

// @f4 0x1418bc700
// BSiStateTaggingStateListener::staticClass   bsistatetagginggeneratorreflection.cpp:186
namespace f4m_1418bc710 {
extern unsigned char BSiStateTaggingStateListenerClass_f[];

void* BSiStateTaggingStateListener_staticClass()
{
    return BSiStateTaggingStateListenerClass_f;
}
}   // namespace f4m_1418bc710

// @f4 0x1418bc710
// finishLoadedObjectBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:123
namespace f4m_1418bc720 {
void BSiStateTaggingGenerator_ctor(void* object);

void finishLoadedObjectBSiStateTaggingGenerator_f(void* object)
{
    if (object != 0)
        BSiStateTaggingGenerator_ctor(object);
}
}   // namespace f4m_1418bc720

// @f4 0x1418bc730
// cleanupLoadedObjectBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:129
namespace f4m_1418bc740 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjectBSiStateTaggingGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418bc740

// @f4 0x1418bc740
// getVtableBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:133
namespace f4m_1418bc750 {
struct BSiStateTaggingGenerator
{
    uint8_t storage[0xa0];
};

void BSiStateTaggingGenerator_ctor(BSiStateTaggingGenerator*, int);

void* getVtableBSiStateTaggingGenerator_f()
{
    BSiStateTaggingGenerator u;
    BSiStateTaggingGenerator_ctor(&u, 0);
    return *(void**)&u;
}
}   // namespace f4m_1418bc750

// @f4 0x1418bc770
// finishLoadedObjectBSiStateTaggingStateListener   bsistatetagginggeneratorreflection.cpp:193
namespace f4m_1418bc780 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSiStateTaggingStateListener_ctor(void* apThis);

void finishLoadedObjectBSiStateTaggingStateListener_f(void* apThis)
{
	if (apThis)
		BSiStateTaggingStateListener_ctor(apThis);
}
}   // namespace f4m_1418bc780

// @f4 0x1418bc790
// cleanupLoadedObjectBSiStateTaggingStateListener   bsistatetagginggeneratorreflection.cpp:199
namespace f4m_1418bc7a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSiStateTaggingStateListener_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418bc7a0

// @f4 0x1418bc7a0
// getVtableBSiStateTaggingStateListener   bsistatetagginggeneratorreflection.cpp:203
namespace f4m_1418bc7b0 {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class BSiStateTaggingStateListener
{
public:
    BSiStateTaggingStateListener(hkFinishLoadedObjectFlag flag);

    virtual const void* getClassType() const;

    void* m_pListener;   // 0x08
    void* m_pUserData;   // 0x10
};

// src: PC_PDB_2019 0x1418bc7b0
const void* getVtableBSiStateTaggingStateListener()
{
    BSiStateTaggingStateListener object(hkFinishLoadedObjectFlag(false));
    return *(void* const*)&object;
}
}   // namespace f4m_1418bc7b0

// @f4 0x142ae2760
// `dynamic initializer for 'BSiStateTaggingGeneratorClass''   bsistatetagginggeneratorreflection.cpp:113
namespace f4m_142ae2770 {
extern unsigned char BSiStateTaggingGeneratorClass_Members[];
extern unsigned char BSiStateTaggingGenerator_Default[];
extern unsigned char BSiStateTaggingGeneratorClass_f[];
extern unsigned char hkbGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSiStateTaggingGeneratorClass()
{
    hkClass_ctor(BSiStateTaggingGeneratorClass_f, "BSiStateTaggingGenerator", hkbGeneratorClass, 160, 0, 0, 0, 0, BSiStateTaggingGeneratorClass_Members, 3, BSiStateTaggingGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142ae2770

// @f4 0x142ae27d0
// `dynamic initializer for 'BSiStateTaggingGeneratorTypeInfo''   bsistatetagginggeneratorreflection.cpp:155
namespace f4m_142ae27e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtableBSiStateTaggingGenerator_f();
void finishLoadedObjectBSiStateTaggingGenerator_f();
void cleanupLoadedObjectBSiStateTaggingGenerator_f();

extern uint64_t DAT_145b07678;
extern const char* BSiStateTaggingGeneratorTypeInfo_f;
extern const char* DAT_145b07658;
extern void (*DAT_145b07660)();
extern void (*DAT_145b07668)();
extern void* DAT_145b07670;

void init_BSiStateTaggingGeneratorTypeInfo()
{
    void* parent = getVtableBSiStateTaggingGenerator_f();
    DAT_145b07678 = 0xa0;
    BSiStateTaggingGeneratorTypeInfo_f = "BSiStateTaggingGenerator";
    DAT_145b07658 = "!BSiStateTaggingGenerator";
    DAT_145b07660 = finishLoadedObjectBSiStateTaggingGenerator_f;
    DAT_145b07668 = cleanupLoadedObjectBSiStateTaggingGenerator_f;
    DAT_145b07670 = parent;
}
}   // namespace f4m_142ae27e0

// @f4 0x142ae2830
// `dynamic initializer for 'BSiStateTaggingStateListenerClass''   bsistatetagginggeneratorreflection.cpp:183
namespace f4m_142ae2840 {
extern unsigned char BSiStateTaggingStateListener_Members[];
extern unsigned char BSiStateTaggingStateListenerClass_f[];
extern unsigned char hkbStateListenerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSiStateTaggingStateListenerClass()
{
    hkClass_ctor(BSiStateTaggingStateListenerClass_f, "BSiStateTaggingStateListener", hkbStateListenerClass, 24, 0, 0, 0, 0, BSiStateTaggingStateListener_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae2840

// @f4 0x142ae28a0
// `dynamic initializer for 'BSiStateTaggingStateListenerTypeInfo''   bsistatetagginggeneratorreflection.cpp:225
namespace f4m_142ae28b0 {
extern const char* BSiStateTaggingStateListenerTypeInfo_f;
extern const char* DAT_145b076d8;
extern void* DAT_145b076e0;
extern void* DAT_145b076e8;
extern void* DAT_145b076f0;
extern unsigned __int64 DAT_145b076f8;
void* getVtableBSiStateTaggingStateListener_f();
void finishLoadedObjectBSiStateTaggingStateListener_f(void* apObject);
void cleanupLoadedObjectBSiStateTaggingStateListener_f(void* apObject);

void init_BSiStateTaggingStateListenerTypeInfo()
{
	void* pType = getVtableBSiStateTaggingStateListener_f();
	BSiStateTaggingStateListenerTypeInfo_f = "BSiStateTaggingStateListener";
	DAT_145b076d8 = "!BSiStateTaggingStateListener";
	DAT_145b076e0 = finishLoadedObjectBSiStateTaggingStateListener_f;
	DAT_145b076e8 = cleanupLoadedObjectBSiStateTaggingStateListener_f;
	DAT_145b076f0 = pType;
	DAT_145b076f8 = 0x18;
}
}   // namespace f4m_142ae28b0
