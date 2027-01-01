#include "f4_common.h"


// @f4 0x141df3dd0
// hkbnpRagdollInterface::staticClass   hkbnpragdollinterfacereflection.cpp:69
namespace f4m_141df3de0 {
extern char hkbnpRagdollInterfaceClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hkbnpRagdollInterface_staticClass() const;
};

const void* BGSProcedureRangeExecState::hkbnpRagdollInterface_staticClass() const
{
    return &hkbnpRagdollInterfaceClass_f;
}
}   // namespace f4m_141df3de0

// @f4 0x141df3de0
// finishLoadedObjecthkbnpRagdollInterface   hkbnpragdollinterfacereflection.cpp:76
namespace f4m_141df3df0 {
void hkbnpRagdollInterface_ctor(void* object);

// Hands the object to hkbnpRagdollInterface_ctor unless it is null.
void finishLoadedObjecthkbnpRagdollInterface_f(void* object)
{
    if (object) {
        hkbnpRagdollInterface_ctor(object);
    }
}
}   // namespace f4m_141df3df0

// @f4 0x141df3e00
// cleanupLoadedObjecthkbnpRagdollInterface   hkbnpragdollinterfacereflection.cpp:82
namespace f4m_141df3e10 {
struct Object_141df3e10
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkbnpRagdollInterface_f();
};

// Calls virtual function 0 with 0.
void Object_141df3e10::cleanupLoadedObjecthkbnpRagdollInterface_f()
{
    Call(0);
}
}   // namespace f4m_141df3e10

// @f4 0x141df3e10
// getVtablehkbnpRagdollInterface   hkbnpragdollinterfacereflection.cpp:86
namespace f4m_141df3e20 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void hkbnpRagdollInterface_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkbnpRagdollInterface_f()
{
    Result result;
    hkbnpRagdollInterface_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df3e20

// @f4 0x142b0a570
// `dynamic initializer for 'hkbnpRagdollInterfaceClass''   hkbnpragdollinterfacereflection.cpp:66
namespace f4m_142b0a580 {
extern unsigned char hkbnpRagdollInterface_Members[];
extern unsigned char hkbRagdollInterfaceClass[];
extern unsigned char hkbnpRagdollInterfaceClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbnpRagdollInterfaceClass()
{
    hkClass_ctor(hkbnpRagdollInterfaceClass_f, "hkbnpRagdollInterface", hkbRagdollInterfaceClass, 96, 0, 0, 0, 0, hkbnpRagdollInterface_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a580

// @f4 0x142b0a5e0
// `dynamic initializer for 'hkbnpRagdollInterfaceTypeInfo''   hkbnpragdollinterfacereflection.cpp:108
namespace f4m_142b0a5f0 {
// Registration record for the hkbnpRagdollInterface type. Returns the instance
// obtained from the engine so the caller can use the same pointer.
extern "C" {
    extern const char* hkbnpRagdollInterfaceTypeInfo_f;
    extern const char* DAT_146570698;
    extern void*       DAT_1465706a0;
    extern void*       DAT_1465706a8;
    extern void*       DAT_1465706b0;
    extern uint64_t    DAT_1465706b8;

    void* getVtablehkbnpRagdollInterface_f();
    void  finishLoadedObjecthkbnpRagdollInterface_f();
    void  cleanupLoadedObjecthkbnpRagdollInterface_f();
}

void* init_hkbnpRagdollInterfaceTypeInfo()
{
    void* instance = getVtablehkbnpRagdollInterface_f();
    DAT_1465706b8 = 0x60;
    hkbnpRagdollInterfaceTypeInfo_f = "hkbnpRagdollInterface";
    DAT_1465706b0 = instance;
    DAT_146570698 = "!hkbnpRagdollInterface";
    DAT_1465706a0 = (void*)&finishLoadedObjecthkbnpRagdollInterface_f;
    DAT_1465706a8 = (void*)&cleanupLoadedObjecthkbnpRagdollInterface_f;
    return instance;
}
}   // namespace f4m_142b0a5f0
