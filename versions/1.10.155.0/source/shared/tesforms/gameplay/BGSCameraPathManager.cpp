#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1404a1cd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a1ce0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a1ce0

// @f4 0x1404a1d20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a1d30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a1d30

// @f4 0x1404a1d70
// BGSCameraPathManager::BGSCameraPathManager   bgscamerapathmanager.cpp:29
namespace f4m_1404a1d80 {
class BGSCameraPath;

// src: RTTI (vtable ??_7NiFormArray@@6B@)
class NiFormArray
{
public:
    NiFormArray()
    {
        capacity = 0;
        growBy = 1;
        count = 0;
        forms = 0;
    }
    virtual ~NiFormArray();

    void* forms;
    void* capacity;
    uint32_t count;
    uint32_t growBy;
};

// src: RTTI (vtable ??_7?$NiTPrimitiveArray@PEAVBGSCameraPath@@@@6B@)
template <class T>
class NiTPrimitiveArray
{
public:
    NiTPrimitiveArray()
    {
        maxSize = 0;
        growBy = 1;
        size = 0;
        firstEmpty = 0;
        base = 0;
    }
    virtual ~NiTPrimitiveArray();

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t firstEmpty;
    uint16_t growBy;
};

class CameraPathCollection
{
public:
    CameraPathCollection();

    NiFormArray forms;
    NiTPrimitiveArray<BGSCameraPath*> paths;
    void* current;
};

// src: reasoned name (constructor of the holder of a NiFormArray and a camera path array)
CameraPathCollection::CameraPathCollection() : current(0)
{
}
}   // namespace f4m_1404a1d80

// @f4 0x1404a1dc0
// BGSCameraPathManager::~BGSCameraPathManager   bgscamerapathmanager.cpp:35
namespace f4m_1404a1dd0 {
extern "C" void NiFree(void* ptr);
extern "C" void* DAT_142c8b690;
extern "C" void* DAT_142c8b5e0;

struct NiTArray_1404a1dd0 {
    void* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void* vtable20;
    void* unk28;
};

extern "C" void BGSCameraPathManager_dtor(NiTArray_1404a1dd0* self)
{
    self->vtable20 = &DAT_142c8b690;
    NiFree(self->unk28);
    void* ptr = self->unk08;
    self->vtable = &DAT_142c8b5e0;
    NiFree(ptr);
}
}   // namespace f4m_1404a1dd0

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

// @f4 0x1404a1f00
// BGSCameraPathManager::GetDefaultPath   bgscamerapathmanager.cpp:58
namespace f4m_1404a1f10 {
extern void* BGSCameraPathManager_pDefaultPath;

void* BGSCameraPathManager_GetDefaultPath()
{
    return BGSCameraPathManager_pDefaultPath;
}
}   // namespace f4m_1404a1f10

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

// @f4 0x1404a21d0
// BGSCameraPathManager::GetRootPathArray   bgscamerapathmanager.cpp:160
namespace f4m_1404a21e0 {
// Returns the object itself.
void* BGSCameraPathManager_GetRootPathArray(void* self) { return self; }
}   // namespace f4m_1404a21e0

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

// @f4 0x1404a22d0
// <lambda_5195af6332569549c6e42e317bdaece7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a22e0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5195af63_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a22e0

// @f4 0x1404a2350
// <lambda_ab1339510d6302901697d0e7e46f87a6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a2360 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ab133951_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a2360

// @f4 0x1404a23e0
// <lambda_aab047e1eb880ae6fc356c7b07663b9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a23f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_aab047e1_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a23f0

// @f4 0x1404a2430
// <lambda_aab047e1eb880ae6fc356c7b07663b9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404a2440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aab047e1(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1404a2440

// @f4 0x1404a24b0
// <lambda_ea9478a646573631f8232770a9880876>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a24c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ea9478a6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404a24c0

// @f4 0x1404a24d0
// <lambda_ea9478a646573631f8232770a9880876>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404a24e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ea9478a6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404a24e0

// @f4 0x1404a2500
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >   nitarray.inl:19
namespace f4m_1404a2510 {
// NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte BGSCameraPath* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (src: RTTI)
extern const void* const DAT_142c8b690[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>(maxSize, growBy)
NiTArray_BGSCameraPath* ConstructNiTArray_BGSCameraPath(NiTArray_BGSCameraPath* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c8b690;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1404a2510

// @f4 0x1404a2550
// NiTPrimitiveArray<BGSCameraPath *>::NiTPrimitiveArray<BGSCameraPath *>   nitarray.inl:471
namespace f4m_1404a2560 {
// NiTPrimitiveArray<BGSCameraPath*>, a NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> base and of NiTPrimitiveArray<BGSCameraPath*> (src: RTTI)
extern const void* const DAT_142c8b690[];
extern const void* const DAT_142c8b6a0[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BGSCameraPath*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BGSCameraPath* ConstructNiTPrimitiveArray_BGSCameraPath(NiTPrimitiveArray_BGSCameraPath* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c8b690;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142c8b6a0;
    return array;
}
}   // namespace f4m_1404a2560

// @f4 0x1404a25f0
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::`scalar deleting destructor'
namespace f4m_1404a2600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c8b690[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c8b690;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404a2600

// @f4 0x1404a2660
// NiTPrimitiveArray<BGSCameraPath *>::`scalar deleting destructor'
namespace f4m_1404a2670 {
// NiTPrimitiveArray<BGSCameraPath *> scalar deleting destructor // src: PDB 1.10.155

extern const void *DAT_142c8b690[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void *NiFree(void *ptr);
void MemoryManager_UpdateInitState(unsigned char *cbuffer, unsigned int *uiinitFence);
void MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int a3);

void *NiTPrimitiveArray_scalar_deleting_destructor(void *pThis, int a2)
{
    *(const void **)(pThis) = DAT_142c8b690;
    NiFree(*(void **)((char *)pThis + 8));
    if ((a2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pThis, 0);
    }
    return pThis;
}
}   // namespace f4m_1404a2670

// @f4 0x1404a26d0
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::Add   nitarray.inl:203
namespace f4m_1404a26e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize(object, count + object->unknown016, capacity);
    NiTArray_SetAt(object, count, source);
    return count;
}
}   // namespace f4m_1404a26e0

// @f4 0x1404a2730
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::Compact   nitarray.inl:400
namespace f4m_1404a2740 {
extern "C" void* NiMalloc(uint64_t size);
extern "C" void NiFree(void* ptr);

struct Cls_140127b50 {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
};

extern "C" void NiTArray_Compact(Cls_140127b50* self)
{
    uint16_t ax = self->unk14;
    uint16_t dx = self->unk12;
    if (ax == dx) {
        return;
    }
    uint16_t di = 0;
    if (ax != 0) {
        uint16_t cx = di;
        uint16_t r8w = di;
        if (di < dx) {
            do {
                void** r9 = self->data;
                void* rdx = r9[cx];
                if (rdx != nullptr) {
                    if (r9[r8w] != rdx) {
                        r9[r8w] = rdx;
                    }
                    ++r8w;
                }
                ++cx;
            } while (cx < self->unk12);
        }
    }
    uint16_t ax2 = self->unk14;
    void** rsi = self->data;
    self->unk12 = ax2;
    self->unk10 = ax2;
    if (ax2 != 0) {
        void** rax = static_cast<void**>(NiMalloc(static_cast<uint64_t>(ax2) << 3));
        self->data = rax;
        if (di < self->unk12) {
            do {
                uint16_t idx = di;
                ++di;
                self->data[idx] = rsi[idx];
            } while (di < self->unk12);
        }
    } else {
        self->data = nullptr;
    }
    NiFree(rsi);
}
}   // namespace f4m_1404a2740

// @f4 0x1404a2900
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::SetAt   nitarray.inl:151
namespace f4m_1404a2910 {
// src: New Vegas Pointer-array NiTArray_SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void NiTArray_SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::NiTArray_SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace f4m_1404a2910

// @f4 0x1404a2970
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::SetAtGrow   nitarray.inl:189
namespace f4m_1404a2980 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_1404a2980

// @f4 0x1404a29c0
// NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::SetSize   nitarray.inl:77
namespace f4m_1404a29d0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_1404a29d0

// @f4 0x1429cf690
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cf6a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cf6a0
