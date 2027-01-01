#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1401e51b0
// ScreenSplatter::Shutdown   screensplatter.cpp:280
namespace f4m_1401e51c0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

struct NiNode : NiRefObject {
    void DetachAllChildren();
};

class ScreenSplatterTextureManager {
public:
    void ReleaseAll();
};
template <class T> struct BSTSingletonImplicit { static T& QInstance(); };

extern bool ScreenSplatter_bEnabled;
extern NiNode* ScreenSplatter_spRoot;
extern NiRefObject* ScreenSplatter_spCamera;
extern NiRefObject* ScreenSplatter_spTextures[3];

struct ScreenSplatter { static void Shutdown(); };

// src: PC_PDB_2019 0x1401e51c0
void ScreenSplatter::Shutdown()
{
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().ReleaseAll();
    if (ScreenSplatter_bEnabled) {
        ScreenSplatter_spRoot->DetachAllChildren();
        NiNode* node = ScreenSplatter_spRoot;
        if (node) {
            ScreenSplatter_spRoot = 0;
            if (AtomicDecrement(&node->refCount) == 0)
                node->DeleteThis();
        }
        NiRefObject* obj = ScreenSplatter_spCamera;
        if (obj) {
            ScreenSplatter_spCamera = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
    ScreenSplatter_bEnabled = false;
    for (int i = 0; i < 3; i++) {
        NiRefObject* obj = ScreenSplatter_spTextures[i];
        if (obj) {
            ScreenSplatter_spTextures[i] = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1401e51c0

// @f4 0x1401e6870
// ScreenSplatterTextureManager::ReleaseAll   screensplatter.cpp:120
namespace f4m_1401e6880 {
// src: PC_PDB_2019 0x1401e6880

struct TextureEntry;
struct ReleaseBucket { void* Lock; TextureEntry* pHead; TextureEntry** ppTail; };
struct TextureReleaseQueue {
    ReleaseBucket Buckets[64];
    volatile unsigned int uiStep;
};
struct TextureEntryDB { unsigned char pad[0x22700]; TextureReleaseQueue ReleaseQueue; };
struct TextureHandle { TextureEntry* pEntry; };

class ScreenSplatterTextureManager {
public:
    TextureHandle Handles[3];
    bool bComplete[3];
    void ScreenSplatterTextureManager_ReleaseAll();
};

extern "C" {
    bool __fastcall BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry* pEntry);
    void __fastcall BSResource_EntryQueue_Push(ReleaseBucket* pBucket, TextureEntry* pEntry);
}
extern "C" TextureEntryDB* DAT_1458d0800;

void ScreenSplatterTextureManager::ScreenSplatterTextureManager_ReleaseAll() {
    TextureHandle* pHandle = Handles;
    for (__int64 i = 3; i != 0; --i) {
        TextureEntry* pEntry = pHandle->pEntry;
        if (pEntry != nullptr) {
            pHandle->pEntry = nullptr;
            TextureEntryDB* pDB = DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                uint32_t idx = pDB->ReleaseQueue.uiStep + 0x3f;
                idx &= 0x3f;
                BSResource_EntryQueue_Push(&pDB->ReleaseQueue.Buckets[idx], pEntry);
            }
        }
        ++pHandle;
    }
}
}   // namespace f4m_1401e6880

// @f4 0x1401e6980
// ScreenSplatterTextureManager::Update   screensplatter.cpp:108
namespace f4m_1401e6990 {
extern void* ScreenSplatter_spTextures[3]; // the loaded resources

void BSTextureDB_GetTextureFromHandle(void** resource, void* const* name); // loads a resource by name

// src: reasoned
struct Loader_1401e6990
{
    void ScreenSplatterTextureManager_Update();

    void* names[3];  // 0x00
    bool  loaded[3]; // 0x18
};

// Loads each of the three resources not loaded yet, noting which succeeded.
void Loader_1401e6990::ScreenSplatterTextureManager_Update()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!loaded[i])
        {
            BSTextureDB_GetTextureFromHandle(&ScreenSplatter_spTextures[i], &names[i]);
            loaded[i] = ScreenSplatter_spTextures[i] != NULL;
        }
    }
}
}   // namespace f4m_1401e6990

// @f4 0x1429b3870
// `dynamic initializer for 'BSSplatterExtraData::ms_RTTI''   screensplatter.cpp:35
namespace f4m_1429b3880 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSSplatterExtraData_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BSSplatterExtraData; registers this Gamebryo type.
void RegisterType_BSSplatterExtraData()
{
    NiRTTI_ctor(&BSSplatterExtraData_ms_RTTI, "BSSplatterExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_1429b3880

// @f4 0x1429b3890
// `dynamic initializer for 'BSSplatterExtraData::sTag''   screensplatter.cpp:36
namespace f4m_1429b38a0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_sTag();
extern uint64_t BSSplatterExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_sTag() {
    BSFixedString_ctor(&BSSplatterExtraData_sTag);
    atexit_f(destroy_sTag);
}
}   // namespace f4m_1429b38a0

// @f4 0x1429b38c0
// `dynamic initializer for 'ScreenSplatter::spRoot''   screensplatter.cpp:62
namespace f4m_1429b38d0 {
extern uint8_t destroy_spRoot;
void* atexit_f(void*);

void* init_spRoot(void) {
    return atexit_f(&destroy_spRoot);
}
}   // namespace f4m_1429b38d0

// @f4 0x1429b38d0
// `dynamic initializer for 'ScreenSplatter::spTextures''   screensplatter.cpp:38
namespace f4m_1429b38e0 {
extern void* ScreenSplatter_spTextures;
extern void* DAT_1458def78;
extern void* DAT_1458def80;
void atexit_f(void (*)());
void destroy_spTextures();

void init_spTextures()
{
    ScreenSplatter_spTextures = 0;
    DAT_1458def78 = 0;
    DAT_1458def80 = 0;
    atexit_f(destroy_spTextures);
}
}   // namespace f4m_1429b38e0

// @f4 0x142b5b290
// `dynamic atexit destructor for 'BSSplatterExtraData::sTag''
namespace f4m_142b5b2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSSplatterExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag_2() { BSFixedString_dtor(&BSSplatterExtraData_sTag); }
}   // namespace f4m_142b5b2a0

// @f4 0x142b5b2c0
// `dynamic atexit destructor for 'ScreenSplatter::spRoot''
namespace f4m_142b5b2d0 {
struct RefObject_142b5b2d0
{
    virtual ~RefObject_142b5b2d0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b5b2d0* ScreenSplatter_spRoot;

void destroy_spRoot_2()
{
    RefObject_142b5b2d0* object = ScreenSplatter_spRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b5b2d0

// @f4 0x142b5b2e0
// `dynamic atexit destructor for 'ScreenSplatter::spTextures''
namespace f4m_142b5b2f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 3 reference-counted pointers; destroy_spTextures is its atexit destructor.
extern NiPointer<NiRefObject> ScreenSplatter_spTextures[3];

void destroy_spTextures()
{
	NiPointer<NiRefObject>* element = ScreenSplatter_spTextures + 3;
	for (int count = 2; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142b5b2f0
