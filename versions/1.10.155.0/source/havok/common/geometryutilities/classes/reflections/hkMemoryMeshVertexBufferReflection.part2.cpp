#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0a20
// finishLoadedObjecthkMemoryMeshVertexBuffer   hkmemorymeshvertexbufferreflection.cpp:77
namespace f4m_141df0a30 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryMeshVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMemoryMeshVertexBuffer_f(void* apThis)
{
	if (apThis)
		hkMemoryMeshVertexBuffer_ctor(apThis);
}
}   // namespace f4m_141df0a30

// @f4 0x141df0a40
// cleanupLoadedObjecthkMemoryMeshVertexBuffer   hkmemorymeshvertexbufferreflection.cpp:83
namespace f4m_141df0a50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshVertexBuffer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0a50

// @f4 0x141df0a50
// getVtablehkMemoryMeshVertexBuffer   hkmemorymeshvertexbufferreflection.cpp:87
namespace f4m_141df0a60 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1b8];
};

void hkMemoryMeshVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMemoryMeshVertexBuffer_f()
{
    Result result;
    hkMemoryMeshVertexBuffer_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0a60

// @f4 0x142b062e0
// `dynamic initializer for 'hkMemoryMeshVertexBufferClass''   hkmemorymeshvertexbufferreflection.cpp:67
namespace f4m_142b062f0 {
extern unsigned char hkMemoryMeshVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMemoryMeshVertexBufferClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshVertexBufferClass()
{
    hkClass_ctor(hkMemoryMeshVertexBufferClass_f, "hkMemoryMeshVertexBuffer", hkMeshVertexBufferClass, 440, 0, 0, 0, 0, hkMemoryMeshVertexBuffer_Members, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b062f0

// @f4 0x142b06350
// `dynamic initializer for 'hkMemoryMeshVertexBufferTypeInfo''   hkmemorymeshvertexbufferreflection.cpp:109
namespace f4m_142b06360 {
extern const char* hkMemoryMeshVertexBufferTypeInfo_f;
extern const char* DAT_14656db58;
extern void* DAT_14656db60;
extern void* DAT_14656db68;
extern void* DAT_14656db70;
extern unsigned __int64 DAT_14656db78;
void* getVtablehkMemoryMeshVertexBuffer_f();
void finishLoadedObjecthkMemoryMeshVertexBuffer_f(void* apObject);
void cleanupLoadedObjecthkMemoryMeshVertexBuffer_f(void* apObject);

void init_hkMemoryMeshVertexBufferTypeInfo()
{
	void* pType = getVtablehkMemoryMeshVertexBuffer_f();
	hkMemoryMeshVertexBufferTypeInfo_f = "hkMemoryMeshVertexBuffer";
	DAT_14656db58 = "!hkMemoryMeshVertexBuffer";
	DAT_14656db60 = finishLoadedObjecthkMemoryMeshVertexBuffer_f;
	DAT_14656db68 = cleanupLoadedObjecthkMemoryMeshVertexBuffer_f;
	DAT_14656db70 = pType;
	DAT_14656db78 = 0x1b8;
}
}   // namespace f4m_142b06360
