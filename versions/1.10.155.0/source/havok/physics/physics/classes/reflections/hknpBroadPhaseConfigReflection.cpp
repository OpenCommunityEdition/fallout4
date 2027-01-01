#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141dfffb0
// cleanupLoadedObjecthknpBroadPhaseConfigLayer   hknpbroadphaseconfigreflection.cpp:68
namespace f4m_141dfffc0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpBroadPhaseConfigLayer_f()
{
}
}   // namespace f4m_141dfffc0

// @f4 0x141dfffc0
// finishLoadedObjecthknpDefaultBroadPhaseConfig   hknpbroadphaseconfigreflection.cpp:143
namespace f4m_141dfffd0 {
void hknpDefaultBroadPhaseConfig_ctor(void* object);

// Hands the object to hknpDefaultBroadPhaseConfig_ctor unless it is null.
void finishLoadedObjecthknpDefaultBroadPhaseConfig_f(void* object)
{
    if (object) {
        hknpDefaultBroadPhaseConfig_ctor(object);
    }
}
}   // namespace f4m_141dfffd0

// @f4 0x141dfffe0
// cleanupLoadedObjecthknpDefaultBroadPhaseConfig   hknpbroadphaseconfigreflection.cpp:149
namespace f4m_141dffff0 {
struct Object_141dffff0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpDefaultBroadPhaseConfig_f();
};

// Calls virtual function 0 with 0.
void Object_141dffff0::cleanupLoadedObjecthknpDefaultBroadPhaseConfig_f()
{
    Call(0);
}
}   // namespace f4m_141dffff0

// @f4 0x141dffff0
// getVtablehknpDefaultBroadPhaseConfig   hknpbroadphaseconfigreflection.cpp:153
namespace f4m_141e00000 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpDefaultBroadPhaseConfig_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpDefaultBroadPhaseConfig_f()
{
    Result result;
    hknpDefaultBroadPhaseConfig_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e00000

// @f4 0x142b0db60
// `dynamic initializer for 'hknpBroadPhaseConfigClass''   hknpbroadphaseconfigreflection.cpp:102
namespace f4m_142b0db70 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpBroadPhaseConfigClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigClass()
{
    hkClass_ctor(hknpBroadPhaseConfigClass_f, "hknpBroadPhaseConfig", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0db70

// @f4 0x142b0dbc0
// `dynamic initializer for 'hknpBroadPhaseConfigLayerClass''   hknpbroadphaseconfigreflection.cpp:58
namespace f4m_142b0dbd0 {
extern const char hknpBroadPhaseConfig_LayerClass_Members[];
extern unsigned char hknpBroadPhaseConfigLayerClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigLayerClass()
{
    hkClass_ctor(hknpBroadPhaseConfigLayerClass_f, "hknpBroadPhaseConfigLayer", 0, 8, 0, 0, 0, 0, hknpBroadPhaseConfig_LayerClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dbd0

// @f4 0x142b0dc20
// `dynamic initializer for 'hknpDefaultBroadPhaseConfigClass''   hknpbroadphaseconfigreflection.cpp:133
namespace f4m_142b0dc30 {
extern unsigned char hknpDefaultBroadPhaseConfig_Members[];
extern unsigned char hknpDefaultBroadPhaseConfigClass_f[];
extern unsigned char hknpBroadPhaseConfigClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultBroadPhaseConfigClass()
{
    hkClass_ctor(hknpDefaultBroadPhaseConfigClass_f, "hknpDefaultBroadPhaseConfig", hknpBroadPhaseConfigClass_f, 48, 0, 0, 0, 0, hknpDefaultBroadPhaseConfig_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dc30

// @f4 0x142b0dc90
// `dynamic initializer for 'hknpDefaultBroadPhaseConfigTypeInfo''   hknpbroadphaseconfigreflection.cpp:175
namespace f4m_142b0dca0 {
extern const char* hknpDefaultBroadPhaseConfigTypeInfo_f;
extern const char* DAT_146572a78;
extern void* DAT_146572a80;
extern void* DAT_146572a88;
extern void* DAT_146572a90;
extern unsigned __int64 DAT_146572a98;
void* getVtablehknpDefaultBroadPhaseConfig_f();
void finishLoadedObjecthknpDefaultBroadPhaseConfig_f(void* apObject);
void cleanupLoadedObjecthknpDefaultBroadPhaseConfig_f(void* apObject);

void init_hknpDefaultBroadPhaseConfigTypeInfo()
{
	void* pType = getVtablehknpDefaultBroadPhaseConfig_f();
	hknpDefaultBroadPhaseConfigTypeInfo_f = "hknpDefaultBroadPhaseConfig";
	DAT_146572a78 = "!hknpDefaultBroadPhaseConfig";
	DAT_146572a80 = finishLoadedObjecthknpDefaultBroadPhaseConfig_f;
	DAT_146572a88 = cleanupLoadedObjecthknpDefaultBroadPhaseConfig_f;
	DAT_146572a90 = pType;
	DAT_146572a98 = 0x30;
}
}   // namespace f4m_142b0dca0
