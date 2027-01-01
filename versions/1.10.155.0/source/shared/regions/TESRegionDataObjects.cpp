#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028ea90
// TESRegionDataObjects::TESRegionDataObjects   tesregiondataobjects.cpp:25
namespace f4m_14028eaa0 {
// src: RTTI (TESRegionDataObjects : TESRegionData). Constructor: base part, then a new (owning) object list and the
// flag at +0x18 cleared.

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state) throw();

class RegionObjectList;
RegionObjectList* TESRegionObjectList_ctor(RegionObjectList* list, bool ownsObjects) throw();

// src: reasoned name (list of TESRegionDataObject entries)
class RegionObjectList
{
public:
    RegionObjectList(bool ownsObjects) { TESRegionObjectList_ctor(this, ownsObjects); }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk00[0x20];
};

class TESRegionData;
void TESRegionData_ctor(TESRegionData* data) throw();

// src: RTTI (TESRegionData)
class __declspec(novtable) TESRegionData
{
public:
    TESRegionData() { TESRegionData_ctor(this); }
    virtual ~TESRegionData();

    char unk08[0x10 - 0x08];
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
public:
    TESRegionDataObjects();
    virtual ~TESRegionDataObjects();

    RegionObjectList* objects;   // 10
    bool unk18;                  // 18
};

TESRegionDataObjects::TESRegionDataObjects()
{
    void* block = RegionObjectList::operator new(sizeof(RegionObjectList));
    objects = block ? TESRegionObjectList_ctor((RegionObjectList*)block, true) : 0;
    unk18 = false;
}
}   // namespace f4m_14028eaa0

// @f4 0x14028eb20
// TESRegionDataObjects::TESRegionDataObjects   tesregiondataobjects.cpp:33
namespace f4m_14028eb30 {
extern "C" void TESRegionData_ctor_2(void* self);
extern "C" void* TESRegionObjectList_Copy(void* self, uint32_t flags);
extern "C" void* DAT_142c6a288;

struct TESRegionDataObjects_14028eb30 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" TESRegionDataObjects_14028eb30* TESRegionDataObjects_ctor(TESRegionDataObjects_14028eb30* self, TESRegionDataObjects_14028eb30* src)
{
    TESRegionData_ctor_2(self);
    self->vtable = &DAT_142c6a288;
    self->unk10 = TESRegionObjectList_Copy(src->unk10, 0);
    self->unk18 = src->unk18;
    return self;
}
}   // namespace f4m_14028eb30

// @f4 0x14028eb70
// TESRegionDataObjects::TESRegionDataObjects   tesregiondataobjects.cpp:41
namespace f4m_14028eb80 {
struct Source {
    virtual int slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int kind();
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

class TESRegionDataObjects {
public:
    virtual ~TESRegionDataObjects() {}
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void TESRegionData_ctor_2(TESRegionDataObjects*);
void* TESRegionObjectList_Copy(void*, uint32_t);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);
void* TESRegionObjectList_ctor(void*, uint8_t);

TESRegionDataObjects* TESRegionDataObjects_ctor_2(TESRegionDataObjects* self, Source* arg)
{
    TESRegionData_ctor_2(self);
    self->TESRegionDataObjects::TESRegionDataObjects();
    if (arg->kind() == 2) {
        self->ptr10 = TESRegionObjectList_Copy(arg->ptr10, 0);
        self->flag18 = arg->flag18;
        return self;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* ptr = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (ptr)
        ptr = TESRegionObjectList_ctor(ptr, 1);
    self->ptr10 = ptr;
    self->flag18 = 0;
    return self;
}
}   // namespace f4m_14028eb80

// @f4 0x14028ec20
// TESRegionDataObjects::~TESRegionDataObjects   tesregiondataobjects.cpp:58
namespace f4m_14028ec30 {
struct Object;
class Type1_10;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_142c6a288[];
void TESRegionData_dtor(Object*);

void TESRegionDataObjects_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c6a288;
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V0(1);
	}
	TESRegionData_dtor(apThis);
}
}   // namespace f4m_14028ec30

// @f4 0x14028ec60
// TESRegionDataObjects::LoadRegionDataObjectsOld   tesregiondataobjects.cpp:106
namespace f4m_14028ec70 {
enum ChunkID
{
    CHUNK_RDOB = 0x424F4452,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (the game's global array operator)
void* operator new[](size_t size);

class TESRegionObjectList;

// src: symbol map (TESRegionObject)
class TESRegionObject
{
public:
    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA)
    struct REGION_OBJECT_FILE_DATA
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x34 - 0x06];
    };

    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA_OLD)
    struct REGION_OBJECT_FILE_DATA_OLD
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x18 - 0x06];
    };

    virtual ~TESRegionObject();
    virtual void vf01();
    virtual void* vf02();                                         // the placed object, if valid

    TESRegionObject* TESRegionObject_ctor(TESRegionObject* parent, REGION_OBJECT_FILE_DATA* data);   // constructor
    TESRegionObject* TESRegionObject_ctor_2(TESRegionObject* parent, REGION_OBJECT_FILE_DATA_OLD* data);   // constructor

    uint8_t pad08[0x40 - 0x08];
    TESRegionObjectList* m_children;    // 40
    uint8_t pad48[0x50 - 0x48];
};

// src: symbol map (TESRegionObjectList::Add)
class TESRegionObjectList
{
public:
    bool Add(TESRegionObject* object);
};

// src: reasoned name (the object behind DAT_1458cf080 + 0x1018 reports load progress)
class LoadProgressTarget
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
};

// src: reasoned name (the source object at +0x1018)
class LoadProgressSource
{
public:
    virtual void vf00();
    virtual LoadProgressTarget* vf01();
};

// src: reasoned name (the singleton behind DAT_1458cf080)
struct LoadProgressOwner
{
    uint8_t pad0000[0x1018];
    LoadProgressSource* m_source;   // 1018
};

extern LoadProgressOwner* DAT_1458cf080;

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects
{
public:
    virtual ~TESRegionDataObjects();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual TESRegionObjectList* GetObjectList();                 // slot 10
    virtual bool LoadRegionDataObjectsOld(TESFile* file);
};

// src: symbol map (TESRegionDataObjects::LoadRegionDataObjectsOld)
bool TESRegionDataObjects::LoadRegionDataObjectsOld(TESFile* file)
{
    if (!file || file->TESFile_GetTESChunk() != CHUNK_RDOB)
        return false;
    const uint32_t size = file->m_chunkSize;
    const uint32_t count = size / (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    const uint32_t remainder = size % (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    if (!count)
        return true;
    if (DAT_1458cf080 && DAT_1458cf080->m_source && DAT_1458cf080->m_source->vf01())
        DAT_1458cf080->m_source->vf01()->vf03a();
    if (remainder)
        return false;
    TESRegionObject::REGION_OBJECT_FILE_DATA_OLD* data = new TESRegionObject::REGION_OBJECT_FILE_DATA_OLD[count];
    file->TESFile_GetChunkData_2(data, size);
    TESRegionObject** objects = new TESRegionObject*[count];
    memset(objects, 0, count * 4);
    for (uint32_t i = 0; i < count; ++i) {
        TESRegionObject* parent;
        if (data[i].m_parentIndex >= 0) {
            parent = objects[data[i].m_parentIndex];
            if (!parent)
                continue;
        } else {
            parent = 0;
        }
        void* memory = GetMemoryManager().Allocate(sizeof(TESRegionObject), 0, false);
        TESRegionObject* object = memory ? static_cast<TESRegionObject*>(memory)->TESRegionObject_ctor_2(parent, &data[i]) : 0;
        objects[i] = object;
        if (object && object->vf02()) {
            if (parent)
                parent->m_children->Add(objects[i]);
            else {
                TESRegionObjectList* list = GetObjectList();
                list->Add(objects[i]);
            }
        } else {
            if (objects[i])
                delete objects[i];
            objects[i] = 0;
        }
    }
    GetMemoryManager().Deallocate(data, false);
    GetMemoryManager().Deallocate(objects, false);
    return true;
}
}   // namespace f4m_14028ec70

// @f4 0x14028ef00
// TESRegionDataObjects::LoadRegionDataObjects   tesregiondataobjects.cpp:195
namespace f4m_14028ef10 {
enum ChunkID
{
    CHUNK_RDOT = 0x544F4452,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (the game's global array operator)
void* operator new[](size_t size);

class TESRegionObjectList;

// src: symbol map (TESRegionObject)
class TESRegionObject
{
public:
    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA)
    struct REGION_OBJECT_FILE_DATA
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x34 - 0x06];
    };

    virtual ~TESRegionObject();
    virtual void vf01();
    virtual void* vf02();                                         // the placed object, if valid

    TESRegionObject* TESRegionObject_ctor(TESRegionObject* parent, REGION_OBJECT_FILE_DATA* data);   // constructor

    uint8_t pad08[0x40 - 0x08];
    TESRegionObjectList* m_children;    // 40
    uint8_t pad48[0x50 - 0x48];
};

// src: symbol map (TESRegionObjectList::Add)
class TESRegionObjectList
{
public:
    bool Add(TESRegionObject* object);
};

// src: reasoned name (the object behind DAT_1458cf080 + 0x1018 reports load progress)
class LoadProgressTarget
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
};

// src: reasoned name (the source object at +0x1018)
class LoadProgressSource
{
public:
    virtual void vf00();
    virtual LoadProgressTarget* vf01();
};

// src: reasoned name (the singleton behind DAT_1458cf080)
struct LoadProgressOwner
{
    uint8_t pad0000[0x1018];
    LoadProgressSource* m_source;   // 1018
};

extern LoadProgressOwner* DAT_1458cf080;

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects
{
public:
    virtual ~TESRegionDataObjects();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual TESRegionObjectList* GetObjectList();                 // slot 10
    virtual bool LoadRegionDataObjects(TESFile* file);
};

// src: symbol map (TESRegionDataObjects::LoadRegionDataObjects)
bool TESRegionDataObjects::LoadRegionDataObjects(TESFile* file)
{
    if (!file || file->TESFile_GetTESChunk() != CHUNK_RDOT)
        return false;
    const uint32_t size = file->m_chunkSize;
    const uint32_t count = size / (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA);
    const uint32_t remainder = size % (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA);
    if (!count)
        return true;
    if (DAT_1458cf080 && DAT_1458cf080->m_source && DAT_1458cf080->m_source->vf01())
        DAT_1458cf080->m_source->vf01()->vf03a();
    if (remainder)
        return false;
    TESRegionObject::REGION_OBJECT_FILE_DATA* data = new TESRegionObject::REGION_OBJECT_FILE_DATA[count];
    file->TESFile_GetChunkData_2(data, size);
    TESRegionObject** objects = new TESRegionObject*[count];
    memset(objects, 0, count * 4);
    for (uint32_t i = 0; i < count; ++i) {
        TESRegionObject* parent;
        if (data[i].m_parentIndex >= 0) {
            parent = objects[data[i].m_parentIndex];
            if (!parent)
                continue;
        } else {
            parent = 0;
        }
        void* memory = GetMemoryManager().Allocate(sizeof(TESRegionObject), 0, false);
        TESRegionObject* object = memory ? static_cast<TESRegionObject*>(memory)->TESRegionObject_ctor(parent, &data[i]) : 0;
        objects[i] = object;
        if (object && object->vf02()) {
            if (parent)
                parent->m_children->Add(objects[i]);
            else {
                TESRegionObjectList* list = GetObjectList();
                list->Add(objects[i]);
            }
        } else {
            if (objects[i])
                delete objects[i];
            objects[i] = 0;
        }
    }
    GetMemoryManager().Deallocate(data, false);
    GetMemoryManager().Deallocate(objects, false);
    return true;
}
}   // namespace f4m_14028ef10

// @f4 0x14028f190
// TESRegionDataObjects::Copy   tesregiondataobjects.cpp:369
namespace f4m_14028f1a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* TESRegionObjectList_Copy(void* source, int flags);

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor_2.
class TESRegionData_FUN_14028c4a0
{
public:
    TESRegionData_FUN_14028c4a0(const TESRegionData_FUN_14028c4a0& other) throw();
    virtual ~TESRegionData_FUN_14028c4a0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

class TESRegionDataObjects : public TESRegionData_FUN_14028c4a0
{
public:
    TESRegionDataObjects(const TESRegionDataObjects& other) throw() : TESRegionData_FUN_14028c4a0(other)
    {
        objects = TESRegionObjectList_Copy(other.objects, 0);
        flag = other.flag;
    }
    virtual ~TESRegionDataObjects();

    TESRegionData_FUN_14028c4a0* TESRegionDataObjects_Copy() const;

    void* objects;      // 0x10
    uint8_t flag;       // 0x18
};

TESRegionData_FUN_14028c4a0* TESRegionDataObjects::TESRegionDataObjects_Copy() const
{
    TESRegionDataObjects* copy = new TESRegionDataObjects(*this);
    return copy;
}
}   // namespace f4m_14028f1a0

// @f4 0x14028f230
// TESRegionDataObjects::Blend   tesregiondataobjects.cpp:379
namespace f4m_14028f240 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* TESRegionDataObjects_Blend(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028f240

// @f4 0x14028f4d0
// TESRegionDataObjects::Validate   tesregiondataobjects.cpp:460
namespace f4m_14028f4e0 {
class TESRegionDataObjects;

bool TESRegionDataObjects_Validate(const TESRegionDataObjects*)
{
    return true;
}
}   // namespace f4m_14028f4e0

// @f4 0x14028f4e0
// <lambda_16d23c2dc4d43923e7368d0f95e3affc>::<lambda_16d23c2dc4d43923e7368d0f95e3affc>   bsqueuedresourcecollection.h:216
namespace f4m_14028f4f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_16d23c2d_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14028f4f0

// @f4 0x14028f4f0
// <lambda_16d23c2dc4d43923e7368d0f95e3affc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14028f500 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_16d23c2d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028f500

// @f4 0x14028f580
// <lambda_53a00842def33e3e117a041f7db7a806>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14028f590 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_53a00842_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028f590

// @f4 0x14028f5a0
// <lambda_53a00842def33e3e117a041f7db7a806>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14028f5b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_53a00842(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028f5b0

// @f4 0x14028f5d0
// TESRegionDataObjects::`scalar deleting destructor'
namespace f4m_14028f5e0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142c6a288[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();
};

class TESRegionDataObjects;

void TESRegionData_dtor(TESRegionDataObjects* data);

class TESRegionDataObjects
{
public:
    const void* const* vtable;     // 00
    uint64_t unk08;                // 08
    TESRegionObjectList* objects;  // 10

    void* ScalarDeletingDestructor(unsigned int flags);
};

// Deletes the owned object list, runs the TESRegionData base destructor and frees the block when asked to.
void* TESRegionDataObjects::ScalarDeletingDestructor(unsigned int flags)  // src: RTTI
{
    vtable = DAT_142c6a288;
    delete objects;
    TESRegionData_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14028f5e0

// @f4 0x14028f660
// TESRegionDataObjects::GetGeneratedObjects   tesregiondataobjects.h:60
namespace f4m_14028f670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int TESRegionDataObjects_GetGeneratedObjects(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14028f670

// @f4 0x14028f670
// TESRegionDataObjects::GetID   tesregiondataobjects.h:55
namespace f4m_14028f680 {
class TESRegionDataObjects;

unsigned int TESRegionDataObjects_GetID(const TESRegionDataObjects*)
{
    return 0x2u;
}
}   // namespace f4m_14028f680

// @f4 0x14028f680
// TESRegionDataObjects::GetObjectList   tesregiondataobjects.h:59
namespace f4m_14028f690 {
struct Object_14028f690
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t TESRegionDataObjects_GetObjectList(const Object_14028f690* object)
{
    return object->value;
}
}   // namespace f4m_14028f690

// @f4 0x14028f690
// TESRegionDataObjects::SetGeneratedObjects   tesregiondataobjects.h:61
namespace f4m_14028f6a0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14028f6a0 {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionDataObjects_SetGeneratedObjects(Owner_14028f6a0* p, bool value) { p->value = value; }
}   // namespace f4m_14028f6a0
