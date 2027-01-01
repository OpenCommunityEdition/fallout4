#include "f4_common.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d092f0
// BGSSaveFormBuffer::BGSSaveFormBuffer   bgssaveformbuffer.cpp:19
namespace f4m_140d09300 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

class BGSSaveGameBuffer {
    char* buffer;
    uint32_t capacity;
    uint32_t size;

public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

#pragma pack(push, 1)
struct BGSNumericIDIndex {
    uint8_t bytes[3];

    BGSNumericIDIndex()
    {
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
    }
};

struct BGSSaveLoadFormInfo {
    uint8_t typeAndSize;
    uint8_t version;
};

struct BGSSaveLoadFormHeader {
    BGSNumericIDIndex formID;
    struct {
        uint32_t changeFlags;
        BGSSaveLoadFormInfo formInfo;
    } changeData;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    BGSSaveLoadFormHeader header;
    TESObjectREFR* reference;

public:
    BGSSaveFormBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

// src: PC_PDB_2019 0x140d09300
BGSSaveFormBuffer::BGSSaveFormBuffer()
{
    std::memset(&header.changeData, 0, sizeof(header.changeData));
    reference = nullptr;
}
}   // namespace f4m_140d09300

// @f4 0x140d09500
// BGSSaveFormBuffer::SetHeader   bgssaveformbuffer.cpp:78
namespace f4m_140d09510 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

enum ENUM_FORM_ID;
class TESForm;

class BGSChangeFlags
{
public:
    uint32_t value;
};

class BGSNumericIDIndex
{
public:
    void SetNumericID(unsigned int id);
};

class BGSSaveLoadFormInfo
{
public:
    void SetFormType(ENUM_FORM_ID type);
};

class BGSSaveLoadFormHeader
{
public:
    BGSNumericIDIndex NumericIDIndex;
    uint8_t unknown001[2];
    BGSChangeFlags ChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    uint8_t Version;
};

class BGSSaveGameBuffer
{
public:
    uint8_t unknown000[0x18];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[7];
    TESForm* pForm;
};


void BGSSaveFormBuffer_SetHeader(BGSSaveFormBuffer* object, unsigned int formID, BGSChangeFlags changeFlags, ENUM_FORM_ID formType, uint8_t version)
{
    object->Header.NumericIDIndex.SetNumericID(formID);
    object->Header.ChangeFlags = changeFlags;
    object->Header.FormInfo.SetFormType(formType);
    object->Header.Version = version;
}
}   // namespace f4m_140d09510

// @f4 0x140d09550
// BGSSaveFormBuffer::GetReference   bgssaveformbuffer.cpp:94
namespace f4m_140d09560 {
// The saved form as a reference: the buffer's form, asked whether it is a reference (none: null).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
};

// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* unknown008();
    virtual TESObjectREFR* BGSSaveFormBuffer_GetReference();
};

TESObjectREFR* BGSSaveFormBuffer::BGSSaveFormBuffer_GetReference()
{
    TESForm* form = unknown008();
    return form ? form->IsReference() : NULL;
}
}   // namespace f4m_140d09560

// @f4 0x140d09580
// BGSSaveFormBuffer::GetActor   bgssaveformbuffer.cpp:101
namespace f4m_140d09590 {
// The saved form as an actor: the buffer's reference when it is an actor (ACHR), otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: RTTI (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
};

// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* unknown008();
    virtual TESObjectREFR* BGSSaveFormBuffer_GetReference();   // the saved form as a reference
    virtual Actor* BGSSaveFormBuffer_GetActor();
};

Actor* BGSSaveFormBuffer::BGSSaveFormBuffer_GetActor()
{
    TESObjectREFR* reference = BGSSaveFormBuffer_GetReference();
    if (reference)
        return reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return NULL;
}
}   // namespace f4m_140d09590

// @f4 0x140d095b0
// BGSSaveFormBuffer::GetOverhead   bgssaveformbuffer.cpp:87
namespace f4m_140d095c0 {
uint64_t GetSizeTypeForSize(uint32_t);
uint64_t GetSizeTypeSize(uint32_t);

uint64_t BGSSaveFormBuffer_GetOverhead(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint64_t callResult1 = GetSizeTypeForSize(value1);
    const uint64_t callResult2 = GetSizeTypeSize(static_cast<uint32_t>(callResult1));
    return (static_cast<uint64_t>((static_cast<uint32_t>(callResult2) + static_cast<uint32_t>(callResult2))) + 9);
}
}   // namespace f4m_140d095c0

// @f4 0x140d095f0
// <lambda_27f9a86c3f472705e9d5ccd94e06d1e1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d09600 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27f9a86c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d09600

// @f4 0x140d09670
// <lambda_b4e33fd6d2efad7da1985466e5ae8e45>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d09680 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b4e33fd6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d09680

// @f4 0x140d09700
// <lambda_549648c1add07512ec7dc20b47605a89>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d09710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d09710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d09710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d09710* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d09710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_549648c1_op_call(void* context, Entry140d09710** item)
{
    EntryManager140d09710* manager = DAT_1438ccfd0;
    Entry140d09710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d09710

// @f4 0x140d09750
// <lambda_549648c1add07512ec7dc20b47605a89>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d09760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_549648c1(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d09760

// @f4 0x140d097d0
// <lambda_8eea840d93f7f8490a462869db4ee0c3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d097e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8eea840d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d097e0

// @f4 0x140d097f0
// <lambda_8eea840d93f7f8490a462869db4ee0c3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d09800 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8eea840d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d09800

// @f4 0x140d09820
// BGSSaveFormBuffer::`scalar deleting destructor'
namespace f4m_140d09830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSSaveGameBuffer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveFormBuffer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSSaveGameBuffer_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d09830

// @f4 0x140d09880
// BGSSaveFormBuffer::GetForm   bgssaveformbuffer.h:47
namespace f4m_140d09890 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BGSSaveFormBuffer_GetForm(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140d09890

// @f4 0x140d09890
// BGSSaveLoadFormInfo::SetSizeType   bgssaveloadstructs.h:63
namespace f4m_140d098a0 {
struct Flags_140d098a0
{
    unsigned char lower : 6;
    unsigned char upper : 2;
};

// src: reasoned - assigns the upper two bits while preserving the lower six.
void SetUpperTwoBits(Flags_140d098a0* flags, unsigned char value)
{
    flags->upper = value;
}
}   // namespace f4m_140d098a0

// @f4 0x142a9dc70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9dc80 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9dc80

// @f4 0x142a9dc80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9dc90 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9dc90

// @f4 0x142a9dc90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9dca0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9dca0

// @f4 0x142bd8af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8b00

// @f4 0x142bd8b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8b10
