#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e039c0
// hknpBodyReference::staticClass   hknpbodyidreflection.cpp:63
namespace f4m_141e039d0 {
extern char hknpBodyReferenceClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpBodyReference_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpBodyReference_staticClass() const
{
    return &hknpBodyReferenceClass_f;
}
}   // namespace f4m_141e039d0

// @f4 0x141e039d0
// finishLoadedObjecthknpBodyReference   hknpbodyidreflection.cpp:70
namespace f4m_141e039e0 {
extern void* DAT_142e8ea30[]; // ??_7hknpBodyReference@@6B@

// src: RTTI (hknpBodyReference, finished in place after loading: only the vtable is set)
struct hknpBodyReference_141e039e0
{
    void** vtable;
};

void finishLoadedObjecthknpBodyReference_f(hknpBodyReference_141e039e0* object)
{
    if (object)
        object->vtable = DAT_142e8ea30;
}
}   // namespace f4m_141e039e0

// @f4 0x141e039f0
// cleanupLoadedObjecthknpBodyReference   hknpbodyidreflection.cpp:76
namespace f4m_141e03a00 {
struct Object_141e03a00
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpBodyReference_f();
};

// Calls virtual function 0 with 0.
void Object_141e03a00::cleanupLoadedObjecthknpBodyReference_f()
{
    Call(0);
}
}   // namespace f4m_141e03a00

// @f4 0x141e03a00
// getVtablehknpBodyReference   hknpbodyidreflection.cpp:80
namespace f4m_141e03a10 {
// src: reasoned name

extern unsigned char DAT_142e8ea30[];

void* getVtablehknpBodyReference_f()
{
    return DAT_142e8ea30;
}
}   // namespace f4m_141e03a10

// @f4 0x141e03a10
// hknpBodyId::hknpBodyId   hknpbodyid.h:31
namespace f4m_141e03a20 {
void* hknpBodyId_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141e03a20

// @f4 0x141e03a20
// hknpBodyReference::hknpBodyReference   hknpbodyid.h:60
namespace f4m_141e03a30 {
struct DispatchObject141e03a30 { const void* dispatch; };
extern const char DAT_142e8ea30[];

DispatchObject141e03a30* hknpBodyReference_ctor(DispatchObject141e03a30* self)
{
    self->dispatch = DAT_142e8ea30;
    return self;
}
}   // namespace f4m_141e03a30

// @f4 0x142b0f750
// `dynamic initializer for 'hknpBodyReferenceClass''   hknpbodyidreflection.cpp:60
namespace f4m_142b0f760 {
struct hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hknpBodyReferenceClass_f;
extern hkClass hkReferencedObjectClass_f;
extern hkClassMember hknpBodyReferenceClass_Members;

// Static initializer of the hknpBodyReference reflection class (one declared member, 0x18 bytes).
void init_hknpBodyReferenceClass()
{
    hknpBodyReferenceClass_f.hkClass_ctor("hknpBodyReference", &hkReferencedObjectClass_f, 0x18, 0, 0, 0, 0, &hknpBodyReferenceClass_Members, 1, 0, 0, 0,
                                0);
}
}   // namespace f4m_142b0f760

// @f4 0x142b0f7c0
// `dynamic initializer for 'hknpBodyReferenceTypeInfo''   hknpbodyidreflection.cpp:102
namespace f4m_142b0f7d0 {
extern const char* hknpBodyReferenceTypeInfo_f;
extern const char* DAT_146573d08;
extern void* DAT_146573d10;
extern void* DAT_146573d18;
extern void* DAT_146573d20;
extern unsigned __int64 DAT_146573d28;
void* getVtablehknpBodyReference_f();
void finishLoadedObjecthknpBodyReference_f(void* apObject);
void cleanupLoadedObjecthknpBodyReference_f(void* apObject);

void init_hknpBodyReferenceTypeInfo()
{
	void* pType = getVtablehknpBodyReference_f();
	hknpBodyReferenceTypeInfo_f = "hknpBodyReference";
	DAT_146573d08 = "!hknpBodyReference";
	DAT_146573d10 = finishLoadedObjecthknpBodyReference_f;
	DAT_146573d18 = cleanupLoadedObjecthknpBodyReference_f;
	DAT_146573d20 = pType;
	DAT_146573d28 = 0x18;
}
}   // namespace f4m_142b0f7d0
