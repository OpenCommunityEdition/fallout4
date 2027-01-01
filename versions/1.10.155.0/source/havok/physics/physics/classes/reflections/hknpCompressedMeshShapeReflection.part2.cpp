#include "f4_common.h"


// @f4 0x141e04060
// finishLoadedObjecthknpCompressedMeshShape   hknpcompressedmeshshapereflection.cpp:75
namespace f4m_141e04070 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpCompressedMeshShape_ctor(void* apThis);

void finishLoadedObjecthknpCompressedMeshShape_f(void* apThis)
{
	if (apThis)
		hknpCompressedMeshShape_ctor(apThis);
}
}   // namespace f4m_141e04070

// @f4 0x141e04080
// cleanupLoadedObjecthknpCompressedMeshShape   hknpcompressedmeshshapereflection.cpp:81
namespace f4m_141e04090 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04090

// @f4 0x141e04090
// getVtablehknpCompressedMeshShape   hknpcompressedmeshshapereflection.cpp:85
namespace f4m_141e040a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void hknpCompressedMeshShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpCompressedMeshShape_f()
{
    Result result;
    hknpCompressedMeshShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e040a0

// @f4 0x142b0fb00
// `dynamic initializer for 'hknpCompressedMeshShapeClass''   hknpcompressedmeshshapereflection.cpp:65
namespace f4m_142b0fb10 {
extern unsigned char hknpCompressedMeshShape_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpCompressedMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpCompressedMeshShapeClass()
{
    hkClass_ctor(hknpCompressedMeshShapeClass_f, "hknpCompressedMeshShape", hknpCompositeShapeClass, 160, 0, 0, 0, 0, hknpCompressedMeshShape_Members, 5, 0, 0, 0, 5);
}
}   // namespace f4m_142b0fb10

// @f4 0x142b0fb70
// `dynamic initializer for 'hknpCompressedMeshShapeTypeInfo''   hknpcompressedmeshshapereflection.cpp:107
namespace f4m_142b0fb80 {
void finishLoadedObjecthknpCompressedMeshShape_f(void* object);
void cleanupLoadedObjecthknpCompressedMeshShape_f(void* object);
void* getVtablehknpCompressedMeshShape_f();

struct TypeInfo_142b0fb80
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0fb80 hknpCompressedMeshShapeTypeInfo_f;

// Registers the Havok type info for hknpCompressedMeshShape (src: STRING "hknpCompressedMeshShape").
void init_hknpCompressedMeshShapeTypeInfo()
{
    void* classInfo = getVtablehknpCompressedMeshShape_f();
    hknpCompressedMeshShapeTypeInfo_f.name = "hknpCompressedMeshShape";
    hknpCompressedMeshShapeTypeInfo_f.scopedName = "!hknpCompressedMeshShape";
    hknpCompressedMeshShapeTypeInfo_f.finishLoaded = finishLoadedObjecthknpCompressedMeshShape_f;
    hknpCompressedMeshShapeTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthknpCompressedMeshShape_f;
    hknpCompressedMeshShapeTypeInfo_f.classInfo = classInfo;
    hknpCompressedMeshShapeTypeInfo_f.size = 0xa0;
}
}   // namespace f4m_142b0fb80
