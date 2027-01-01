#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1404a1e00
// BGSCameraPathManager::CreateDefaultPath   bgscamerapathmanager.cpp:41
namespace f4m_1404a1e10 {
// The singleton is a camera-path form that is looked up lazily.  src: RTTI names
// BGSCameraPath / TESForm and the string literal "DefaultCameraPath" in the image.

struct CameraPathObj {
    void* vtable;
};

struct CameraPathOwner {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

extern "C" {
extern CameraPathObj* BGSCameraPathManager_pDefaultPath;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436cb140;
extern char DAT_1436eb6c0;

void* TESForm_GetFormByNumericID(int);
void* RTDynamicCast(void*, int, const void*, const void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BGSCameraPath_ctor(void*);
void NiFormArray_InsertFormAt(void*, int, void*);
}

typedef void (*SetPathFn)(void*, int, bool);
typedef void (*LoadPathFn)(void*, const char*);

void BGSCameraPathManager_CreateDefaultPath(CameraPathOwner* owner)
{
    if (BGSCameraPathManager_pDefaultPath == nullptr) {
        CameraPathObj* path;
        void* form = TESForm_GetFormByNumericID(0x16);
        path = nullptr;
        CameraPathObj* cast = (CameraPathObj*)RTDynamicCast(form, 0, &DAT_1436cb140, &DAT_1436eb6c0, 0);
        BGSCameraPathManager_pDefaultPath = cast;
        if (cast == nullptr) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* found = MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, 0);
            if (found != nullptr) {
                path = (CameraPathObj*)BGSCameraPath_ctor(found);
                BGSCameraPathManager_pDefaultPath = path;
            } else {
                BGSCameraPathManager_pDefaultPath = path;
            }
            void** vt = (void**)path->vtable;
            ((SetPathFn)vt[0x208 / 8])(path, 0x16, true);
            CameraPathObj* singleton = BGSCameraPathManager_pDefaultPath;
            void** vt2 = (void**)singleton->vtable;
            ((LoadPathFn)vt2[0x1d8 / 8])(singleton, "DefaultCameraPath");
            NiFormArray_InsertFormAt(owner, owner->unk14, BGSCameraPathManager_pDefaultPath);
        }
    }
}
}   // namespace f4m_1404a1e10

// @f4 0x1404a1f10
// BGSCameraPathManager::AddLoadedPath   bgscamerapathmanager.cpp:66
namespace f4m_1404a1f20 {
// src: PC_PDB_2019 0x1404a1f20

class BGSCameraPath;

template <class T>
class NiTMallocInterface;

// A small dynamic array owned by an engine object.
template <class T, class ALLOC>
class NiTArray {
public:
    void SetSize(uint32_t uiNewSize);

public:
    void* m_vtable;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usNumUsed;
    uint16_t m_usGrowBy;
};

class BGSCameraPathManager {
public:
    void AddLoadedPath(BGSCameraPath* apPath);

public:
    void* m_vtable;                                                             // 0x00
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_paths;       // 0x08
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_loadedPaths; // 0x20
};

void BGSCameraPathManager::AddLoadedPath(BGSCameraPath* apPath)
{
    if (!apPath)
        return;

    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>& paths = m_loadedPaths;
    uint32_t uiIndex = paths.m_usSize;
    if (uiIndex >= paths.m_usMaxSize)
        paths.SetSize(uiIndex + paths.m_usGrowBy);
    if (uiIndex >= paths.m_usSize)
    {
        paths.m_usSize = static_cast<uint16_t>(uiIndex + 1);
        ++paths.m_usNumUsed;
    }
    else if (!paths.m_pBase[uiIndex])
    {
        ++paths.m_usNumUsed;
    }
    paths.m_pBase[uiIndex] = apPath;
}
}   // namespace f4m_1404a1f20

// @f4 0x1404a2000
// BGSCameraPathManager::InitLoadedPaths   bgscamerapathmanager.cpp:81
namespace f4m_1404a2010 {
struct CameraShot
{
    void* vtable;
    void* formSource;
    uint32_t flags;

    bool IsInitialized() const
    {
        return (flags & 8) ? true : false;
    }
};

void TESForm_InitItem(CameraShot* shot);
bool BGSCameraPath_InitParents(CameraShot* shot, bool linkNextShot);

struct CameraShotArray
{
    void* vtable;
    CameraShot** entries;
    uint16_t capacity;
    uint16_t length;
    uint16_t count;
    uint16_t growth;

    void ClearAt(uint32_t index)
    {
        if (index >= length)
            length = static_cast<uint16_t>(index + 1);
        else if (entries[index])
            count += static_cast<uint16_t>(-1);
        entries[index] = 0;
    }
};
void NiTArray_Compact(CameraShotArray* shots);

struct CameraRegistry
{
    void* vtable;
    void* pathData;
    void* shotData;
    void* sourceData;
    CameraShotArray shots;

    void BGSCameraPathManager_InitLoadedPaths();
};

void CameraRegistry::BGSCameraPathManager_InitLoadedPaths()
{
    const uint32_t length = shots.length;
    for (uint32_t index = 0; index < length; ++index)
    {
        CameraShot* shot = shots.entries[index];
        if (shot && !shot->IsInitialized())
        {
            TESForm_InitItem(shot);
            if (!BGSCameraPath_InitParents(shot, false))
                continue;
        }
        shots.ClearAt(index);
    }
    return NiTArray_Compact(&shots);
}
}   // namespace f4m_1404a2010

// @f4 0x1404a20d0
// BGSCameraPathManager::DestroyRootPathArrayForms   bgscamerapathmanager.cpp:131
namespace f4m_1404a20e0 {
class BGSCameraPath : public TESForm
{
};

class TESObjectREFR;

// Gamebryo NiTArray (16-bit sizes)
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    unsigned short GetSize() const { return m_usSize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// Gamebryo NiTLargeArray (32-bit sizes)
template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    unsigned int GetSize() const { return m_uiSize; }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
            m_pBase[i] = 0;
        m_uiSize = 0;
        m_uiESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;      // 0x14
    unsigned int m_uiESize;     // 0x18
    unsigned int m_uiGrowBy;    // 0x1c
};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*>
{
public:
    TESForm* GetFormAt(unsigned int uiIndex) const;
};

extern TESForm* BGSCameraPathManager_pDefaultPath;

class BGSCameraPathManager
{
public:
    void DestroyRootPathArrayForms();

    NiFormArray PathArray;                              // 0x00
    NiTPrimitiveArray<BGSCameraPath*> LoadedPathArray;  // 0x20
    TESObjectREFR* pEvaluatingActionRef;                // 0x38
};

// src: PC_PDB_2019 0x1404a20e0
void BGSCameraPathManager::DestroyRootPathArrayForms()
{
    unsigned int uiCount = PathArray.GetSize();
    for (unsigned int i = 0; i < uiCount; i++)
    {
        BGSCameraPath* pPath = dynamic_cast<BGSCameraPath*>(PathArray.GetFormAt(i));
        if (pPath)
            delete pPath;
    }
    unsigned int uiLoaded = LoadedPathArray.GetSize();
    for (unsigned int i = 0; i < uiLoaded; i++)
    {
        BGSCameraPath* pPath = LoadedPathArray.GetAt(i);
        if (pPath)
            delete pPath;
    }
    LoadedPathArray.RemoveAll();
    BGSCameraPathManager_pDefaultPath = 0;
    PathArray.RemoveAll();
}
}   // namespace f4m_1404a20e0

// @f4 0x1404a21e0
// BGSCameraPathManager::GetCameraPathToPlay   bgscamerapathmanager.cpp:170
namespace f4m_1404a21f0 {
struct ConditionItem;
struct CameraTarget;
struct CameraContext;

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct BGSCameraPath
{
    FormHeader form;
    ConditionItem* conditions;
    BGSCameraPath* parentPath;
    BGSCameraPath* previousPath;
};

struct CameraPathCollection
{
    void* allocator;
    BGSCameraPath** paths;
    uint32_t capacity;
    uint32_t count;
    CameraContext* selectionContext;
    CameraTarget* dialogueSubject;
    CameraTarget* dialogueTarget;
    CameraTarget* previousTarget;
    CameraTarget* activeTarget;
};

BGSCameraPath* NiFormArray_GetFormAt(CameraPathCollection* collection, uint32_t index);
BGSCameraPath* BGSCameraPath_GetCameraPathToPlay(BGSCameraPath* path, CameraTarget* target, CameraContext* context);
bool BGSCameraPath_GetAllowNoShots(const BGSCameraPath* path);

BGSCameraPath* BGSCameraPathManager_GetCameraPathToPlay(CameraPathCollection* collection, CameraTarget* target, CameraContext* context, uint32_t* selection)
{
    collection->activeTarget = target;
    BGSCameraPath* selected = nullptr;
    if (target)
    {
        const uint32_t count = collection->count;
        bool searching = true;
        for (uint32_t index = 0; index < count && searching; ++index)
        {
            BGSCameraPath* path = NiFormArray_GetFormAt(collection, index);
            if (path)
            {
                selected = BGSCameraPath_GetCameraPathToPlay(path, target, context);
            }
            if (selected)
            {
                searching = false;
            }
        }
        if (selected && BGSCameraPath_GetAllowNoShots(selected) && (selected->previousPath || selected->parentPath))
        {
            selected = nullptr;
        }
    }
    if (!selected)
    {
        *selection = 0;
    }
    collection->activeTarget = nullptr;
    return selected;
}
}   // namespace f4m_1404a21f0
