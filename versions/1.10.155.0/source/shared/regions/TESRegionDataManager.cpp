#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028e020
// TESRegionDataManager::TESRegionDataManager   tesregiondatamanager.cpp:27
namespace f4m_14028e030 {
class TESRegionDataManager {
public:
    virtual void dummy() {}
    uint64_t f08;
    TESRegionDataManager() : f08(0) {}
};

TESRegionDataManager* TESRegionDataManager_ctor(TESRegionDataManager* self)
{
    self->TESRegionDataManager::TESRegionDataManager();
    return self;
}
}   // namespace f4m_14028e030

// @f4 0x14028e040
// TESRegionDataManager::ConstructRegionData   tesregiondatamanager.cpp:37
namespace f4m_14028e050 {
extern __declspec(thread) uint32_t etMemContextS;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;
class TESFile;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound* TESRegionDataSound_ctor();                         // constructor (TESRegionDataSound::TESRegionDataSound), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionDataLandscape* TESRegionDataLandscape_ctor();                     // constructor, returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    TESRegionDataGrass* TESRegionDataGrass_ctor();                         // constructor (TESRegionDataGrass::TESRegionDataGrass), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    TESRegionDataWeather* TESRegionDataWeather_ctor();                       // constructor, returns this

    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    TESRegionDataMap* TESRegionDataMap_ctor();                           // constructor (TESRegionDataMap::TESRegionDataMap), returns this

    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 2 of TESRegionDataManager; the types follow the getters in slots 4-8)
TESRegionData* TESRegionDataManager::CreateData(uint32_t type)
{
    FormTypeScope scope(0x62);
    TESRegionData* data = 0;
    switch (type) {
    case 3: {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        if (memory)
            data = static_cast<TESRegionDataWeather*>(memory)->TESRegionDataWeather_ctor();
        break;
    }
    case 4: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataMap*>(memory)->TESRegionDataMap_ctor();
        break;
    }
    case 5: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataLandscape*>(memory)->TESRegionDataLandscape_ctor();
        break;
    }
    case 6: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataGrass*>(memory)->TESRegionDataGrass_ctor();
        break;
    }
    case 7: {
        void* memory = GetMemoryManager().Allocate(0x30, 0, false);
        if (memory)
            data = static_cast<TESRegionDataSound*>(memory)->TESRegionDataSound_ctor();
        break;
    }
    }
    scope.Restore();
    return data;
}
}   // namespace f4m_14028e050

// @f4 0x14028e210
// TESRegionDataManager::IsRegionDataObjects   tesregiondatamanager.cpp:83
namespace f4m_14028e220 {
// The region data as region objects data when its type is 2, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataObjects* TESRegionDataManager_IsRegionDataObjects(TESRegionData* data) const;
};

TESRegionDataObjects* TESRegionDataManager::TESRegionDataManager_IsRegionDataObjects(TESRegionData* data) const
{
    if (data && data->unknown018() == 2)
        return static_cast<TESRegionDataObjects*>(data);
    return 0;
}
}   // namespace f4m_14028e220

// @f4 0x14028e250
// TESRegionDataManager::IsRegionDataWeather   tesregiondatamanager.cpp:95
namespace f4m_14028e260 {
// The region data as region weather data when its type is 3, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataWeather)
class TESRegionDataWeather : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataWeather* TESRegionDataManager_IsRegionDataWeather(TESRegionData* data) const;
};

TESRegionDataWeather* TESRegionDataManager::TESRegionDataManager_IsRegionDataWeather(TESRegionData* data) const
{
    if (data && data->unknown018() == 3)
        return static_cast<TESRegionDataWeather*>(data);
    return 0;
}
}   // namespace f4m_14028e260

// @f4 0x14028e290
// TESRegionDataManager::IsRegionDataMap   tesregiondatamanager.cpp:107
namespace f4m_14028e2a0 {
// The region data as region map data when its type is 4, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataMap)
class TESRegionDataMap : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataMap* TESRegionDataManager_IsRegionDataMap(TESRegionData* data) const;
};

TESRegionDataMap* TESRegionDataManager::TESRegionDataManager_IsRegionDataMap(TESRegionData* data) const
{
    if (data && data->unknown018() == 4)
        return static_cast<TESRegionDataMap*>(data);
    return 0;
}
}   // namespace f4m_14028e2a0

// @f4 0x14028e2d0
// TESRegionDataManager::IsRegionDataLandscape   tesregiondatamanager.cpp:119
namespace f4m_14028e2e0 {
// The region data as region landscape data when its type is 5, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataLandscape* TESRegionDataManager_IsRegionDataLandscape(TESRegionData* data) const;
};

TESRegionDataLandscape* TESRegionDataManager::TESRegionDataManager_IsRegionDataLandscape(TESRegionData* data) const
{
    if (data && data->unknown018() == 5)
        return static_cast<TESRegionDataLandscape*>(data);
    return 0;
}
}   // namespace f4m_14028e2e0

// @f4 0x14028e310
// TESRegionDataManager::IsRegionDataGrass   tesregiondatamanager.cpp:131
namespace f4m_14028e320 {
// The region data as region grass data when its type is 6, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataGrass)
class TESRegionDataGrass : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataGrass* TESRegionDataManager_IsRegionDataGrass(TESRegionData* data) const;
};

TESRegionDataGrass* TESRegionDataManager::TESRegionDataManager_IsRegionDataGrass(TESRegionData* data) const
{
    if (data && data->unknown018() == 6)
        return static_cast<TESRegionDataGrass*>(data);
    return 0;
}
}   // namespace f4m_14028e320

// @f4 0x14028e350
// TESRegionDataManager::IsRegionDataSound   tesregiondatamanager.cpp:143
namespace f4m_14028e360 {
// The region data as region sound data when its type is 7, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataSound)
class TESRegionDataSound : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataSound* TESRegionDataManager_IsRegionDataSound(TESRegionData* data) const;
};

TESRegionDataSound* TESRegionDataManager::TESRegionDataManager_IsRegionDataSound(TESRegionData* data) const
{
    if (data && data->unknown018() == 7)
        return static_cast<TESRegionDataSound*>(data);
    return 0;
}
}   // namespace f4m_14028e360

// @f4 0x14028e390
// TESRegionDataManager::LoadRegionData   tesregiondatamanager.cpp:156
namespace f4m_14028e3a0 {
enum ChunkID
{
    CHUNK_RDAT = 0x54414452,
    CHUNK_RDWT = 0x54574452,
    CHUNK_RDMP = 0x504D4452,
    CHUNK_RDGS = 0x53474452,
    CHUNK_RDLN = 0x4E4C4452,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_RDSD = 0x44534452,
    CHUNK_RDMD = 0x444D4452,
    CHUNK_RDSA = 0x41534452,
    CHUNK_RDMO = 0x4F4D4452,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size);              // reads the current chunk
};

extern __declspec(thread) uint32_t etMemContextS;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

// stand-in: BSSimpleList<TESRegionData*>
class TESRegionDataList
{
public:
    struct Node
    {
        Node(TESRegionData* item) : m_item(item), m_next(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
        void operator delete(void* memory);

        TESRegionData* m_item;
        Node* m_next;
    };

    __forceinline void PushFront(TESRegionData* const& item)
    {
        if (!item)
            return;
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;            // 00
};

class TESRegion
{
public:
    uint8_t pad00[0x20];
    TESRegionDataList* m_dataList;    // 20
};

extern TESRegionData* pRegData;                              // the region data being loaded

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 9 of TESRegionDataManager)
bool TESRegionDataManager::LoadData(TESFile* file, TESRegion* region)
{
    FormTypeScope scope(0x62);
    if (!file || !region) {
        scope.Restore();
        return false;
    }
    m_region = region;
    switch (file->TESFile_GetTESChunk()) {
    case CHUNK_RDAT: {
        RegionDataHeader header = {};
        file->TESFile_GetChunkData(&header, sizeof(header));
        pRegData = CreateData(header.m_type);
        if (pRegData) {
            pRegData->LoadHeader(&header);
            region->m_dataList->PushFront(pRegData);
        }
        break;
    }
    case CHUNK_RDWT: {
        TESRegionDataWeather* weather = GetWeatherData(pRegData);
        if (weather)
            weather->Load(file, region);
        break;
    }
    case CHUNK_RDMP: {
        TESRegionDataMap* map = GetMapData(pRegData);
        if (map)
            map->TESRegionDataMap_LoadRegionDataMap(file);
        break;
    }
    case CHUNK_RDGS: {
        TESRegionDataGrass* grass = GetGrassData(pRegData);
        if (grass)
            grass->Load(file);
        break;
    }
    case CHUNK_RDLN:
    case CHUNK_ICON: {
        TESRegionDataLandscape* landscape = GetLandscapeData(pRegData);
        if (landscape)
            landscape->Load(file);
        break;
    }
    case CHUNK_RDSD:
    case CHUNK_RDMD:
    case CHUNK_RDSA:
    case CHUNK_RDMO: {
        TESRegionDataSound* sound = GetSoundData(pRegData);
        if (sound)
            sound->Load(file);
        break;
    }
    }
    scope.Restore();
    return true;
}
}   // namespace f4m_14028e3a0

// @f4 0x14028e5e0
// TESRegionDataManager::`scalar deleting destructor'
namespace f4m_14028e5f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a1c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionDataManager_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a1c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14028e5f0

// @f4 0x14028e630
// TESRegionDataManager::GetLastLoadedRegion   tesregiondatamanager.h:63
namespace f4m_14028e640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESRegionDataManager_GetLastLoadedRegion(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14028e640
