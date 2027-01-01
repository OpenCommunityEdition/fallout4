#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14071fa10
// TESAmbushPackageData::TESAmbushPackageData   packagedataambush.cpp:30
namespace f4m_14071fa20 {
extern void* DAT_142cfc080[];

void** TESAmbushPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc080;
	return apThis;
}
}   // namespace f4m_14071fa20

// @f4 0x14071fa70
// TESAmbushPackageData::Copy   packagedataambush.cpp:41
namespace f4m_14071fa80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_143743150[];
extern unsigned char DAT_1438cc980[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* RTDynamicCast(void*, int, void*, void*, int);

void TESAmbushPackageData_Copy(Object* apArg1, void* apArg2)
{
    Object3* result = (Object3*)(RTDynamicCast(apArg2, 0, DAT_143743128, DAT_143743150, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value6 = result5;
            }
            apArg1->m8 = (Object2*)value6;
            PackageLocation_Copy(value6, result->m8, 0);
            value8 = value6;
        }
        value9 = value8;
    }
}
}   // namespace f4m_14071fa80

// @f4 0x14071fb40
// TESAmbushPackageData::Compare   packagedataambush.cpp:60
namespace f4m_14071fb50 {
// Compares this ambush package data with another package data: they differ when the other is not ambush data, when
// only one has data at +8, or when PackageLocation_Compare says the two differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The object at +8 of an ambush package data (its type is not named by an allowed source)
class AmbushPackageData008
{
public:
    bool PackageLocation_Compare(const AmbushPackageData008* other) const;   // whether the two differ
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESAmbushPackageData; TESPackageData first); its field is named by its offset
class TESAmbushPackageData : public TESPackageData
{
public:
    bool TESAmbushPackageData_Compare(TESPackageData* other);   // TESPackageData slot 02 of the symbol map's TESAmbushPackageData vtable

    AmbushPackageData008* unknown008;   // 08
};

bool TESAmbushPackageData::TESAmbushPackageData_Compare(TESPackageData* other)
{
    TESAmbushPackageData* ambush = dynamic_cast<TESAmbushPackageData*>(other);
    if (!ambush)
        return true;
    if (unknown008)
    {
        if (unknown008->PackageLocation_Compare(ambush->unknown008))
            return true;
    }
    else if (ambush->unknown008)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14071fb50

// @f4 0x14071fbb0
// TESAmbushPackageData::InitItem   packagedataambush.cpp:80
namespace f4m_14071fbc0 {
// src: RTTI .?AVTESAmbushPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESAmbushPackageData {
public:
    virtual void TESAmbushPackageData_InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESAmbushPackageData::TESAmbushPackageData_InitItem()
{
}
}   // namespace f4m_14071fbc0

// @f4 0x14071fbc0
// TESAmbushPackageData::SaveGame   packagedataambush.cpp:119
namespace f4m_14071fbd0 {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESAmbushPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pAmbushLocation;
};

// src: PC_PDB_2019 0x14071fbd0
void TESAmbushPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pAmbushLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pAmbushLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14071fbd0

// @f4 0x14071fc40
// TESAmbushPackageData::LoadGame   packagedataambush.cpp:129
namespace f4m_14071fc50 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* source, void* destination, uint32_t size, uint32_t count);
extern "C" void* PackageLocation_ctor(void* object);
extern "C" void PackageLocation_LoadGame(void* object, void* source);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The object receiving the new element.  src: reasoned name
struct Holder
{
    uint8_t m_auGap00[8];
    void* m_pField08;  // 0x08
};

// src: reasoned name — creates the element when the source byte is set.
void TESAmbushPackageData_LoadGame(Holder* self, void* source)
{
    uint8_t value = 0;
    BGSLoadGameBuffer_LoadDataEndian(source, &value, 1, 1);

    if (value == 0)
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* object = ((MemoryManager*)DAT_1438cc980)->Allocate(0x20, 0, false);
    if (object)
        object = PackageLocation_ctor(object);

    self->m_pField08 = object;
    PackageLocation_LoadGame(object, source);
}
}   // namespace f4m_14071fc50

// @f4 0x14071fcf0
// TESAmbushPackageData::`scalar deleting destructor'
namespace f4m_14071fd00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Polymorphic object owned by the package data.
class OwnedData
{
public:
    virtual ~OwnedData();
};

// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}
};

// Ambush package data; owns one data object.
class TESAmbushPackageData : public TESPackageData
{
public:
    ~TESAmbushPackageData() throw() { delete data; }

    TESAmbushPackageData* TESAmbushPackageData_scalar_deleting_destructor(uint32_t flags);

    OwnedData* data;  // 0x08
};

// Deleting destructor: destroys the object and frees it when asked to.
TESAmbushPackageData* TESAmbushPackageData::TESAmbushPackageData_scalar_deleting_destructor(uint32_t flags)
{
    this->TESAmbushPackageData::~TESAmbushPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14071fd00

// @f4 0x14071fd70
// TESPackageData::`scalar deleting destructor'
namespace f4m_14071fd80 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}

    TESPackageData* TESPackageData_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
TESPackageData* TESPackageData::TESPackageData_scalar_deleting_destructor(uint32_t flags)
{
    this->TESPackageData::~TESPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14071fd80

// @f4 0x14071fdc0
// TESPackageData::Compare   packagedata.h:42
namespace f4m_14071fdd0 {
class TESPackageData;

bool TESPackageData_Compare(const TESPackageData*)
{
    return true;
}
}   // namespace f4m_14071fdd0

// @f4 0x14071fdd0
// TESPackageData::Copy   packagedata.h:41
namespace f4m_14071fde0 {
// Does nothing (an empty override or callback).
void TESPackageData_Copy()
{
}
}   // namespace f4m_14071fde0

// @f4 0x14071fde0
// TESPackageData::InitItem   packagedata.h:44
namespace f4m_14071fdf0 {
// Does nothing (an empty override or callback).
void TESPackageData_InitItem()
{
}
}   // namespace f4m_14071fdf0

// @f4 0x14071fdf0
// TESPackageData::LoadGame   packagedata.h:54
namespace f4m_14071fe00 {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void TESPackageData_SaveGame();  // vtable slot 4
    virtual void TESPackageData_LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::TESPackageData_LoadGame()
{
}
}   // namespace f4m_14071fe00

// @f4 0x14071fe00
// TESPackageData::SaveGame   packagedata.h:53
namespace f4m_14071fe10 {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void TESPackageData_SaveGame();  // vtable slot 4
    virtual void TESPackageData_LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::TESPackageData_SaveGame()
{
}
}   // namespace f4m_14071fe10
