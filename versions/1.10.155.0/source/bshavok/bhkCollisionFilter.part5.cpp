#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x141d8b9b0
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:173
namespace f4m_141d8b9c0 {
struct Head_141d8b9c0 {
    char bytes[0x18];
};

struct Interface_141d8b9c0 {
    void* vtable;
};

struct Instance_141d8b9c0 : public Head_141d8b9c0, public Interface_141d8b9c0 {
};

extern Instance_141d8b9c0* DAT_1458e0ad8;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141d8b9c0* BSTSingletonSDM_ctor(Interface_141d8b9c0* object)
{
    DAT_1458e0ad8 = static_cast<Instance_141d8b9c0*>(object);
    return object;
}
}   // namespace f4m_141d8b9c0

// @f4 0x141d8b9e0
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisio   bstsingleton.h:85
namespace f4m_141d8b9f0 {
// The live instance pointer this registrar updates.  src: reasoned name
extern "C" void* DAT_1458e0ad8;

// Registers the instance behind the given subobject and returns it.
// src: reasoned name
void* BSTSingletonSDMBase_ctor(void* object)
{
    DAT_1458e0ad8 = object != NULL ? (void*)((char*)object - 0x18) : NULL;
    return object;
}
}   // namespace f4m_141d8b9f0

// @f4 0x141d8ba10
// BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>::BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>   bstsingleton.h:209
namespace f4m_141d8ba20 {
// Returns its argument unchanged.
void* BSTSingletonSDMOpStaticBuffer_ctor(void* object)
{
    return object;
}
}   // namespace f4m_141d8ba20

// @f4 0x141d8ba20
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_141d8ba30 {
extern void* DAT_1458e0ad8;

void BSTSingletonSDM_dtor()
{
    DAT_1458e0ad8 = 0;
}
}   // namespace f4m_141d8ba30

// @f4 0x141d8ba30
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::~BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisi   bstsingleton.h:92
namespace f4m_141d8ba40 {
extern void* DAT_1458e0ad8;

void BSTSingletonSDMBase_dtor()
{
    DAT_1458e0ad8 = 0;
}
}   // namespace f4m_141d8ba40

// @f4 0x141d8ba40
// BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>::~BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>   bstsingleton.h:210
namespace f4m_141d8ba50 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_141d8ba50
