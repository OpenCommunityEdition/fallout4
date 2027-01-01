#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1407234f0
// TESFollowPackageData::TESFollowPackageData   packagedatafollow.cpp:37
namespace f4m_140723500 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142cfc308[];

Object* TESFollowPackageData_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cfc308;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140723500

// @f4 0x140723510
// TESFollowPackageData::TESFollowPackageData   packagedatafollow.cpp:43
namespace f4m_140723520 {
class TESFollowPackageData {
public:
    TESFollowPackageData(float v)
    {
        value = v;
        field08 = 0;
    }
    virtual void Reset() {}
    uint64_t field08;
    float value;
};

TESFollowPackageData* TESFollowPackageData_ctor_2(TESFollowPackageData* rcx, int32_t edx)
{
    __assume(rcx != 0);
    float v = *(float*)&edx;
    new (rcx) TESFollowPackageData(v);
    return rcx;
}
}   // namespace f4m_140723520

// @f4 0x140723580
// TESFollowPackageData::Copy   packagedatafollow.cpp:56
namespace f4m_140723590 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class PackageTarget {
public:
    virtual ~PackageTarget();

    PackageTarget* PackageLocation_ctor();
    void PackageLocation_Copy(PackageTarget* source, bool flag);
};

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESFollowPackageData : public TESPackageData {
public:
    void TESFollowPackageData_Copy(TESPackageData* other);

    PackageTarget* target;
    uint32_t distance;
};

// Copies another follow package's data.
void TESFollowPackageData::TESFollowPackageData_Copy(TESPackageData* other) {
    TESFollowPackageData* source = dynamic_cast<TESFollowPackageData*>(other);
    if (source) {
        distance = source->distance;
        if (target) {
            delete target;
            target = 0;
        }
        if (source->target) {
            void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
            target = memory ? static_cast<PackageTarget*>(memory)->PackageLocation_ctor() : 0;
            target->PackageLocation_Copy(source->target, false);
        }
    }
}
}   // namespace f4m_140723590

// @f4 0x1407236d0
// TESFollowPackageData::InitItem   packagedatafollow.cpp:99
namespace f4m_1407236e0 {
// src: RTTI .?AVTESFollowPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESFollowPackageData {
public:
    virtual void TESFollowPackageData_InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESFollowPackageData::TESFollowPackageData_InitItem()
{
}
}   // namespace f4m_1407236e0

// @f4 0x1407236e0
// TESFollowPackageData::SaveGame   packagedatafollow.cpp:147
namespace f4m_1407236f0 {
// src: PC_PDB_2019 0x1407236f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame); a private stand-in until include/ has it
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (base, members, SaveGame)
class TESFollowPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pStartLocation;
    float fTriggerRadius;
};

// Saves the trigger radius, whether there is a start location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESFollowPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&fTriggerRadius, sizeof(fTriggerRadius), 0);
    bool bhasLocation = pStartLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pStartLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1407236f0

// @f4 0x140723790
// TESFollowPackageData::LoadGame   packagedatafollow.cpp:158
namespace f4m_1407237a0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SaveStream;
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* buffer, uint32_t size, uint32_t count);

struct LoadedData;
LoadedData* PackageLocation_ctor(void* memory);
void PackageLocation_LoadGame(LoadedData* data, SaveStream* stream);

struct DataOwner {
    void TESFollowPackageData_LoadGame(SaveStream* stream);

    uint64_t unk00;
    LoadedData* data;
    uint32_t value;
};

// Loads the value and, when present, the attached data.
void DataOwner::TESFollowPackageData_LoadGame(SaveStream* stream) {
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
    bool present = false;
    BGSLoadGameBuffer_LoadDataEndian(stream, &present, 1, 1);
    if (present) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        LoadedData* loaded = memory ? PackageLocation_ctor(memory) : 0;
        data = loaded;
        PackageLocation_LoadGame(loaded, stream);
    }
}
}   // namespace f4m_1407237a0

// @f4 0x140723830
// TESFollowPackageData::`scalar deleting destructor'
namespace f4m_140723840 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfc048[];
extern unsigned char DAT_142cfc308[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESFollowPackageData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfc308;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = DAT_142cfc048;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140723840
