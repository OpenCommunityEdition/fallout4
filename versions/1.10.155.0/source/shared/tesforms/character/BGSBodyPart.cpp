#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14055b7c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14055b7d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14055b7d0

// @f4 0x14055b7e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14055b7f0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14055b7f0

// @f4 0x14055b820
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14055b830 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14055b830

// @f4 0x14055b830
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14055b840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055b840

// @f4 0x14055b880
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055b890 {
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
}   // namespace f4m_14055b890

// @f4 0x14055b960
// PART_DATA::Initialize   bgsbodypart.cpp:74
namespace f4m_14055b970 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
class ActorValueInfo;
class BGSArtObject;

struct PART_DATA
{
    float fDamageMult;
    BGSDebris* pExplosionGenericDebris;
    BGSExplosion* pExplosion;
    float fExplosionGenericDebrisScale;
    BGSDebris* pDismemberGenericDebris;
    BGSExplosion* pDismemberExplosion;
    float fDismemberGenericDebrisScale;
    BGSDebris* pOnCrippleGenericDebris;
    BGSExplosion* pOnCrippleExplosion;
    float fOnCrippleGenericDebrisScale;
    NiPoint3 kGoreTranslate;
    NiPoint3 kGoreRotate;
    BGSImpactDataSet* pDismemberImpactDataSet;
    BGSImpactDataSet* pExplosionImpactDataSet;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    ActorValueInfo* pActorValue;
    BGSArtObject* pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags;
    unsigned char cType;
    unsigned char cHealthPercent;
    unsigned char cToHitChance;
    unsigned char cExplosionChance;
    unsigned char ucNonLethalDismembermentChance;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    unsigned char cOnCrippleDecalCount;
    unsigned char cExplosionDecalCount;
    unsigned char cGeometrySegmentIndex;

    void Initialize();
};

// src: PC_PDB_2019 0x14055b970
void PART_DATA::Initialize()
{
    fDamageMult = 1.0f;
    pExplosionGenericDebris = 0;
    pExplosion = 0;
    fExplosionGenericDebrisScale = 1.0f;
    pDismemberGenericDebris = 0;
    pDismemberExplosion = 0;
    fDismemberGenericDebrisScale = 1.0f;
    pOnCrippleGenericDebris = 0;
    pOnCrippleExplosion = 0;
    fOnCrippleGenericDebrisScale = 1.0f;
    kGoreTranslate = NiPoint3_ZERO;
    kGoreRotate = NiPoint3_ZERO;
    pDismemberImpactDataSet = 0;
    pExplosionImpactDataSet = 0;
    pOnCrippleImpactDataSet = 0;
    fExplosionSpecialDebrisScale = 1.0f;
    cFlags = 0;
    cType = 0xff;
    cHealthPercent = 5;
    cToHitChance = 100;
    pActorValue = 0;
    pArtObject = 0;
    cExplosionChance = 0;
    ucNonLethalDismembermentChance = 0;
    cDismemberGenericDebrisCount = 0;
    cOnCrippleGenericDebrisCount = 0;
    cExplosionGenericDebrisCount = 0;
    cDismemberDecalCount = 0;
    cOnCrippleDecalCount = 0;
    cExplosionDecalCount = 0;
    cGeometrySegmentIndex = 0;
}
}   // namespace f4m_14055b970

// @f4 0x14055ba30
// PART_DATA::LoadFrom   bgsbodypart.cpp:111
namespace f4m_14055ba40 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t header;
    uint64_t headerForms[2];
    uint32_t type;
    uint64_t typeForms[2];
    uint32_t kind;
    uint64_t extraForms[2];
    uint32_t extendedState;
    uint32_t attributes[6];
    uint64_t relatedForms[2];
    uint64_t additionalForm, primaryForm, secondaryForm;
    uint32_t state;
    unsigned char flags[13];

    void PART_DATA_LoadFrom(SavedRecordReader* reader);
};

void SavedRecord::PART_DATA_LoadFrom(SavedRecordReader* reader) {
    uint32_t headerID = 0;
    uint32_t secondHeaderID = 0;
    uint32_t typeID = 0;
    uint32_t secondTypeID = 0;
    uint32_t relatedID = 0;
    uint32_t secondRelatedID = 0;
    uint32_t primaryID = 0;
    uint32_t secondaryID = 0;
    uint32_t extraID = 0;
    uint32_t secondExtraID = 0;
    uint32_t additionalID = 0;
    reader->ReadBytes(&header, 4);
    reader->ReadBytes(&headerID, 4);
    reader->ReadBytes(&secondHeaderID, 4);
    reader->ReadBytes(&type, 4);
    reader->ReadBytes(&typeID, 4);
    reader->ReadBytes(&secondTypeID, 4);
    reader->ReadBytes(&kind, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&relatedID, 4);
    reader->ReadBytes(&secondRelatedID, 4);
    reader->ReadBytes(&state, 4);
    reader->ReadBytes(&flags[0], 1);
    reader->ReadBytes(&flags[1], 1);
    reader->ReadBytes(&flags[2], 1);
    reader->ReadBytes(&primaryID, 4);
    reader->ReadBytes(&flags[3], 1);
    reader->ReadBytes(&flags[4], 1);
    if (reader->version >= 100)
        reader->ReadBytes(&flags[5], 1);
    reader->ReadBytes(&flags[6], 1);
    reader->ReadBytes(&flags[8], 1);
    reader->ReadBytes(&flags[9], 1);
    reader->ReadBytes(&flags[11], 1);
    reader->ReadBytes(&flags[12], 1);
    if (reader->version >= 95) {
        reader->ReadBytes(&secondaryID, 4);
        reader->ReadBytes(&extraID, 4);
        reader->ReadBytes(&secondExtraID, 4);
        reader->ReadBytes(&additionalID, 4);
        reader->ReadBytes(&extendedState, 4);
        reader->ReadBytes(&flags[7], 1);
        reader->ReadBytes(&flags[10], 1);
    }
    headerForms[0] = headerID;
    headerForms[1] = secondHeaderID;
    typeForms[0] = typeID;
    typeForms[1] = secondTypeID;
    relatedForms[0] = relatedID;
    relatedForms[1] = secondRelatedID;
    primaryForm = primaryID;
    secondaryForm = secondaryID;
    extraForms[0] = extraID;
    extraForms[1] = secondExtraID;
    additionalForm = additionalID;
}
}   // namespace f4m_14055ba40

// @f4 0x14055c1a0
// BGSBodyPart::~BGSBodyPart   bgsbodypart.cpp:185
namespace f4m_14055c1b0 {
// src: RTTI
struct BSFixedString {
    ~BSFixedString();
    uint64_t unk00;                      
};

void TESModel_dtor(void* obj);
void BSFixedStringCS_dtor(void* obj);

struct Sub_14055c1b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    uint64_t data08;                     
    uint64_t data10;                     
    uint64_t data18;                     
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unka0;                      
    uint64_t unka8;                      
    uint64_t unkb0;                      
    uint64_t unkb8;                      
    uint64_t unkc0;                      
    uint64_t unkc8;                      
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
};

struct Owner_14055c1b0 {
    BSFixedString str00;                 
    BSFixedString str08;                 
    BSFixedString str10;                 
    BSFixedString str18;                 
    BSFixedString str20;                 
    BSFixedString str28;                 
    BSFixedString str30;                 
    BSFixedString str38;                 
    uint64_t unk40;                      
    BSFixedString str48;                 
    Sub_14055c1b0 sub;                   
};

void BGSBodyPart_dtor(Owner_14055c1b0* self)
{
    self->sub.unk18();
    self->sub.unkf0 = 0;
    self->sub.unkf8 = 0;
    TESModel_dtor(&self->sub);
    self->str48.~BSFixedString();
    BSFixedStringCS_dtor(&self->unk40);
    self->str38.~BSFixedString();
    self->str30.~BSFixedString();
    self->str28.~BSFixedString();
    self->str20.~BSFixedString();
    self->str18.~BSFixedString();
    self->str10.~BSFixedString();
    self->str08.~BSFixedString();
    self->str00.~BSFixedString();
}
}   // namespace f4m_14055c1b0

// @f4 0x14055c240
// BGSBodyPart::InitializeData   bgsbodypart.cpp:191
namespace f4m_14055c250 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
    uint8_t unknown058[0xd0];
    void* unknown128;
    void* unknown130;
    void* unknown138;
    void* unknown140;
    void* unknown148;
};

void BGSBodyPart_InitializeData(Object* object)
{
    object->unknown050.unknown010();
    object->unknown130 = nullptr;
    object->unknown138 = nullptr;
    object->unknown128 = nullptr;
    object->unknown140 = nullptr;
    object->unknown148 = nullptr;
}
}   // namespace f4m_14055c250

// @f4 0x14055c290
// BGSBodyPart::ClearData   bgsbodypart.cpp:207
namespace f4m_14055c2a0 {
// The sub-object's vtable; slot 3 is called here.  src: reasoned name
struct SubVtbl
{
    void* m_pad00[3];
    void (*slot3)(void* self);   // +0x18
};

// The polymorphic sub-object at +0x50.  src: reasoned name
struct Sub
{
    SubVtbl* m_pVtable;   // +0x00
};

// The object holding the sub-object and two pointers.  src: reasoned name
struct Object
{
    uint8_t pad000[0x50];
    Sub     sub;        // +0x50
    uint8_t pad058[0xe8];
    uint64_t field140;  // +0x140
    uint64_t field148;  // +0x148
};

// Calls the sub-object's slot and clears two pointers.  src: reasoned name
void BGSBodyPart_ClearData(Object* self)
{
    self->sub.m_pVtable->slot3(&self->sub);
    self->field140 = 0;
    self->field148 = 0;
}
}   // namespace f4m_14055c2a0

// @f4 0x14055cad0
// BGSBodyPart::InitItem   bgsbodypart.cpp:217
namespace f4m_14055cae0 {
class BGSExplosion : public TESForm {};
class BGSDebris : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSMaterialType : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class ActorValueInfo : public TESForm {};

struct PluginFile;
struct FormSource {
    void* formTable;
    void* files;
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
};

PluginFile* TESForm_GetFile(FormSource* source, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, const PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);

// Before the record is linked, each reference holds a file-local form ID.
template<class Form>
union FormReference {
    uint32_t id;
    Form* form;

    void Resolve(FormSource* source, uint32_t& formID) {
        formID = id;
        if (formID) {
            TESForm_AddCompileIndex(&formID, TESForm_GetFile(source, -1));
            form = dynamic_cast<Form*>(TESForm_GetFormByNumericID(formID));
        }
    }
};

struct DestructionEffect {
    FormReference<BGSDebris> debris;
    FormReference<BGSExplosion> explosion;
    uint64_t settings;
};

struct BodyPart {
    unsigned char modelAndNodes[0x88];
    DestructionEffect effects[3];
    unsigned char damageSettings[0x18];
    FormReference<BGSImpactDataSet> impactSets[3];
    FormReference<ActorValueInfo> healthValue;
    FormReference<BGSArtObject> hitArt;
    unsigned char artSettings[0x18];
    FormReference<BGSArtObject> replacementArt;
    FormReference<BGSMaterialType> materials[2];
    FormReference<BGSTextureSet> textures[2];
};

void BGSBodyPart_InitItem(BodyPart* part, FormSource* source)
{
    if (!source || source->IsDeleted())
        return;
    uint32_t formID;
    part->effects[0].explosion.Resolve(source, formID);
    part->effects[0].debris.Resolve(source, formID);
    part->effects[1].explosion.Resolve(source, formID);
    part->effects[2].explosion.Resolve(source, formID);
    part->effects[1].debris.Resolve(source, formID);
    part->impactSets[0].Resolve(source, formID);
    part->effects[2].debris.Resolve(source, formID);
    part->impactSets[2].Resolve(source, formID);
    part->impactSets[1].Resolve(source, formID);
    part->materials[0].Resolve(source, formID);
    part->materials[1].Resolve(source, formID);
    part->replacementArt.Resolve(source, formID);
    part->textures[0].Resolve(source, formID);
    part->textures[1].Resolve(source, formID);
    part->healthValue.Resolve(source, formID);
    part->hitArt.Resolve(source, formID);
}
}   // namespace f4m_14055cae0

// @f4 0x14055d020
// BGSBodyPart::IsDamageable   bgsbodypart.cpp:694
namespace f4m_14055d030 {
struct UnknownData
{
    uint8_t unknown000[0x170];
    uint32_t unknown170;
};

struct ObjectData
{
    uint8_t unknown000[0x100];
    UnknownData* unknown100;
};

bool BGSBodyPart_IsDamageable(ObjectData* object)
{
    UnknownData* data = object->unknown100;
    bool result = false;
    if (data != nullptr && data->unknown170 == 5)
        result = true;
    return result;
}
}   // namespace f4m_14055d030

// @f4 0x14055d050
// BGSBodyPart::HideLimb   bgsbodypart.cpp:766
namespace f4m_14055d060 {
void BSVisit_TraverseScenegraphGeometries(void* object, uint8_t** valuePtr);

void BGSBodyPart_HideLimb(uint8_t value, void* object)
{
    if (object != nullptr)
    {
        uint8_t* valuePtr = &value;
        BSVisit_TraverseScenegraphGeometries(object, &valuePtr);
    }
}
}   // namespace f4m_14055d060

// @f4 0x14055d090
// BGSBodyPart::HideOnCrippleGeometry   bgsbodypart.cpp:793
namespace f4m_14055d0a0 {
// The wrapper carrying the value pointer.  src: reasoned name
struct ValueRef {
    const uint32_t* m_pValue;   // +0x00
};

// Runs the operation on the object with the value.  src: traced callee
extern "C" void BSVisit_TraverseScenegraphGeometries_2(void* pObject, ValueRef* pRef);

// Runs the operation when the object is present.  src: reasoned name
void BGSBodyPart_HideOnCrippleGeometry(uint32_t uValue, void* pObject)
{
    if (pObject == NULL)
        return;

    ValueRef ref;
    ref.m_pValue = &uValue;

    BSVisit_TraverseScenegraphGeometries_2(pObject, &ref);
}
}   // namespace f4m_14055d0a0

// @f4 0x14055d0d0
// BGSBodyPart::ShowLimb   bgsbodypart.cpp:869
namespace f4m_14055d0e0 {
void BSVisit_TraverseScenegraphGeometries_3(void* object, uint8_t** valuePtr);

void BGSBodyPart_ShowLimb(uint8_t value, void* object)
{
    if (object != nullptr)
    {
        uint8_t* valuePtr = &value;
        BSVisit_TraverseScenegraphGeometries_3(object, &valuePtr);
    }
}
}   // namespace f4m_14055d0e0

// @f4 0x14055d110
// BGSBodyPart::HideShowMeatcap   bgsbodypart.cpp:900
namespace f4m_14055d120 {
struct Target_14055d120 { char pad[8]; };

void BSVisit_TraverseScenegraphGeometries_4(Target_14055d120* self, void** args);

void BGSBodyPart_HideShowMeatcap(Target_14055d120* self, uint32_t a, uint32_t b, uint8_t c, uint64_t d)
{
    if (self) {
        void* args[4] = { &a, &b, &c, &d };
        BSVisit_TraverseScenegraphGeometries_4(self, args);
    }
}
}   // namespace f4m_14055d120

// @f4 0x14055d2e0
// BGSBodyPart::QueueModels   bgsbodypart.cpp:712
namespace f4m_14055d2f0 {
typedef void vcall_t(uint8_t *, uint8_t *, uint32_t, uint8_t *, uint8_t *);

class TESModel;
namespace BSModelDB {
namespace DBTraits {
struct ArgsType;
}
}
namespace TESModelDB {
class TESQueuedHandles;
}
void BGSBodyPart_QueueModels(uint8_t *self, uint8_t *a1,uint32_t a2,uint8_t *a3);
namespace TESModelDB {
class TESQueuedHandles {
public:
    void AddRequest(TESModel *, BSModelDB::DBTraits::ArgsType const &);
};
}

uint8_t * BSAutoQueuedResourceCollection_op_arrow(uint8_t *);

void BGSBodyPart_QueueModels(uint8_t *self, uint8_t *a1,uint32_t a2,uint8_t *a3)
{
    int64_t v1;
    uint32_t v2;
    uint8_t *v3;
    int64_t *v4;
    struct { uint32_t f0; uint32_t f4; uint8_t f1; } m_s18;

    v2 = ((BSFixedString *)((uint8_t *)(self + 0x58)))->QLength();
    if (v2 != 0) {
        m_s18.f0 = 1;
        m_s18.f4 = 0;
        m_s18.f1 = m_s18.f1 & 0xed | 0x2d;
        v3 = BSAutoQueuedResourceCollection_op_arrow(a1);
        ((TESModelDB::TESQueuedHandles *)(*(uint8_t **)v3))->AddRequest((TESModel *)((uint8_t *)(self + 0x50)), *(BSModelDB::DBTraits::ArgsType const *)((uint8_t *)&m_s18.f0));
    }
    v1 = *(int64_t *)(self + 0x88);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    if (*(int64_t *)(self + 0x90) != 0) {
        v4 = (int64_t *)(*(int64_t *)(self + 0x90) + 0xc0);
        (*(vcall_t **)(*v4 + 0x38))((uint8_t *)(v4),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xa0);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    if (*(int64_t *)(self + 0xa8) != 0) {
        v4 = (int64_t *)(*(int64_t *)(self + 0xa8) + 0xc0);
        (*(vcall_t **)(*v4 + 0x38))((uint8_t *)(v4),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xe8);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xf0);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    return;
}
}   // namespace f4m_14055d2f0

// @f4 0x14055d450
// BGSBodyPart::TestHavokLayer   bgsbodypart.cpp:736
namespace f4m_14055d460 {
class Provider
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* GetResource();    // 0x38
    uint8_t state[8];               // 0x8
};

void BGSDebris_TestHavokLayer(void* p);
void BGSDebris_TestHavokLayer_2(void* p);
void BGSExplosion_TestHavokLayer(void* p);
void BGSImpactDataSet_TestHavokLayer(void* p);
int BSFixedString_QLength(void* p);

struct Object_14055d460
{
    uint8_t pad[0x50];
    Provider provider;      // 0x50
    uint8_t pad58[0x30 - 8];
    void* a;                // 0x88
    void* b;                // 0x90
    uint8_t pad98[8];
    void* c;                // 0xa0
    void* d;                // 0xa8
    uint8_t padb0[0x38];
    void* e;                // 0xe8
    void* f;                // 0xf0

    void BGSBodyPart_TestHavokLayer();
};

void Object_14055d460::BGSBodyPart_TestHavokLayer()
{
    if (BSFixedString_QLength(provider.state))
        BGSDebris_TestHavokLayer_2(provider.GetResource());
    if (a)
        BGSDebris_TestHavokLayer(a);
    if (b)
        BGSExplosion_TestHavokLayer(b);
    if (c)
        BGSDebris_TestHavokLayer(c);
    if (d)
        BGSExplosion_TestHavokLayer(d);
    if (e)
        BGSImpactDataSet_TestHavokLayer(e);
    if (f)
        BGSImpactDataSet_TestHavokLayer(f);
}
}   // namespace f4m_14055d460

// @f4 0x14055d500
// <lambda_692286e63d025c072be6b1dcd99466d0>::operator()   bgsbodypart.cpp:771
namespace f4m_14055d510 {
typedef uint64_t code_t(...);

uint32_t BSGeometrySegmentData_GetNumSegments(int64_t a1);
void BSGeometrySegmentData_DisableSegment(int64_t a1, uint32_t a2, uint32_t a3, char a4);

int64_t lambda_692286e6_op_call(uint64_t* a1, int64_t* a2)
{
    uint32_t subCount;
    int64_t geometry = (**(code_t **)(*a2 + 0x1d8))(a2);
    if (geometry != 0)
    {
        uint32_t index = 0;
        subCount = BSGeometrySegmentData_GetNumSegments(geometry);
        if (subCount == 0)
            return 0;
        do
        {
            if (*(uint8_t*)*a1 == index)
            {
                BSGeometrySegmentData_DisableSegment(geometry, *(uint8_t*)*a1, 0xff, 1);
            }
            ++index;
            subCount = BSGeometrySegmentData_GetNumSegments(geometry);
        } while (index < subCount);
        return 0;
    }
    return geometry;
}
}   // namespace f4m_14055d510

// @f4 0x14055d590
// <lambda_85893f471559c35e165cf9e952e38bff>::operator()   bgsbodypart.cpp:798
namespace f4m_14055d5a0 {
int BSGeometrySegmentData_GetNumSegments(__int64);
void BSGeometrySegmentData_DisableSegment(__int64, int, int, int);
int BSGeometrySegmentData_GetSubSegmentCount(__int64, int);
int BSGeometrySegmentData_GetUserIndex(__int64, int, int);

__int64 lambda_85893f47_op_call(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1029;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    unsigned int v1045;
    unsigned int v1054;
    unsigned int v1055;
    unsigned int v1063;
    __int64 v1089;
    unsigned int v1094;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a1));
    v1013 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1006) + 472)))((__int64)(v1008));
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        v1023 = (__int64)(v1013);
        v1024 = (unsigned int)((unsigned int)0);
        v1029 = (int)BSGeometrySegmentData_GetNumSegments((__int64)(v1023));
        if (v1029 != (unsigned int)0) {
            do {
                v1038 = (__int64)(*(__int64*)((char*)(v1007)));
                if ((int)*(int*)((char*)(v1038)) == (int)(v1024)) {
                    v1039 = (unsigned int)(v1024);
                    v1040 = (__int64)(v1022);
                    v1045 = (int)BSGeometrySegmentData_GetSubSegmentCount((__int64)(v1040), (int)((int)(v1039)));
                    v1054 = (unsigned int)(v1045);
                    if (v1045 != (unsigned int)0) {
                        for (v1055 = (unsigned int)0; v1055 < v1054; v1055 = (unsigned int)(v1055 + (unsigned int)1)) {
                            v1063 = (int)BSGeometrySegmentData_GetUserIndex((__int64)(v1022), (int)((int)(v1024)), (int)((int)(v1055)));
                            if (v1063 == (unsigned int)102) {
                                BSGeometrySegmentData_DisableSegment((__int64)(v1022), (int)((int)(v1024)), (int)((int)(v1055)), 0);
                            }
                        }
                    }
                }
                v1089 = (__int64)(v1022);
                v1024 = (unsigned int)(v1024 + (unsigned int)1);
                v1094 = (int)BSGeometrySegmentData_GetNumSegments((__int64)(v1089));
            } while (v1024 < v1094);
            return (__int64)((int)(unsigned int)0);
        }
        return (__int64)((int)(unsigned int)0);
    }
    return (__int64)(v1013);
}
}   // namespace f4m_14055d5a0

// @f4 0x14055d690
// <lambda_7b2d1e90f687dd7bbe7a895c7cb2640f>::operator()   bgsbodypart.cpp:840
namespace f4m_14055d6a0 {
class TESForm;

// Reference with a virtual type query in slot 47 and a parent pointer at +0xb8.
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual int32_t GetKind();  // slot 47

    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0xb8); }
};

// Object whose parent pointer sits at +0x108.
struct ParentHolder {
    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0x108); }
};

struct ReferenceList {
    void BSTList_AddFront(TESObjectREFR* const* reference);
};

TESForm* ReferenceEffect_GetTargetActor(TESObjectREFR* reference);

// Collects references of kind 9 with the wanted base form and the holder's parent.
struct ReferenceCollector {
    TESForm* const* baseForm;
    const ParentHolder* holder;
    ReferenceList* results;

    int32_t lambda_7b2d1e90_op_call(TESObjectREFR* reference);
};

int32_t ReferenceCollector::lambda_7b2d1e90_op_call(TESObjectREFR* reference) {
    if (reference->GetKind() == 9) {
        TESObjectREFR* candidate = reference;
        if (ReferenceEffect_GetTargetActor(reference) == *baseForm && reference->GetParent() == holder->GetParent())
            results->BSTList_AddFront(&candidate);
    }
    return 1;
}
}   // namespace f4m_14055d6a0

// @f4 0x14055d710
// <lambda_472c18a328dfa848660cd828f289f653>::operator()   bgsbodypart.cpp:874
namespace f4m_14055d720 {
// lambda_472c18a3_op_call: name unknown, no shared symbol binds this address.
// The first argument points at a byte flag; the second yields a per-instance list
// through a virtual method, which is walked and updated by index.

extern "C" unsigned int BSGeometrySegmentData_GetNumSegments(void* a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* a, unsigned int index, unsigned int count, bool flag);
// The source object's virtual table; the list accessor sits at a fixed slot.
struct WideVtableObj {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void* getList() = 0;
};
int lambda_472c18a3_op_call(unsigned char** holder, WideVtableObj* source)
{
    void* list = source->getList();
    if (list) {
        unsigned int i = 0;
        if (BSGeometrySegmentData_GetNumSegments(list) == 0) return 2;
        do {
            if (**holder != i) BSGeometrySegmentData_DisableSegment(list, i, 0xFF, true);
            ++i;
        } while (i < BSGeometrySegmentData_GetNumSegments(list));
        return 2;
    }
    return 2;
}
}   // namespace f4m_14055d720

// @f4 0x14055d7c0
// <lambda_74dd28ada02407d08d8fc618403f57af>::operator()   bgsbodypart.cpp:905
namespace f4m_14055d7d0 {
struct WorkList_14055d7d0;

uint32_t BSGeometrySegmentData_GetNumSegments(WorkList_14055d7d0* list);
uint32_t BSGeometrySegmentData_GetSubSegmentCount(WorkList_14055d7d0* list, uint32_t index);
uint32_t BSGeometrySegmentData_GetUserIndex(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex);
void BSGeometrySegmentData_EnableSegment(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex, bool flag);
void BSGeometrySegmentData_DisableSegment(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex, bool flag);

struct SourceObject_14055d7d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual WorkList_14055d7d0* getWorkList();
};

struct Context_14055d7d0 {
    uint32_t* unk00;    
    uint32_t* unk08;    
    uint8_t* unk10;     
    uint8_t* unk18;     
};

int lambda_74dd28ad_op_call(Context_14055d7d0* context, SourceObject_14055d7d0* source)
{
    WorkList_14055d7d0* list = source->getWorkList();
    if (list != 0) {
        for (uint32_t index = 0; index < BSGeometrySegmentData_GetNumSegments(list); ++index) {
            uint32_t count = BSGeometrySegmentData_GetSubSegmentCount(list, index);
            if (count != 0) {
                if (index == *context->unk00) {
                    for (uint32_t sub = 0; sub < count; ++sub) {
                        uint32_t value = BSGeometrySegmentData_GetUserIndex(list, index, sub);
                        if (value == *context->unk08)
                            BSGeometrySegmentData_EnableSegment(list, index, sub, false);
                        else if (*context->unk10 != 0 || (*context->unk08 - 100 <= 1 && value == 0x66))
                            BSGeometrySegmentData_DisableSegment(list, index, sub, false);
                    }
                } else if (*context->unk08 == 100) {
                    for (uint32_t sub = 0; sub < count; ++sub) {
                        if (BSGeometrySegmentData_GetUserIndex(list, index, sub) == 101)
                            BSGeometrySegmentData_DisableSegment(list, index, sub, false);
                    }
                }
            } else {
                if (*context->unk10 != 0)
                    BSGeometrySegmentData_DisableSegment(list, index, 0xff, true);
            }
        }
    }
    int result = 2;
    if (*context->unk18 != 0)
        result = 0;
    return result;
}
}   // namespace f4m_14055d7d0

// @f4 0x14055d950
// <lambda_2d950ffbab060aa39edb2fe7ef5c2514>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14055d960 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2d950ffb_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14055d960

// @f4 0x14055d9d0
// <lambda_e5216d895d3b139a57a45e7670b0e255>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14055d9e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e5216d89_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055d9e0

// @f4 0x14055da50
// <lambda_f1331f3157a35a82e8a31d8ebab57b1a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14055da60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f1331f31_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055da60

// @f4 0x14055dae0
// <lambda_b1354c4fd650fa6220f523edca8e31b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055daf0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b1354c4f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14055daf0

// @f4 0x14055db00
// <lambda_b1354c4fd650fa6220f523edca8e31b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14055db10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b1354c4f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14055db10

// @f4 0x14055db30
// <lambda_526012825328e43724f957f9b7963ed2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055db40 {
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

bool lambda_52601282_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055db40

// @f4 0x14055db80
// <lambda_526012825328e43724f957f9b7963ed2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14055db90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52601282(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14055db90

// @f4 0x14055dc00
// <lambda_adb759bcb7ccb540018c4ab98f9fe901>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055dc10 {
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

bool lambda_adb759bc_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055dc10

// @f4 0x14055dc50
// <lambda_adb759bcb7ccb540018c4ab98f9fe901>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14055dc60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adb759bc(ManagedObject* const& object)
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
}   // namespace f4m_14055dc60

// @f4 0x14055ddf0
// ProcessLists::ForEachMagicTempEffect<<lambda_7b2d1e90f687dd7bbe7a895c7cb2640f> >   processlists.h:496
namespace f4m_14055de00 {
// ProcessLists_ForEachMagicTempEffect: runs the update on the list at +0x118 while holding the spin lock at +0x130.

void BSSpinLock_Lock(BSSpinLock* a_lock, const char* a_name) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct GuardedList
{
    void BSTArray_ForEach(void* a_arg) throw();
};

struct LockedListOwner
{
    void ProcessLists_ForEachMagicTempEffect(void* a_arg);

    unsigned char pad000[0x118];
    GuardedList list;
    unsigned char pad119[0x17];
    BSSpinLock lock;
};

void LockedListOwner::ProcessLists_ForEachMagicTempEffect(void* a_arg)
{
    ScopedSpinLock locker(&lock);
    list.BSTArray_ForEach(a_arg);
}
}   // namespace f4m_14055de00

// @f4 0x14055df70
// BSVisit::TraverseScenegraphGeometries<<lambda_472c18a328dfa848660cd828f289f653> >   bsnodevisitation.h:165
namespace f4m_14055df80 {
struct Node_14055df80;
struct Leaf_14055df80;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055df80 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055df80* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055df80* AsLeaf();
};

struct Node_14055df80 {
    uint8_t unk00[0x128];
    Object_14055df80** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_472c18a3_op_call(void* visitor, Leaf_14055df80* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_14055df80* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055df80* leaf = object->AsLeaf()) {
            result = lambda_472c18a3_op_call(visitor, leaf);
        } else if (Node_14055df80* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055df80* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055df80

// @f4 0x14055e030
// BSVisit::TraverseScenegraphGeometries<<lambda_692286e63d025c072be6b1dcd99466d0> >   bsnodevisitation.h:165
namespace f4m_14055e040 {
struct Node_14055e040;
struct Leaf_14055e040;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e040 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e040* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e040* AsLeaf();
};

struct Node_14055e040 {
    uint8_t unk00[0x128];
    Object_14055e040** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_692286e6_op_call(void* visitor, Leaf_14055e040* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_14055e040* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e040* leaf = object->AsLeaf()) {
            result = lambda_692286e6_op_call(visitor, leaf);
        } else if (Node_14055e040* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e040* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e040

// @f4 0x14055e0f0
// BSVisit::TraverseScenegraphGeometries<<lambda_74dd28ada02407d08d8fc618403f57af> >   bsnodevisitation.h:165
namespace f4m_14055e100 {
struct Node_14055e100;
struct Leaf_14055e100;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e100 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e100* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e100* AsLeaf();
};

struct Node_14055e100 {
    uint8_t unk00[0x128];
    Object_14055e100** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_74dd28ad_op_call(void* visitor, Leaf_14055e100* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_4(Object_14055e100* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e100* leaf = object->AsLeaf()) {
            result = lambda_74dd28ad_op_call(visitor, leaf);
        } else if (Node_14055e100* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e100* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e100

// @f4 0x14055e1b0
// BSVisit::TraverseScenegraphGeometries<<lambda_85893f471559c35e165cf9e952e38bff> >   bsnodevisitation.h:165
namespace f4m_14055e1c0 {
struct Node_14055e1c0;
struct Leaf_14055e1c0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e1c0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e1c0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e1c0* AsLeaf();
};

struct Node_14055e1c0 {
    uint8_t unk00[0x128];
    Object_14055e1c0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_85893f47_op_call(void* visitor, Leaf_14055e1c0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_14055e1c0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e1c0* leaf = object->AsLeaf()) {
            result = lambda_85893f47_op_call(visitor, leaf);
        } else if (Node_14055e1c0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e1c0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e1c0

// @f4 0x14055e2c0
// BGSBodyPartDefs::HitReactionData::HitReactionData
namespace f4m_14055e2d0 {
// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor(void* pString);

// The object holding five strings.  src: reasoned name
struct StringOwner {
    uint64_t m_string00;   // +0x00
    uint64_t m_string08;   // +0x08
    uint64_t m_string10;   // +0x10
    uint64_t m_string18;   // +0x18
    uint64_t m_string20;   // +0x20
};

// Constructs the five strings.  src: reasoned name
StringOwner* BGSBodyPartDefs_HitReactionData_ctor(StringOwner* self)
{
    BSFixedString_ctor(&self->m_string00);
    BSFixedString_ctor(&self->m_string08);
    BSFixedString_ctor(&self->m_string10);
    BSFixedString_ctor(&self->m_string18);
    BSFixedString_ctor(&self->m_string20);
    return self;
}
}   // namespace f4m_14055e2d0

// @f4 0x14055e3b0
// BSScrapList<ModelReferenceEffect *>::~BSScrapList<ModelReferenceEffect *>
namespace f4m_14055e3c0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTList_Clear();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSScrapList_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  BSTList_Clear();
  value1 = *argument1;
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    value2 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
    ScrapHeap_Deallocate((uint64_t)(value2),(uint64_t)(value1));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_14055e3c0

// @f4 0x14055e410
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::~BSTList<ModelReferenceEffect *,BSTListScrapAllocator>   bstlist.inl:138
namespace f4m_14055e420 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

struct ScrapHeap_14055e420
{
    void ScrapHeap_Deallocate(void* block); // frees a block
};

void                 MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
ScrapHeap_14055e420* MemoryManager_GetThreadScrapHeap(MemoryManager* manager); // the thread's scrap heap

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Buffer_14055e420
{
    void BSTList_dtor();
    void BSTList_Clear(); // releases the contents

    void* block; // 0x00
};

// Releases the contents and returns the block to the thread's scrap heap.
void Buffer_14055e420::BSTList_dtor()
{
    BSTList_Clear();
    void* b = block;
    if (b)
    {
        MemoryManager_GetThreadScrapHeap(&MemoryManager::GetSingleton())->ScrapHeap_Deallocate(b);
        block = NULL;
    }
}
}   // namespace f4m_14055e420

// @f4 0x14055e490
// BGSBodyPartDefs::HitReactionData::~HitReactionData
namespace f4m_14055e4a0 {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BGSBodyPartDefs_HitReactionData_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x20));
    BSFixedString_dtor(arg1 + 0x18);
    BSFixedString_dtor(arg1 + 0x10);
    BSFixedString_dtor(arg1 + 0x8);
    return BSFixedString_dtor(arg1);
}
}   // namespace f4m_14055e4a0

// @f4 0x14055e530
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::AddFront   bstlist.inl:156
namespace f4m_14055e540 {
// src: PC_PDB_2019 0x14055e540

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

class ModelReferenceEffect;

struct ListNode_14055e540
{
    ListNode_14055e540* pNext;      // 0x00
    ListNode_14055e540* pPrev;      // 0x08
    ModelReferenceEffect* value;    // 0x10
};

struct List_14055e540
{
    ListNode_14055e540* pHead;      // 0x00
};

bool BSTList_CreateList(List_14055e540* list);

bool BSTList_AddFront(List_14055e540* list, ModelReferenceEffect* const& aValue)
{
    bool result = false;
    if (list->pHead || BSTList_CreateList(list))
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ListNode_14055e540* pNode = (ListNode_14055e540*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), sizeof(ListNode_14055e540), 8);
        if (pNode)
        {
            new (&pNode->value) ModelReferenceEffect*(aValue);
            pNode->pPrev = list->pHead;
            pNode->pNext = list->pHead->pNext;
            list->pHead->pNext->pPrev = pNode;
            list->pHead->pNext = pNode;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14055e540

// @f4 0x14055e5e0
// BSTListScrapAllocator<ModelReferenceEffect *>::Allocate   bsscraplist.h:51
namespace f4m_14055e5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace f4m_14055e5f0

// @f4 0x14055e650
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::Clear   bstlist.inl:970
namespace f4m_14055e660 {
// One node of a circular doubly linked list.  src: reasoned name
struct ListNode {
    ListNode* m_pNext;          // 0x00
    ListNode* m_pPrev;          // 0x08
};

// The owner: its head is a sentinel node.  src: reasoned name
struct ListOwner {
    ListNode* m_pHead;          // 0x00
};

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* mode);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* manager);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

// Frees every node of the list and re-links the sentinel to itself.
// src: reasoned name
void BSTList_Clear(ListOwner* self)
{
    if (self->m_pHead != 0) {
        ListNode* node = self->m_pHead->m_pNext;
        while (node != self->m_pHead) {
            ListNode* next = node->m_pNext;

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), node);
            node = next;
        }

        self->m_pHead->m_pPrev = self->m_pHead;
        self->m_pHead->m_pNext = self->m_pHead;
    }
}
}   // namespace f4m_14055e660

// @f4 0x14055e6e0
// OLD_PART_DATA::CopyTo   bgsbodypart.cpp:450
namespace f4m_14055e6f0 {
// Copies a decal record (a different layout) into the object that owns the decal state, field by field. The two
// layouts do not line up, so every field is copied on its own; the last field is the result of a lookup by one of the
// source flags, and only the id of that result is kept.

// src: the field offsets come from the machine code; the record is not in include/ yet (Q5).
struct DecalRecord
{
    uint32_t    unknown_00;         // 0x00
    char        unknown_04[4];
    const void* texture;            // 0x08
    const void* normal;             // 0x10
    uint32_t    unknown_18;         // 0x18
    char        unknown_1c[4];
    const void* unknown_20;         // 0x20
    const void* unknown_28;         // 0x28
    uint32_t    unknown_30;         // 0x30
    uint32_t    unknown_34;         // 0x34
    uint32_t    unknown_38;         // 0x38
    uint32_t    unknown_3c;         // 0x3c
    uint32_t    unknown_40;         // 0x40
    uint32_t    unknown_44;         // 0x44
    uint32_t    unknown_48;         // 0x48
    char        unknown_4c[4];
    const void* unknown_50;         // 0x50
    const void* unknown_58;         // 0x58
    uint32_t    unknown_60;         // 0x60
    uint8_t     unknown_64;         // 0x64
    uint8_t     unknown_65;         // 0x65
    uint8_t     unknown_66;         // 0x66
    uint8_t     form_type;          // 0x67
    uint8_t     unknown_68;         // 0x68
    uint8_t     unknown_69;         // 0x69
    uint8_t     unknown_6a;         // 0x6a
    uint8_t     unknown_6b;         // 0x6b
    uint8_t     unknown_6c;         // 0x6c
    uint8_t     unknown_6d;         // 0x6d
    uint8_t     unknown_6e;         // 0x6e
};

// The object the record is copied into; it is in include/ under its class name, which RTTI does not give for this
// address, so the fields are laid out here instead (Q5).
struct DecalState
{
    uint32_t    unknown_00;         // 0x00
    char        unknown_04[4];
    const void* texture;            // 0x08
    const void* normal;             // 0x10
    uint32_t    unknown_18;         // 0x18
    char        unknown_1c[4];
    const void* unknown_20;         // 0x20
    const void* unknown_28;         // 0x28
    uint32_t    unknown_30;         // 0x30
    char        unknown_34[0x18];
    uint32_t    unknown_4c;         // 0x4c
    uint32_t    unknown_50;         // 0x50
    uint32_t    unknown_54;         // 0x54
    uint32_t    unknown_58;         // 0x58
    uint32_t    unknown_5c;         // 0x5c
    uint32_t    unknown_60;         // 0x60
    char        unknown_64[4];
    const void* unknown_68;         // 0x68
    const void* unknown_70;         // 0x70
    char        unknown_78[8];
    uintptr_t   form_id;            // 0x80
    char        unknown_88[8];
    uint32_t    unknown_90;         // 0x90
    uint8_t     unknown_94;         // 0x94
    uint8_t     unknown_95;         // 0x95
    uint8_t     unknown_96;         // 0x96
    uint8_t     unknown_97;         // 0x97
    uint8_t     unknown_98;         // 0x98
    char        unknown_99[1];
    uint8_t     unknown_9a;         // 0x9a
    char        unknown_9b[1];
    uint8_t     unknown_9c;         // 0x9c
    uint8_t     unknown_9d;         // 0x9d
    char        unknown_9e[1];
    uint8_t     unknown_9f;         // 0x9f
    uint8_t     unknown_a0;         // 0xa0
};

// Looks up a form by the decal's form type; its id is the last value the decal keeps.
struct DecalForm
{
    char     unknown_00[0x14];
    uint32_t form_id;               // 0x14
};

DecalForm* ActorValue_RemapActorValueIndex(uint8_t formType);

void OLD_PART_DATA_CopyTo(const DecalRecord* record, DecalState* state)
{
    state->unknown_00 = record->unknown_00;
    state->texture = record->texture;
    state->normal = record->normal;
    state->unknown_18 = record->unknown_18;
    state->unknown_20 = record->unknown_20;
    state->unknown_28 = record->unknown_28;
    state->unknown_30 = record->unknown_30;
    state->unknown_4c = record->unknown_34;
    state->unknown_50 = record->unknown_38;
    state->unknown_54 = record->unknown_3c;
    state->unknown_58 = record->unknown_40;
    state->unknown_5c = record->unknown_44;
    state->unknown_60 = record->unknown_48;
    state->unknown_68 = record->unknown_50;
    state->unknown_70 = record->unknown_58;
    state->unknown_90 = record->unknown_60;
    state->unknown_94 = record->unknown_64;
    state->unknown_95 = record->unknown_65;
    state->unknown_96 = record->unknown_66;
    state->unknown_97 = record->unknown_68;
    state->unknown_98 = record->unknown_69;
    state->unknown_9a = record->unknown_6a;
    state->unknown_9c = record->unknown_6b;
    state->unknown_9d = record->unknown_6c;
    state->unknown_9f = record->unknown_6d;
    state->unknown_a0 = record->unknown_6e;

    DecalForm* form = ActorValue_RemapActorValueIndex(record->form_type);
    state->form_id = form ? form->form_id : 0;
}
}   // namespace f4m_14055e6f0

// @f4 0x14055e7f0
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_14055e800 {
// The scrap heap the small blocks come from.  src: reasoned name
class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};

// The engine heap tag and its once-only initialisation state.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// Brings the memory manager up.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* pManager, uint32_t* pState);

// Allocates a block from the scrap heap.  src: reasoned name
extern "C" void* ScrapHeap_Allocate(ScrapHeap* pHeap, uint64_t uiBytes, uint32_t uiAlign);

// One self-linked list node.  src: reasoned name
struct ListNode {
    ListNode* m_pNext;  // +0x00
    ListNode* m_pPrev;  // +0x08
};

// Allocates a self-linked list head from the thread's scrap heap.
// src: reasoned name
bool BSTList_CreateList(ListNode** ppHead)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* pHeap = ((MemoryManager*)DAT_1438cc980)->GetThreadScrapHeap();
    *ppHead = (ListNode*)ScrapHeap_Allocate(pHeap, 0x18, 8);

    if (*ppHead != NULL)
    {
        (*ppHead)->m_pNext = *ppHead;
        (*ppHead)->m_pPrev = *ppHead;
    }

    return *ppHead != NULL;
}
}   // namespace f4m_14055e800

// @f4 0x14055e860
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_14055e870 {
struct ScrapHeap;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(void* cbuffer);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

struct ModelReferenceEffect;

// Payload slot of a list node. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    ModelReferenceEffect* pData;
};

// Intrusive list head, a sentinel node of the same type. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
BSTListNode* BSTList_CreateNode(BSTList* self, ModelReferenceEffect** apData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BSTListNode* node = (BSTListNode*)ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980),
        sizeof(BSTListNode), __alignof(BSTListNode));
    if (node)
    {
        ModelReferenceEffect** ppData = &node->pData;
        if (ppData)
            *ppData = *apData;
    }
    return node;
}
}   // namespace f4m_14055e870

// @f4 0x14055e8c0
// BSTListScrapAllocator<ModelReferenceEffect *>::Deallocate   bsscraplist.h:58
namespace f4m_14055e8d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_Deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14055e8d0

// @f4 0x14055e910
// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_14055e920 {
// Memory-manager state and the notifier that brings it up.
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Returns a block to a scrap heap.  src: reasoned name
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;

// A slot owning one scrap-heap block:  src: reasoned name
typedef struct
{
    void* block;   // 0x00
} PtrHolder;

// Returns the held block to the thread's scrap heap and clears the slot;
// src: reasoned name
void ResetPtr(PtrHolder* self)
{
    void* block = self->block;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(((MemoryManager*)DAT_1438cc980)->GetThreadScrapHeap(), block);
    self->block = 0;
}
}   // namespace f4m_14055e920

// @f4 0x14055ea20
// OLD_PART_DATA::LoadFrom   bgsbodypart.cpp:424
namespace f4m_14055ea30 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t header;
    uint64_t headerForms[2];
    uint32_t type;
    uint64_t typeForms[2];
    uint32_t attributes[7];
    uint64_t relatedForms[2];
    uint32_t state;
    unsigned char flags[11];

    void OLD_PART_DATA_LoadFrom(SavedRecordReader* reader);
};

void SavedRecord::OLD_PART_DATA_LoadFrom(SavedRecordReader* reader) {
    uint32_t headerID = 0, secondHeaderID = 0, typeID = 0, secondTypeID = 0;
    uint32_t relatedID = 0, secondRelatedID = 0;
    reader->ReadBytes(&header, 4);
    reader->ReadBytes(&headerID, 4);
    reader->ReadBytes(&secondHeaderID, 4);
    reader->ReadBytes(&type, 4);
    reader->ReadBytes(&typeID, 4);
    reader->ReadBytes(&secondTypeID, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&attributes[6], 4);
    reader->ReadBytes(&relatedID, 4);
    reader->ReadBytes(&secondRelatedID, 4);
    reader->ReadBytes(&state, 4);
    reader->ReadBytes(&flags[0], 1);
    reader->ReadBytes(&flags[1], 1);
    reader->ReadBytes(&flags[2], 1);
    reader->ReadBytes(&flags[3], 1);
    reader->ReadBytes(&flags[4], 1);
    reader->ReadBytes(&flags[5], 1);
    reader->ReadBytes(&flags[6], 1);
    reader->ReadBytes(&flags[7], 1);
    reader->ReadBytes(&flags[8], 1);
    reader->ReadBytes(&flags[9], 1);
    reader->ReadBytes(&flags[10], 1);
    headerForms[0] = headerID;
    headerForms[1] = secondHeaderID;
    typeForms[0] = typeID;
    typeForms[1] = secondTypeID;
    relatedForms[0] = relatedID;
    relatedForms[1] = secondRelatedID;
}
}   // namespace f4m_14055ea30

// @f4 0x1429d2b30
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429d2b40 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429d2b40

// @f4 0x1429d2b40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d2b50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d2b50

// @f4 0x1429d2b60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d2b70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d2b70

// @f4 0x1429d2b80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d2b90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d2b90

// @f4 0x1429d2b90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d2ba0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d2ba0

// @f4 0x1429d2bb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d2bc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d2bc0

// @f4 0x1429d2bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d2be0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d2be0

// @f4 0x1429d2bf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d2c00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d2c00

// @f4 0x1429d2c10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d2c20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da2f4;
extern float DAT_1459da2f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da2f4 = fBS2HkScaleSC_f;
	DAT_1459da2f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d2c20

// @f4 0x1429d2c40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d2c50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da2e4;
extern float DAT_1459da2e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da2e4 = fHk2BSScaleSC;
	DAT_1459da2e8 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d2c50

// @f4 0x142b6d060
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d070 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6d070() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6d070

// @f4 0x142b6d0f0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b6d100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437119d0;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437119d0); }
}   // namespace f4m_142b6d100
