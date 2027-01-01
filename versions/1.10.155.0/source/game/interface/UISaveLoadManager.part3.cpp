#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x1412bc0d0
// UISaveLoadManager::Shutdown   uisaveloadmanager.cpp:142
namespace f4m_1412bc0e0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void SetUndefined()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                type = 0;
            }

        private:
            ObjectInterface* objectInterface;   // 0x00
            uint32_t type;                      // 0x08
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class NiTexture;

class BSScaleformExternalTexture
{
public:
    bool SetTexture(NiTexture* texture);

    uint64_t unk00[3];
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool force);
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();

    uint8_t unk00[0x140];
    void* field140;                     // 0x140
    void* field148;                     // 0x148
};

extern BGSSaveLoadManager* pSaveLoadManager;

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void Shutdown();

    uint64_t unk08;                                     // 0x08
    BSScaleformExternalTexture ScreenshotTexture[1];    // 0x10
    Scaleform::GFx::Value SaveLoadEntryList;            // 0x28
    uint32_t uiCurrIndex;                               // 0x48
    uint64_t uiLastBatchUpdateTime;                     // 0x50
    uint8_t byBatchSize;                                // 0x58
    bool bLoadingSaves;                                 // 0x59
    bool bPlayWithoutSaving;                            // 0x5a
    bool bSaveLoadEntryListInitialized;                 // 0x5b
};

// src: PC_PDB_2019 0x1412bc0e0
void UISaveLoadManager::Shutdown()
{
    for (BSScaleformExternalTexture& texture : ScreenshotTexture)
    {
        texture.SetTexture(0);
    }
    BSTextureDB::PurgeUnusedTextures(false);
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->field140 = 0;
    pSaveLoadManager->field148 = 0;
}
}   // namespace f4m_1412bc0e0

// @f4 0x1412bc210
// UISaveLoadManager::IsSaveValid   uisaveloadmanager.cpp:461
namespace f4m_1412bc220 {
struct Type_145a735c8;
struct Type1_8;

struct Type_145a735c8
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x8];
	unsigned int u18;
};

struct Type1_8
{
	unsigned __int64 a0[1];
};

extern Type_145a735c8* pSaveLoadManager;
unsigned char BGSSaveLoadFileEntry_IsCorrupt(unsigned __int64, unsigned __int64, Type_145a735c8*);
unsigned char BGSSaveLoadFileEntry_GetNeedsSync(unsigned __int64);

unsigned char UISaveLoadManager_IsSaveValid(void*, unsigned __int64 auiArg1)
{
	if ((int)((unsigned int)auiArg1) >= 0)
	{
	Type_145a735c8* v0 = (Type_145a735c8*)pSaveLoadManager;
	unsigned int v1 = v0->u18;
	if ((int)((unsigned int)auiArg1) < (int)v1)
	{
	unsigned __int64 v2 = v0->p8->a0[(unsigned __int64)((v1 - (unsigned int)auiArg1) - 1)];
	unsigned __int64 v4;
	v4 = (unsigned __int64)v0->p8;
	if (v2)
	{
	unsigned char r0 = BGSSaveLoadFileEntry_IsCorrupt(v2, auiArg1, v0);
	unsigned __int64 v3;
	v3 = r0;
	if (!(unsigned char)r0)
	{
	unsigned char r1 = BGSSaveLoadFileEntry_GetNeedsSync(v2);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	v3 = r1;
	}
	v4 = v3;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412bc220

// @f4 0x1412bca40
// UISaveLoadManager::GetContinueCharacter   uisaveloadmanager.cpp:406
namespace f4m_1412bca50 {
extern void* pSaveLoadManager;
void* nsBGSSaveLoadManager_GetPlayerIDFromFileName(void* arg);

struct ArrayEntry { void* value; };
struct ArrayObject {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};
struct CountView {
    char pad[0x18];
    uint32_t count;
};

void* UISaveLoadManager_GetContinueCharacter()
{
    ArrayObject* arr = static_cast<ArrayObject*>(pSaveLoadManager);
    if (static_cast<CountView*>(pSaveLoadManager)->count != 0) {
        void** data = static_cast<void**>(arr->allocator.data);
        void* entry = data[arr->size - 1];
        if (entry != nullptr)
            return nsBGSSaveLoadManager_GetPlayerIDFromFileName(static_cast<ArrayEntry*>(entry)->value);
    }
    return nullptr;
}
}   // namespace f4m_1412bca50

// @f4 0x1412bcae0
// UISaveLoadManager::LoadSavedGame   uisaveloadmanager.cpp:362
namespace f4m_1412bcaf0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x24];
    uint32_t m40; // +0x40
    uint8_t pad44[0x4];
    void* __restrict m48; // +0x48
};

struct Object2
{
    int8_t pad0[0x3c];
    float m3c; // +0x3c
    float m40; // +0x40
};

extern Object* __restrict pSaveLoadManager;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;
extern int LoadingMenu_uiLoadGameLevel;
unsigned int BGSSaveLoadFileEntry_GetPlayerLevel(void*) throw();
void BGSSaveLoadFileEntry_LoadData(void*, unsigned int, void*);

void UISaveLoadManager_LoadSavedGame(void* __restrict apArg1, int apArg2)
{
    if (0 <= apArg2 && apArg2 < pSaveLoadManager->m18)
    {
        auto t3 = (void**)pSaveLoadManager->m8;
        auto t7 = pSaveLoadManager->m18;
        void* __restrict value4 = (t3)[(unsigned int)((t7 - apArg2) - 1)];
        if (0 != (((void**)pSaveLoadManager->m8)[(unsigned int)((pSaveLoadManager->m18 - apArg2) - 1)]))
        {
            Object2* value;
            auto t5 = (&pSaveLoadManager->m18)[0];
            auto t2 = (void**)pSaveLoadManager->m8;
            auto t1 = pSaveLoadManager->m18;
            value = (Object2*)(((t2))[(unsigned int)((((t5)) - apArg2) - 1)]);
            auto t6 = (void**)pSaveLoadManager->m8;
            BGSSaveLoadFileEntry_LoadData((t6)[(unsigned int)((t1 - apArg2) - 1)], apArg2, pSaveLoadManager);
            float value2 = value->m40;
            float value3;
            value3 = value->m3c;
            LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(value);
            LoadingMenu_fLoadGameLevelProgress = value3;
            LoadingMenu_fLoadGameLevelThreshold = value2;
            pSaveLoadManager->m48 = value;
            (pSaveLoadManager->m40) |= 64;
            value4 = value;
        }
    }
}
}   // namespace f4m_1412bcaf0

// @f4 0x1412bd0a0
// UISaveLoadManager::QueueLoadGame   uisaveloadmanager.cpp:420
namespace f4m_1412bd0b0 {
struct SoundEvent
{
    const char* resourceName;
    uint8_t initializationState[0x30];
    uint32_t instanceId;
    float volume;
    float pitch;
};

struct AudioManager
{
    uint8_t managerState[0x40];
    uint32_t flags;
    SoundEvent* activeEvent;
};

struct AudioEventVisitor;

extern AudioManager* pSaveLoadManager;
extern uint32_t LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

void BGSSaveLoadFileEntry_LoadData(SoundEvent* event);
uint32_t BGSSaveLoadFileEntry_GetPlayerLevel(SoundEvent* event);

void UISaveLoadManager_QueueLoadGame(AudioEventVisitor* visitor, SoundEvent* event)
{
    if (event)
    {
        BGSSaveLoadFileEntry_LoadData(event);
        const float pitch = event->pitch;
        const float volume = event->volume;
        LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(event);
        LoadingMenu_fLoadGameLevelProgress = volume;
        LoadingMenu_fLoadGameLevelThreshold = pitch;
        AudioManager* manager = pSaveLoadManager;
        manager->flags |= 0x40;
        manager->activeEvent = event;
    }
}
}   // namespace f4m_1412bd0b0

// @f4 0x1412bd140
// `anonymous namespace'::SetLocationName   uisaveloadmanager.cpp:60
namespace f4m_1412bd150 {
// src: PC_PDB_2019 0x1412bd150
// anonymous-namespace helper that writes a save entry's display name into a movie text field.

struct Movie;

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void* vtable;
        Movie* pMovie;
        bool SetMember(void* object, const char* name, const Value& value, bool convert);
        void ObjectRelease(Value* value, void* object);
    };
    struct ValueUnion { void* pObject; };

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry;
extern void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* entry);

struct BGSSaveLoadFileEntry {
    char* pFileName;
    char* pPlayerName;
    char* pPlayerTitle;
    char* pLocation;
    char* pPlayTime;
    char* pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;

    bool IsAutosave();
    bool IsQuicksave();
    bool IsModded();
    // LoadData called by placeholder below
    const char* GetLocation() const {
        if (!pLocation)
            BGSSaveLoadFileEntry_LoadData((BGSSaveLoadFileEntry*)this);
        return pLocation;
    }
};

static __inline const char* EnsureLocation(BGSSaveLoadFileEntry* e) {
    if (!e->pLocation)
        BGSSaveLoadFileEntry_LoadData(e);
    return e->pLocation;
}

extern bool BGSSaveLoadFileEntry_IsModded(BGSSaveLoadFileEntry* entry);
extern void UIUtils_CreateManagedString(Movie& movie, Scaleform::GFx::Value* value, const char* text);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);

extern const char DAT_142c4bb83[];
extern const char* DAT_14372e930;
extern const char* DAT_14372e948;
extern const char* DAT_14372e990;

void SetLocationName_f(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    char ptemp[0x104];
    strcpy_s(ptemp, sizeof(ptemp), BGSSaveLoadFileEntry_IsModded(apEntry) ? "[M] " : DAT_142c4bb83);

    const char* location;
    if (apEntry->IsQuicksave()) {
        location = DAT_14372e948;
    } else if (apEntry->IsAutosave()) {
        location = DAT_14372e930;
    } else {
        const char* loc = EnsureLocation(apEntry);
        if (loc && loc[0]) {
            loc = EnsureLocation(apEntry);
            location = loc;
        } else {
            location = DAT_14372e990;
        }
    }
    strcat_s(ptemp, sizeof(ptemp), location);

    Scaleform::GFx::Value newValue;
    newValue.pObjectInterface = 0;
    newValue.Type = 0;
    UIUtils_CreateManagedString(*arPanelObj.pObjectInterface->pMovie, &newValue, ptemp);

    arPanelObj.pObjectInterface->SetMember(arPanelObj.mValue.pObject, "text", newValue,
                                            (arPanelObj.Type & 0x8f) == 0xa);

    bool release = (((unsigned int)newValue.Type >> 6) & 1) != 0;
    if (release)
        newValue.pObjectInterface->ObjectRelease(&newValue, newValue.mValue.pObject);
}
}   // namespace f4m_1412bd150

// @f4 0x142ad1350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad1360 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ad1360

// @f4 0x142ad1380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad1390 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad1390

// @f4 0x142ad1390
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ad13a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad13a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad13a0

// @f4 0x142bf6860
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf6870 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf6870
