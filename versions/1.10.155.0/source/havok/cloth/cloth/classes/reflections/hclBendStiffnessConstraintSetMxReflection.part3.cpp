#include "f4_common.h"


// @f4 0x141df50e0
// cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch   hclbendstiffnessconstraintsetmxreflection.cpp:81
namespace f4m_141df50f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141df50f0

// @f4 0x141df50f0
// cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle   hclbendstiffnessconstraintsetmxreflection.cpp:139
namespace f4m_141df5100 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141df5100

// @f4 0x141df5140
// cleanupLoadedObjecthclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmxreflection.cpp:195
namespace f4m_141df5150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5150

// @f4 0x141df51e0
// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmx.h:126
namespace f4m_141df51f0 {
// The default constructor of hclBendStiffnessConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df51f0 {
    NameString_141df51f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df51f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx();
    virtual ~hclBendStiffnessConstraintSetMx();
};

hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx()
{
    type = 16;
}
}   // namespace f4m_141df51f0

// @f4 0x141df53f0
// hclBendStiffnessConstraintSetMx::`scalar deleting destructor'
namespace f4m_141df5400 {
void hclBendStiffnessConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBendStiffnessConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBendStiffnessConstraintSetMx(void* object, uint32_t flags) {
    hclBendStiffnessConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df5400

// @f4 0x142b0afe0
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxBatchClass''   hclbendstiffnessconstraintsetmxreflection.cpp:71
namespace f4m_142b0aff0 {
extern unsigned char hclBendStiffnessConstraintSetMx_BatchClass_Members[];
extern unsigned char hclBendStiffnessConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxBatchClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxBatchClass_f, "hclBendStiffnessConstraintSetMxBatch", 0, 768, 0, 0, 0, 0, hclBendStiffnessConstraintSetMx_BatchClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0aff0

// @f4 0x142b0b040
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxClass''   hclbendstiffnessconstraintsetmxreflection.cpp:179
namespace f4m_142b0b050 {
extern unsigned char hclBendStiffnessConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBendStiffnessConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxClass_f, "hclBendStiffnessConstraintSetMx", hclConstraintSetClass, 72, 0, 0, 0, 0, hclBendStiffnessConstraintSetMxClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b050

// @f4 0x142b0b0b0
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxSingleClass''   hclbendstiffnessconstraintsetmxreflection.cpp:129
namespace f4m_142b0b0c0 {
extern unsigned char hclBendStiffnessConstraintSetMx_SingleClass_Members[];
extern unsigned char hclBendStiffnessConstraintSetMxSingleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxSingleClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxSingleClass_f, "hclBendStiffnessConstraintSetMxSingle", 0, 48, 0, 0, 0, 0, hclBendStiffnessConstraintSetMx_SingleClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b0c0

// @f4 0x142b0b110
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxTypeInfo''   hclbendstiffnessconstraintsetmxreflection.cpp:221
namespace f4m_142b0b120 {
extern const void* hclBendStiffnessConstraintSetMxTypeInfo_f;
extern const void* DAT_146570e68;
extern void (*DAT_146570e70)();
extern void (*DAT_146570e78)();
extern void* DAT_146570e80;
extern unsigned __int64 DAT_146570e88;
extern char DAT_142e85680[];
extern char DAT_142e856a0[];
void* getVtablehclBendStiffnessConstraintSetMx();
void finishLoadedObjecthclBendStiffnessConstraintSetMx();
void cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f();

void init_hclBendStiffnessConstraintSetMxTypeInfo()
{
	void* pResult = getVtablehclBendStiffnessConstraintSetMx();
	hclBendStiffnessConstraintSetMxTypeInfo_f = DAT_142e85680;
	DAT_146570e68 = DAT_142e856a0;
	DAT_146570e70 = finishLoadedObjecthclBendStiffnessConstraintSetMx;
	DAT_146570e78 = cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f;
	DAT_146570e80 = pResult;
	DAT_146570e88 = 0x48;
}
}   // namespace f4m_142b0b120
