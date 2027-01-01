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

// @f4 0x1429b38c0
// `dynamic initializer for 'ScreenSplatter::spRoot''   screensplatter.cpp:62
namespace f4m_1429b38d0 {
extern uint8_t destroy_spRoot;
void* atexit_f(void*);

void* init_spRoot(void) {
    return atexit_f(&destroy_spRoot);
}
}   // namespace f4m_1429b38d0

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
