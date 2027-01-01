#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4390
// hclBendLinkConstraintSet::staticClass   hclbendlinkconstraintsetreflection.cpp:113
namespace f4m_141df43a0 {
extern char hclBendLinkConstraintSetClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclBendLinkConstraintSet_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclBendLinkConstraintSet_staticClass() const
{
    return &hclBendLinkConstraintSetClass_f;
}
}   // namespace f4m_141df43a0

// @f4 0x141df43a0
// hclBendLinkConstraintSet::Link::staticClass   hclbendlinkconstraintsetreflection.cpp:65
namespace f4m_141df43b0 {
extern char hclBendLinkConstraintSetLinkClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclBendLinkConstraintSet_Link_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclBendLinkConstraintSet_Link_staticClass() const
{
    return &hclBendLinkConstraintSetLinkClass_f;
}
}   // namespace f4m_141df43b0

// @f4 0x141df43b0
// cleanupLoadedObjecthclBendLinkConstraintSetLink   hclbendlinkconstraintsetreflection.cpp:72
namespace f4m_141df43c0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetLink_f()
{
}
}   // namespace f4m_141df43c0

// @f4 0x141df4400
// cleanupLoadedObjecthclBendLinkConstraintSet   hclbendlinkconstraintsetreflection.cpp:126
namespace f4m_141df4410 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendLinkConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df4410

// @f4 0x141df4470
// hclBendLinkConstraintSet::hclBendLinkConstraintSet   hclbendlinkconstraintset.h:96
namespace f4m_141df4480 {
// The default constructor of hclBendLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (3).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4480 {
    NameString_141df4480() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4480   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet();
    virtual ~hclBendLinkConstraintSet();
};

hclBendLinkConstraintSet::hclBendLinkConstraintSet()
{
    type = 3;
}
}   // namespace f4m_141df4480

// @f4 0x142b0abe0
// `dynamic initializer for 'hclBendLinkConstraintSetClass''   hclbendlinkconstraintsetreflection.cpp:110
namespace f4m_142b0abf0 {
extern unsigned char hclBendLinkConstraintSetClass_Members[];
extern unsigned char hclBendLinkConstraintSetClass_f[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetClass()
{
    hkClass_ctor(hclBendLinkConstraintSetClass_f, "hclBendLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclBendLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0abf0

// @f4 0x142b0ac50
// `dynamic initializer for 'hclBendLinkConstraintSetLinkClass''   hclbendlinkconstraintsetreflection.cpp:62
namespace f4m_142b0ac60 {
extern unsigned char hclBendLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclBendLinkConstraintSetLinkClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclBendLinkConstraintSetLinkClass_f, "hclBendLinkConstraintSetLink", 0, 20, 0, 0, 0, 0, hclBendLinkConstraintSet_LinkClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ac60

// @f4 0x142b0acb0
// `dynamic initializer for 'hclBendLinkConstraintSetTypeInfo''   hclbendlinkconstraintsetreflection.cpp:152
namespace f4m_142b0acc0 {
void finishLoadedObjecthclBendLinkConstraintSet(void* object, int finishing);
void cleanupLoadedObjecthclBendLinkConstraintSet_f(void* object);
const void* getVtablehclBendLinkConstraintSet();

extern const char* hclBendLinkConstraintSetTypeInfo_f;
extern const char* DAT_146570b58;
extern void (*DAT_146570b60)(void*, int);
extern void (*DAT_146570b68)(void*);
extern const void* DAT_146570b70;
extern size_t DAT_146570b78;

void init_hclBendLinkConstraintSetTypeInfo()
{
    const void* vtable = getVtablehclBendLinkConstraintSet();
    hclBendLinkConstraintSetTypeInfo_f = "hclBendLinkConstraintSet";
    DAT_146570b58 = "!hclBendLinkConstraintSet";
    DAT_146570b60 = finishLoadedObjecthclBendLinkConstraintSet;
    DAT_146570b68 = cleanupLoadedObjecthclBendLinkConstraintSet_f;
    DAT_146570b70 = vtable;
    DAT_146570b78 = 48;
}
}   // namespace f4m_142b0acc0
