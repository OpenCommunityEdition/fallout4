#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea1b0
// finishLoadedObjecthkcdSimdTreeNode   internalhkcdsimdtreereflection.cpp:98
namespace f4m_141dea1c0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdSimdTreeNode_f() {
}
}   // namespace f4m_141dea1c0

// @f4 0x141dea1c0
// cleanupLoadedObjecthkcdSimdTreeNode   internalhkcdsimdtreereflection.cpp:104
namespace f4m_141dea1d0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdSimdTreeNode_f() {
}
}   // namespace f4m_141dea1d0

// @f4 0x141dea1d0
// finishLoadedObjecthkcdSimdTree   internalhkcdsimdtreereflection.cpp:152
namespace f4m_141dea1e0 {
void hkcdSimdTree_ctor(void* object);

void finishLoadedObjecthkcdSimdTree_f(void* object)
{
    if (object != 0)
        hkcdSimdTree_ctor(object);
}
}   // namespace f4m_141dea1e0

// @f4 0x141dea1f0
// cleanupLoadedObjecthkcdSimdTree   internalhkcdsimdtreereflection.cpp:158
namespace f4m_141dea200 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdSimdTree_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dea200

// @f4 0x141dea200
// getVtablehkcdSimdTree   internalhkcdsimdtreereflection.cpp:162
namespace f4m_141dea210 {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdSimdTree {
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea210
void* getVtablehkcdSimdTree()
{
    hkcdSimdTree obj(hkFinishLoadedObjectFlag(0));
    return obj.m_vtable;
}
}   // namespace f4m_141dea210

// @f4 0x142b02160
// `dynamic initializer for 'hkcdSimdTreeClass''   internalhkcdsimdtreereflection.cpp:142
namespace f4m_142b02170 {
extern unsigned char hkcdSimdTreeClass_Members[];
extern unsigned char hkcdSimdTreeClass_f[];
extern unsigned char hkBaseObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdSimdTreeClass()
{
    hkClass_ctor(hkcdSimdTreeClass_f, "hkcdSimdTree", hkBaseObjectClass_f, 24, 0, 0, 0, 0, hkcdSimdTreeClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b02170

// @f4 0x142b021d0
// `dynamic initializer for 'hkcdSimdTreeNodeClass''   internalhkcdsimdtreereflection.cpp:88
namespace f4m_142b021e0 {
extern unsigned char hkcdSimdTreeNodeEnums[];
extern unsigned char hkcdSimdTree_NodeClass_Members[];
extern unsigned char hkcdSimdTreeNodeClass_f[];
extern unsigned char hkcdFourAabbClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdSimdTreeNodeClass()
{
    hkClass_ctor(hkcdSimdTreeNodeClass_f, "hkcdSimdTreeNode", hkcdFourAabbClass, 112, 0, 0, hkcdSimdTreeNodeEnums, 1, hkcdSimdTree_NodeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b021e0

// @f4 0x142b02240
// `dynamic initializer for 'hkcdSimdTreeTypeInfo''   internalhkcdsimdtreereflection.cpp:184
namespace f4m_142b02250 {
extern const char* hkcdSimdTreeTypeInfo_f;
extern const char* DAT_14656b1c8;
extern void* DAT_14656b1d0;
extern void* DAT_14656b1d8;
extern void* DAT_14656b1e0;
extern unsigned __int64 DAT_14656b1e8;
void* getVtablehkcdSimdTree_f();
void finishLoadedObjecthkcdSimdTree_f(void* apObject);
void cleanupLoadedObjecthkcdSimdTree_f(void* apObject);

void init_hkcdSimdTreeTypeInfo()
{
	void* pType = getVtablehkcdSimdTree_f();
	hkcdSimdTreeTypeInfo_f = "hkcdSimdTree";
	DAT_14656b1c8 = "!hkcdSimdTree";
	DAT_14656b1d0 = finishLoadedObjecthkcdSimdTree_f;
	DAT_14656b1d8 = cleanupLoadedObjecthkcdSimdTree_f;
	DAT_14656b1e0 = pType;
	DAT_14656b1e8 = 0x18;
}
}   // namespace f4m_142b02250
