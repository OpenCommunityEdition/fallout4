#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "TESForm.h"

// @f4 0x1406a93c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a93d0 {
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
}   // namespace f4m_1406a93d0

// @f4 0x1406a9410
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a9420 {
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
}   // namespace f4m_1406a9420

// @f4 0x1406a9470
// <lambda_799b7a452b9037e1ea5b8d49699ce11f>::operator()   aiprocess.h:1380
namespace f4m_1406a9480 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_799b7a45_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406a9480

// @f4 0x1406a94a0
// <lambda_83efdad92c986962334bbd2a00477e24>::operator()   aiprocess.h:1395
namespace f4m_1406a94b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_83efdad9_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406a94b0

// @f4 0x1406a94c0
// BGSPackageDataValidationContext::BGSPackageDataValidationContext   bgspackagedata.cpp:60
namespace f4m_1406a94d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPackageDataValidationContext_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406a94d0

// @f4 0x1406a94e0
// BGSPackageDataBool::GetDescription   bgspackagedata.cpp:647
namespace f4m_1406a94f0 {
// The string the caller hands in. This only passes it on; nothing here looks inside it.
struct StringBuffer;

// Writes text into target, replacing whatever it held. A length of 0 means the helper takes the
// length from the terminator itself.
extern bool BSStringT_Set(StringBuffer* target, const char* text, unsigned __int64 length);

// A package data value holding a single boolean. The vpointer takes the first eight bytes, so the
// state byte below sits where this function reads it.
struct BGSPackageDataBool {
    virtual bool GetValueAsString(StringBuffer* target);

    unsigned char field_8;  // +0x08: bit 1 is the stored value
};

// Renders the stored value as the game's own "True" / "False" text.
// src: reasoned name
bool BGSPackageDataBool::GetValueAsString(StringBuffer* target)
{
    unsigned char value = field_8 >> 1;

    return BSStringT_Set(target, (value & 1) ? "True" : "False", 0);
}
}   // namespace f4m_1406a94f0

// @f4 0x1406a9510
// BGSPackageDataBool::Copy   bgspackagedata.cpp:653
namespace f4m_1406a9520 {
// src: RTTI (BGSPackageDataBool : IPackageData). Virtual slot 3: copies the boolean (bit 1 of the data word at +8)
// from another package data object when it is also a BGSPackageDataBool.

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void CopyFrom(IPackageData* other);   // slot 3
};

// src: RTTI (BGSPackageDataBool)
class BGSPackageDataBool : public IPackageData
{
public:
    virtual void CopyFrom(IPackageData* other);

    bool GetValue() const { return value; }
    void SetValue(bool newValue) { raw = newValue ? (raw | 2) : (raw & ~(uint64_t)2); }

    union
    {
        uint64_t raw;   // 08
        struct
        {
            uint64_t unk08 : 1;
            uint64_t value : 1;
            uint64_t unk08High : 62;
        };
    };
};

void BGSPackageDataBool::CopyFrom(IPackageData* other)
{
    BGSPackageDataBool* source = dynamic_cast<BGSPackageDataBool*>(other);
    if (source)
        SetValue(source->GetValue());
}
}   // namespace f4m_1406a9520

// @f4 0x1406a9580
// BGSPackageDataBool::Compare   bgspackagedata.cpp:664
namespace f4m_1406a9590 {
class IPackageData {
public:
    virtual bool Compare(const IPackageData* apCompare) const = 0;
};

template <class T>
class BGSNamedPackageData : public T {
protected:
    uint64_t reserved : 1;
    uint64_t value : 1;
    uint64_t name : 62;

public:
    virtual bool Compare(const IPackageData* apCompare) const {
        const BGSNamedPackageData* other = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        // Q14: Keep the named-data result separate from the derived value comparison.
        bool different;
        if (other && other->name == name)
            different = false;
        else
            different = true;
        return different;
    }
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return value != 0; }
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 0x1406a9590
bool BGSPackageDataBool::Compare(const IPackageData* apCompare) const {
    bool different = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    if (!different) {
        const BGSPackageDataBool* other = dynamic_cast<const BGSPackageDataBool*>(apCompare);
        different = !other || other->GetValue() != GetValue();
    }
    return different;
}
}   // namespace f4m_1406a9590

// @f4 0x1406a9630
// BGSPackageDataBool::Load   bgspackagedata.cpp:239
namespace f4m_1406a9640 {
enum CHUNK_ID { CHUNK_CNAM = 0x4d414e43 };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class IPackageData
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Load(TESFile* apFile);     // slot 2
    uint64_t flags;                         // 0x08
    void SetFlag(uint64_t mask, bool on) { uint64_t f = flags; if (on) f |= mask; else f &= ~mask; flags = f; }
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual void Load(TESFile* apFile);
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    // src: PC_PDB_2019 0x1406a9640
    virtual void Load(TESFile* apFile);
};

void BGSPackageDataBool::Load(TESFile* apFile)
{
    BGSNamedPackageData<IPackageData>::Load(apFile);
    if (apFile->GetTESChunk() == CHUNK_CNAM)
    {
        struct DataStruct { bool bValue; };
        DataStruct dataStruct = DataStruct();
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        SetFlag(2, dataStruct.bValue);
    }
}
}   // namespace f4m_1406a9640

// @f4 0x1406a96b0
// BGSPackageDataBool::Validate   bgspackagedata.cpp:676
namespace f4m_1406a96c0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool BGSPackageDataBool_Validate();  // vtable slot 5
    virtual void BGSPackageDataBool_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataBool::BGSPackageDataBool_Validate()
{
    return true;
}
}   // namespace f4m_1406a96c0

// @f4 0x1406a96c0
// BGSPackageDataBool::QType   bgspackagedata.cpp:682
namespace f4m_1406a96d0 {
class BSFixedString;
extern BSFixedString kPackageDataBoolTypeName_f;

class BGSPackageDataBool {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataBool::GetTypeName() const
{
    return kPackageDataBoolTypeName_f;
}
}   // namespace f4m_1406a96d0

// @f4 0x1406a96d0
// BGSPackageDataBool::SaveGame   bgspackagedata.cpp:690
namespace f4m_1406a96e0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1)
    {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class TESFile;
class TESForm;
class BGSPackageDataValidationContext;

class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner);
    virtual void Load(TESFile* file);
    virtual void CopyFrom(IPackageData* source);
    virtual bool Compare(const IPackageData* other) const;
    virtual bool Validate(BGSPackageDataValidationContext& context) const;
    virtual bool InitializeRuntimeData();
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1406a96e0
void BGSPackageDataBool::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const bool value = GetValue();
    buffer->SaveData(reinterpret_cast<const unsigned char*>(&value), sizeof(value));
}
}   // namespace f4m_1406a96e0

// @f4 0x1406a9730
// BGSPackageDataBool::LoadGame   bgspackagedata.cpp:698
namespace f4m_1406a9740 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);

struct Obj_1406a9740 {
    uint64_t unk00;
    uint64_t flags;
};

extern "C" void BGSPackageDataBool_LoadGame(Obj_1406a9740* self, void* arg)
{
    uint8_t v = static_cast<uint8_t>((self->flags >> 1) & 1);
    BGSLoadGameBuffer_LoadDataEndian(arg, &v, 1, 1);
    if (v != 0) {
        self->flags |= 2;
    } else {
        self->flags &= 0xFFFFFFFFFFFFFFFDULL;
    }
}
}   // namespace f4m_1406a9740

// @f4 0x1406a9790
// BGSPackageDataBool::InitLoadGame   bgspackagedata.cpp:707
namespace f4m_1406a97a0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool BGSPackageDataBool_Validate();  // vtable slot 5
    virtual void BGSPackageDataBool_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataBool::BGSPackageDataBool_InitLoadGame()
{
}
}   // namespace f4m_1406a97a0

// @f4 0x1406a97a0
// BGSPackageDataFloat::GetDescription   bgspackagedata.cpp:589
namespace f4m_1406a97b0 {
// name: vtable BGSPackageDataFloat slot 10, format "%f"

class BSString;

extern const char DAT_142c4c190[];

int FormatBSString(BSString* str, const char* format, ...);

// src: reasoned name (forwards a float field to the string formatter with a fixed format)
int BGSPackageDataFloat_GetDataAsString(void* obj, BSString* str)
{
    float value = *(float*)((char*)obj + 0x10);
    return FormatBSString(str, DAT_142c4c190, (double)value);
}
}   // namespace f4m_1406a97b0

// @f4 0x1406a97d0
// BGSPackageDataFloat::SaveGame   bgspackagedata.cpp:597
namespace f4m_1406a97e0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Container_1406a97e0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSPackageDataFloat_SaveGame(void* src, Container_1406a97e0* dst)
{
    uint32_t newSize = dst->size + 4;
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(src) + 0x10);
    if (newSize > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, newSize);
    }
    uint32_t idx = dst->size;
    uint8_t* data = static_cast<uint8_t*>(dst->data);
    *reinterpret_cast<float*>(data + idx) = value;
    dst->size = newSize;
}
}   // namespace f4m_1406a97e0

// @f4 0x1406a9830
// BGSPackageDataFloat::LoadGame   bgspackagedata.cpp:604
namespace f4m_1406a9840 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataFloat_LoadGame(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a9840

// @f4 0x1406a9850
// BGSPackageDataFloat::InitLoadGame   bgspackagedata.cpp:611
namespace f4m_1406a9860 {
// src: RTTI .?AVBGSPackageDataFloat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataFloat {
public:
    virtual void BGSPackageDataFloat_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataFloat::BGSPackageDataFloat_InitLoadGame()
{
}
}   // namespace f4m_1406a9860

// @f4 0x1406a9860
// BGSPackageDataInt::GetDescription   bgspackagedata.cpp:618
namespace f4m_1406a9870 {
class BSString;
int FormatBSString(BSString* out, const char* format, ...); // src: the import's mangled name

extern const char DAT_142c4c18c[]; // the format

// Reasoned: formats the value at 0x10 into a string.
struct FUN_1406a9870_Object
{
    int BGSPackageDataInt_GetDescription(BSString* out) const;

    uint8_t  unk00[0x10];
    uint32_t value; // 0x10
};

int FUN_1406a9870_Object::BGSPackageDataInt_GetDescription(BSString* out) const
{
    return FormatBSString(out, DAT_142c4c18c, value);
}
}   // namespace f4m_1406a9870

// @f4 0x1406a9880
// BGSPackageDataInt::SaveGame   bgspackagedata.cpp:626
namespace f4m_1406a9890 {
struct ByteBuffer_1406a9890 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct ValueSource_1406a9890 {
    uint8_t unk00[0x10];
    uint32_t value;      
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer_1406a9890* buffer, uint32_t newSize);

void BGSPackageDataInt_SaveGame(ValueSource_1406a9890* source, ByteBuffer_1406a9890* buffer)
{
    uint32_t value = source->value;
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_1406a9890

// @f4 0x1406a98d0
// BGSPackageDataInt::LoadGame   bgspackagedata.cpp:633
namespace f4m_1406a98e0 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataInt_LoadGame(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a98e0

// @f4 0x1406a98f0
// BGSPackageDataInt::InitLoadGame   bgspackagedata.cpp:640
namespace f4m_1406a9900 {
// src: RTTI .?AVBGSPackageDataInt@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataInt {
public:
    virtual void BGSPackageDataInt_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataInt::BGSPackageDataInt_InitLoadGame()
{
}
}   // namespace f4m_1406a9900

// @f4 0x1406a9900
// BGSPackageDataRefOLD::InitItem   bgspackagedata.cpp:161
namespace f4m_1406a9910 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_1406a9910 {
    uint8_t unk00[0x10];
    uint32_t field10;
};

extern "C" void BGSPackageDataRefOLD_InitItem(Cls_1406a9910* self)
{
    void* obj = TESForm_GetFormByNumericID(self->field10);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x28) & 0x3FF) != 0) {
                uint32_t out;
                BSPointerHandleManagerInterface_CreateHandle(&out, result);
                self->field10 = out;
                return;
            }
        }
    }
    self->field10 = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1406a9910

// @f4 0x1406a9a20
// BGSPackageDataRefOLD::GetRefOrContainer   bgspackagedata.cpp:78
namespace f4m_1406a9a30 {
// BGSPackageDataRefOLD_GetRefOrContainer: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406a9a30 {
    Handle_1406a9a30(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406a9a30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406a9a30 BGSPackageDataRefOLD_GetRefOrContainer();
};

Handle_1406a9a30 Object_1406a9a30::BGSPackageDataRefOLD_GetRefOrContainer()
{
    return Handle_1406a9a30(handle);
}
}   // namespace f4m_1406a9a30

// @f4 0x1406a9a30
// BGSPackageDataRefOLD::GetObjectA   bgspackagedata.cpp:83
namespace f4m_1406a9a40 {
struct Tag {};
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xbf];
    void* me0; // +0xe0
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    int m8; // +0x8
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

void* BGSPackageDataRefOLD_GetObjectA(Object* apArg1, Tag)
{
    int handleIndex = (&apArg1->m18)[0];
    Object2* spRef;
    spRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handleIndex, &spRef);
    void* object = 0;
    if (spRef != 0)
    {
        Object3* sub = (Object3*)&spRef->m20;
        void* value = (&spRef->me0)[0];
        long previous = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((previous - 1) & 0x3ff) == 0)
        {
            sub->vf0();
        }
        object = value;
    }
    return object;
}
}   // namespace f4m_1406a9a40

// @f4 0x1406a9aa0
// BGSPackageDataRefOLD::GetAcquireType   bgspackagedata.cpp:94
namespace f4m_1406a9ab0 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetAcquireType()
{
    return 1;
}
}   // namespace f4m_1406a9ab0

// @f4 0x1406a9b20
// BGSPackageDataRefOLD::GetHasFurtherTargets   bgspackagedata.cpp:105
namespace f4m_1406a9b30 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetHasFurtherTargets()
{
    return false;
}
}   // namespace f4m_1406a9b30

// @f4 0x1406a9b30
// BGSPackageDataRefOLD::AdvanceToNextTarget   bgspackagedata.cpp:110
namespace f4m_1406a9b40 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRefOLD::BGSPackageDataRefOLD_AdvanceToNextTarget()
{
}
}   // namespace f4m_1406a9b40

// @f4 0x1406a9b40
// BGSPackageDataRefOLD::GetCount   bgspackagedata.cpp:117
namespace f4m_1406a9b50 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetCount()
{
    return 1;
}
}   // namespace f4m_1406a9b50

// @f4 0x1406a9b50
// BGSPackageDataRefOLD::GetDescription   bgspackagedata.cpp:565
namespace f4m_1406a9b60 {
class BSString;
class HandleManager;
class TESObjectREFR;

template <class T, int N> class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class P> class BSStringT {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
	bool Set(const char* src, unsigned long long len);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSStringDyn;

int FormatBSString(BSString* buf, const char* fmt, ...);

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};

template <class T, class U> class BSPointerHandle : public U {};

template <class T> class NiPointer {
public:
	T* p;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	long refCount;
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESForm {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual void Slot22();
	virtual void Slot23();
	virtual void Slot24();
	virtual void Slot25();
	virtual void Slot26();
	virtual void Slot27();
	virtual void Slot28();
	virtual void Slot29();
	virtual void Slot30();
	virtual void Slot31();
	virtual void Slot32();
	virtual void Slot33();
	virtual void Slot34();
	virtual void Slot35();
	virtual void Slot36();
	virtual void Slot37();
	virtual void Slot38();
	virtual void Slot39();
	virtual void Slot40();
	virtual void Slot41();
	virtual void Slot42();
	virtual void Slot43();
	virtual void Slot44();
	virtual void Slot45();
	virtual void Slot46();
	virtual void Slot47();
	virtual void Slot48();
	virtual void Slot49();
	virtual void Slot50();
	virtual void Slot51();
	virtual void Slot52();
	virtual void Slot53();
	virtual void Slot54();
	virtual void Slot55();
	virtual void Slot56();
	virtual void Slot57();
	virtual const char* GetName() const;
	unsigned long long reserved8;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned long long reserved18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
	char reserved30[0x88];
	TESForm* pExtra;
};

class BGSPackageDataRefOLD {
public:
	unsigned long long reserved8;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void GetDescription(BSStringDyn& arBuf, TESForm*) const;
};

// src: PC_PDB_2019 0x1406a9b60
void BGSPackageDataRefOLD::GetDescription(BSStringDyn& arBuf, TESForm*) const
{
	NiPointer<TESObjectREFR> spref;
	spref.p = 0;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href(handle);
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
	TESObjectREFR* ref = spref.p;
	if (ref) {
		TESForm* extra = ref->pExtra;
		if (extra) {
			unsigned int refID = ref->iFormID;
			unsigned int extraID = extra->iFormID;
			const char* extraName = extra->GetName();
			FormatBSString((BSString*)&arBuf, "%s (%08X) in %s (%08X)", ref->GetName(), refID, extraName, extraID);
		} else {
			unsigned int refID = ref->iFormID;
			FormatBSString((BSString*)&arBuf, "%s (%08X)", ref->GetName(), refID);
		}
		ref->DecRef();
	} else {
		arBuf.Set("(none)", 0);
	}
}
}   // namespace f4m_1406a9b60

// @f4 0x1406a9c60
// BGSPackageDataRefOLD::InternalLoad   bgspackagedata.cpp:136
namespace f4m_1406a9c70 {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class BGSPackageDataRefOLD
{
    virtual void InternalLoad(TESFile* file);

    char precedingFormID[0x18 - sizeof(void*)];
    uint32_t formID;
};

// src: PC_PDB_2019 0x1406a9c70
void BGSPackageDataRefOLD::InternalLoad(TESFile* file)
{
    if (file->GetTESChunk() == kCNAM) {
        uint32_t referenceID;
        memset(&referenceID, 0, sizeof(referenceID));
        file->GetChunkData(&referenceID, sizeof(referenceID));
        file->NextChunk();
        formID = referenceID;
    }
}
}   // namespace f4m_1406a9c70

// @f4 0x1406a9cc0
// BGSPackageDataLocation::GetDescription   bgspackagedata.cpp:714
namespace f4m_1406a9cd0 {
struct Part;
void PackageLocation_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataLocation_GetDescription();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataLocation_GetDescription()
{
    if (part)
        PackageLocation_GetDescription(part);
}
}   // namespace f4m_1406a9cd0

// @f4 0x1406a9ce0
// BGSPackageDataLocation::AllocateLocation   bgspackagedata.cpp:298
namespace f4m_1406a9cf0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void* Get() = 0;  // vtable +0x8
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* BGSPackageDataLocation_AllocateLocation();
};

// The part's value, or null when there is no part.
void* Owner::BGSPackageDataLocation_AllocateLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9cf0

// @f4 0x1406a9d00
// BGSPackageDataLocation::GetAsPackageLocation   bgspackagedata.cpp:304
namespace f4m_1406a9d10 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* BGSPackageDataLocation_GetAsPackageLocation();
};

// The part's value, or null when there is no part.
void* Owner::BGSPackageDataLocation_GetAsPackageLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9d10

// @f4 0x1406a9d20
// BGSPackageDataLocation::IsRefAtLocation   bgspackagedata.cpp:311
namespace f4m_1406a9d30 {
class Inner_1406a9d30
{
public:
    virtual bool Slot0(void* a, void* b);
    virtual bool Slot1(void* a, void* b);
    virtual bool Slot2(void* a, void* b);
    virtual bool Slot3(void* a, void* b);
};

class Provider_1406a9d30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Inner_1406a9d30* GetInner();
};

class Owner_1406a9d30
{
public:
    char pad[0x18];
    Provider_1406a9d30* provider; // 0x18
    bool BGSPackageDataLocation_IsRefAtLocation(void* a, void* b);
};

bool Owner_1406a9d30::BGSPackageDataLocation_IsRefAtLocation(void* a, void* b)
{
    bool result = false;
    if (provider)
    {
        Inner_1406a9d30* inner = provider->GetInner();
        if (inner)
            result = inner->Slot3(a, b);
    }
    return result;
}
}   // namespace f4m_1406a9d30

// @f4 0x1406a9e20
// BGSPackageDataLocation::QIsCurrLoc   bgspackagedata.cpp:343
namespace f4m_1406a9e30 {
extern "C" {
    uint32_t PackageLocation_GetLocType(void* param);
}

struct FUN_1406a9e30_Param {
    uint8_t unk00[0x10];
    void* target;
};

bool BGSPackageDataLocation_QIsCurrLoc(FUN_1406a9e30_Param* self) {
    uint32_t result = PackageLocation_GetLocType(self->target);
    return (result == 2);
}
}   // namespace f4m_1406a9e30

// @f4 0x1406a9e40
// BGSPackageDataLocation::SaveGame   bgspackagedata.cpp:723
namespace f4m_1406a9e50 {
// BGSPackageDataLocation_SaveGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e50 {
    uint64_t unk00;  // 00

    void PackageLocation_SaveGame();
};

struct Object_1406a9e50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e50* inner;  // 10

    void BGSPackageDataLocation_SaveGame();
};

void Object_1406a9e50::BGSPackageDataLocation_SaveGame()
{
    inner->PackageLocation_SaveGame();
}
}   // namespace f4m_1406a9e50

// @f4 0x1406a9e50
// BGSPackageDataLocation::LoadGame   bgspackagedata.cpp:730
namespace f4m_1406a9e60 {
// BGSPackageDataLocation_LoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e60 {
    uint64_t unk00;  // 00

    void PackageLocation_LoadGame();
};

struct Object_1406a9e60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e60* inner;  // 10

    void BGSPackageDataLocation_LoadGame();
};

void Object_1406a9e60::BGSPackageDataLocation_LoadGame()
{
    inner->PackageLocation_LoadGame();
}
}   // namespace f4m_1406a9e60

// @f4 0x1406a9e60
// BGSPackageDataLocation::InitLoadGame   bgspackagedata.cpp:737
namespace f4m_1406a9e70 {
// src: RTTI .?AVBGSPackageDataLocation@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocation {
public:
    virtual void BGSPackageDataLocation_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocation::BGSPackageDataLocation_InitLoadGame()
{
}
}   // namespace f4m_1406a9e70

// @f4 0x1406a9e70
// BGSPackageDataLocation::InternalLoad   bgspackagedata.cpp:272
namespace f4m_1406a9e80 {
enum CHUNK_ID { CHUNK_PLDT = 0x54444c50 };
struct PACK_LOC_FILE { uint64_t a; uint64_t b; };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class PackageLocation
{
public:
    explicit PackageLocation(PACK_LOC_FILE* apData);
    virtual ~PackageLocation();

    PackageLocation& operator=(const PackageLocation& o)
    {
        type = o.type;
        radius = o.radius;
        unk10 = o.unk10;
        u.pData = o.u.pData;
        u.handle = o.u.handle;
        u.value = o.u.value;
        u.pData2 = o.u.pData2;
        u.pData3 = o.u.pData3;
        u.handle2 = o.u.handle2;
        u.value2 = o.u.value2;
        u.index = o.u.index;
        return *this;
    }

    uint8_t type;     // 08
    uint32_t radius;  // 0C
    uint32_t unk10;   // 10
    union {
        void* pData;
        uint32_t handle;
        uint32_t value;
        void* pData2;
        void* pData3;
        uint32_t handle2;
        uint32_t value2;
        uint8_t index;
    } u;              // 18
};

class IPackageDataAIWorldLocationHandle { };

class BGSPackageDataLocation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void InternalLoad(TESFile* apFile);
    uint8_t pad[0x10];
    PackageLocation* pData;  // 0x18
};

// src: PC_PDB_2019 0x1406a9e80
void BGSPackageDataLocation::InternalLoad(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_PLDT) {
        PACK_LOC_FILE PLData = { 0, 0 };
        apFile->GetChunkData(&PLData, 16);
        apFile->NextChunk();
        *pData = PackageLocation(&PLData);
    }
}
}   // namespace f4m_1406a9e80

// @f4 0x1406a9f70
// BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper   bgspackagedata.cpp:359
namespace f4m_1406a9f80 {
struct Object;

struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern void* DAT_142ceeab8[];
extern void* DAT_142ceeae8[];

Object* BGSPackageDataLocationWrapper_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142ceeab8;
	apThis->pVtable8 = DAT_142ceeae8;
	return apThis;
}
}   // namespace f4m_1406a9f80

// @f4 0x1406a9fa0
// BGSPackageDataLocationWrapper::~BGSPackageDataLocationWrapper   bgspackagedata.cpp:363
namespace f4m_1406a9fb0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142ceeab8[];
extern uint8_t DAT_142ceeae8[];
uint64_t BSTSingletonImplicit_QInstance();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSPackageDataLocationWrapper_dtor(uint64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  value1 = (int64_t *)argument1[2];
  *argument1 = (uint64_t)DAT_142ceeab8;
  argument1[1] = (uint64_t)DAT_142ceeae8;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    value3 = BSTSingletonImplicit_QInstance();
    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));
    if (value4 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));
    }
  }
  argument1[1] = (uint64_t)DAT_142cee048;
  *argument1 = (uint64_t)DAT_142cee0b8;
  return;
}
}   // namespace f4m_1406a9fb0

// @f4 0x1406aa030
// BGSPackageDataLocationWrapper::InitItem   bgspackagedata.cpp:368
namespace f4m_1406aa040 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_InitItem()
{
}
}   // namespace f4m_1406aa040

// @f4 0x1406aa040
// BGSPackageDataLocationWrapper::Load   bgspackagedata.cpp:376
namespace f4m_1406aa050 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Load()
{
}
}   // namespace f4m_1406aa050

// @f4 0x1406aa050
// BGSPackageDataLocationWrapper::Copy   bgspackagedata.cpp:380
namespace f4m_1406aa060 {
// Forward declarations for callee functions
extern "C" void* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
extern "C" void* __fastcall BSTFactoryManager_GetFactory(void* manager, void* type_name);  // BSTFactoryManager::GetFactory

// IPackageData: base interface
struct IPackageData
{
    void** vtable;
};

// IAIWorldLocation: interface for AI world locations
struct IAIWorldLocation
{
    void** vtable;
};

// IBSTCreator: factory interface
struct IBSTCreator
{
    void** vtable;
};

// BGSPackageDataLocationWrapper: wraps an IAIWorldLocation pointer
struct BGSPackageDataLocationWrapper
{
    void** vtable;
    IAIWorldLocation* pLocation;  // src: PDB 1.10.155
};

// BGSPackageDataLocationWrapper::Copy  // src: PDB 1.10.155
void __fastcall BGSPackageDataLocationWrapper_Copy(BGSPackageDataLocationWrapper* thisPtr, const IPackageData* apSource)
{
    void** vtblThis = thisPtr->vtable;
    void* qTypeThis = ((void*(__fastcall*)(BGSPackageDataLocationWrapper*))vtblThis[11])(thisPtr);

    void** vtblSource = apSource->vtable;
    void* qTypeSource = ((void*(__fastcall*)(const IPackageData*))vtblSource[11])(apSource);

    if (*(void**)qTypeSource == *(void**)qTypeThis)
    {
        IAIWorldLocation* pLocation = thisPtr->pLocation;

        if (pLocation != nullptr)
        {
            void** vtblLoc = pLocation->vtable;
            void* typeName = ((void*(__fastcall*)(IAIWorldLocation*))vtblLoc[23])(pLocation);
            void* manager = BSTSingletonImplicit_QInstance();
            void* factory = BSTFactoryManager_GetFactory(manager, typeName);

            if (factory != nullptr)
            {
                IBSTCreator* creator = (IBSTCreator*)factory;
                ((void(__fastcall*)(IBSTCreator*, IAIWorldLocation*))creator->vtable[2])(creator, pLocation);
            }
        }

        IAIWorldLocation* sourceLocation = ((const BGSPackageDataLocationWrapper*)apSource)->pLocation;
        thisPtr->pLocation = ((IAIWorldLocation*(__fastcall*)(IAIWorldLocation*))sourceLocation->vtable[1])(sourceLocation);
    }
}
}   // namespace f4m_1406aa060

// @f4 0x1406aa0f0
// BGSPackageDataLocationWrapper::Compare   bgspackagedata.cpp:393
namespace f4m_1406aa100 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Compare()
{
    return true;
}
}   // namespace f4m_1406aa100

// @f4 0x1406aa100
// BGSPackageDataLocationWrapper::Validate   bgspackagedata.cpp:399
namespace f4m_1406aa110 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_Validate()
{
    return true;
}
}   // namespace f4m_1406aa110

// @f4 0x1406aa110
// BGSPackageDataLocationWrapper::RemapInterruptData   bgspackagedata.cpp:406
namespace f4m_1406aa120 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_RemapInterruptData()
{
}
}   // namespace f4m_1406aa120

// @f4 0x1406aa120
// BGSPackageDataLocationWrapper::SaveGame   bgspackagedata.cpp:410
namespace f4m_1406aa130 {
class PinnedArrayAllocator;
void BGSAIWorldLocation_SaveLocation(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BGSPackageDataLocationWrapper_SaveGame();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BGSPackageDataLocationWrapper_SaveGame()
{
    BGSAIWorldLocation_SaveLocation(allocator);
}
}   // namespace f4m_1406aa130

// @f4 0x1406aa130
// BGSPackageDataLocationWrapper::LoadGame   bgspackagedata.cpp:416
namespace f4m_1406aa140 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 BGSAIWorldLocation_LoadLocation(unsigned __int64);

void BGSPackageDataLocationWrapper_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BGSAIWorldLocation_LoadLocation(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u8 = v0;
}
}   // namespace f4m_1406aa140

// @f4 0x1406aa160
// BGSPackageDataLocationWrapper::InitLoadGame   bgspackagedata.cpp:422
namespace f4m_1406aa170 {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void BGSPackageDataLocationWrapper_InitItem();  // vtable slot 1
    virtual void BGSPackageDataLocationWrapper_Load();  // vtable slot 2
    virtual bool BGSPackageDataLocationWrapper_Compare();  // vtable slot 4
    virtual bool BGSPackageDataLocationWrapper_Validate();  // vtable slot 5
    virtual void BGSPackageDataLocationWrapper_RemapInterruptData();  // vtable slot 6
    virtual void BGSPackageDataLocationWrapper_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_InitLoadGame()
{
}
}   // namespace f4m_1406aa170

// @f4 0x1406aa170
// BGSPackageDataLocationWrapper::GetDescription   bgspackagedata.cpp:441
namespace f4m_1406aa180 {
extern "C" int BSStringT_SPrintF(void* bsString, const char* format, ...);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char DAT_142ceec70[];

struct Obj_1406aa180 {
    uint64_t unk00;
    void* inner;
};

extern "C" int BGSPackageDataLocationWrapper_GetDescription(Obj_1406aa180* self, void* bsString)
{
    void* inner = self->inner;
    void** vtbl = *reinterpret_cast<void***>(inner);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xB8 / 8])(inner);
    const char* resolved = BSFixedString_QString(const_cast<char*>(name));
    return BSStringT_SPrintF(bsString, DAT_142ceec70, resolved);
}
}   // namespace f4m_1406aa180

// @f4 0x1406aa1b0
// BGSPackageDataLocationWrapper::QType   bgspackagedata.cpp:447
namespace f4m_1406aa1c0 {
class BSFixedString;
extern BSFixedString kPackageDataLocationWrapperTypeName_f;

class BGSPackageDataLocationWrapper {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataLocationWrapper::GetTypeName() const
{
    return kPackageDataLocationWrapperTypeName_f;
}
}   // namespace f4m_1406aa1c0

// @f4 0x1406aa1c0
// BGSPackageDataLocationWrapper::AllocateLocation   bgspackagedata.cpp:456
namespace f4m_1406aa1d0 {
// BGSPackageDataLocationWrapper_AllocateLocation: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1406aa1d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1406aa1d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406aa1d0* inner;  // 10

    void BGSPackageDataLocationWrapper_AllocateLocation();
};

void Object_1406aa1d0::BGSPackageDataLocationWrapper_AllocateLocation()
{
    inner->Unk01();
}
}   // namespace f4m_1406aa1d0

// @f4 0x1406aa1e0
// BGSPackageDataLocationWrapper::GetAsPackageLocation   bgspackagedata.cpp:474
namespace f4m_1406aa1f0 {
class BGSPackageDataLocationWrapper;

int BGSPackageDataLocationWrapper_GetAsPackageLocation(const BGSPackageDataLocationWrapper*)
{
    return 0;
}
}   // namespace f4m_1406aa1f0

// @f4 0x1406aa1f0
// BGSPackageDataLocationWrapper::IsRefAtLocation   bgspackagedata.cpp:462
namespace f4m_1406aa200 {
class FUN_1406aa200_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual bool Handle(void* value); // 0x28
};

// Reasoned: asks the handler at 0x10 (false without one; the first argument is not used).
struct FUN_1406aa200_Owner
{
    bool BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value);

    uint8_t                 unk00[0x10];
    FUN_1406aa200_Handler* handler; // 0x10
};

bool FUN_1406aa200_Owner::BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value)
{
    if (handler)
        return handler->Handle(value);
    return false;
}
}   // namespace f4m_1406aa200

// @f4 0x1406aa210
// BGSPackageDataLocationWrapper::QTypeS   bgspackagedata.cpp:480
namespace f4m_1406aa220 {
extern void* kPackageDataLocationWrapperTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fd8.
void* BGSPackageDataLocationWrapper_QTypeS()
{
    return &kPackageDataLocationWrapperTypeName_f;
}
}   // namespace f4m_1406aa220

// @f4 0x1406aa220
// BGSPackageDataTargetSelector::GetDescription   bgspackagedata.cpp:744
namespace f4m_1406aa230 {
void PackageTarget_GetDescription(void* selector);

// src: RTTI (BGSPackageDataTargetSelector, virtual slot 10)
class BGSPackageDataTargetSelector
{
public:
    char pad00[0x10];
    void* selector;   // 0x10

    void BGSPackageDataTargetSelector_GetDescription();
};

// Forwards to PackageTarget_GetDescription for the selector, when there is one.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_GetDescription()
{
    if (selector)
        PackageTarget_GetDescription(selector);
}
}   // namespace f4m_1406aa230

// @f4 0x1406aa240
// BGSPackageDataTargetSelector::SaveGame   bgspackagedata.cpp:753
namespace f4m_1406aa250 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_SaveGame()
{
}
}   // namespace f4m_1406aa250

// @f4 0x1406aa250
// BGSPackageDataTargetSelector::LoadGame   bgspackagedata.cpp:760
namespace f4m_1406aa260 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_LoadGame()
{
}
}   // namespace f4m_1406aa260

// @f4 0x1406aa260
// BGSPackageDataTargetSelector::InitLoadGame   bgspackagedata.cpp:767
namespace f4m_1406aa270 {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void BGSPackageDataTargetSelector_SaveGame();  // vtable slot 7
    virtual void BGSPackageDataTargetSelector_LoadGame();  // vtable slot 8
    virtual void BGSPackageDataTargetSelector_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_InitLoadGame()
{
}
}   // namespace f4m_1406aa270

// @f4 0x1406aa270
// BGSPackageDataTargetSelector::InternalLoad   bgspackagedata.cpp:496
namespace f4m_1406aa280 {
class TESFile;

struct PACK_TARG_FILE_ALT
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
};

struct PACK_TARG_FILE
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiField0C;
};

struct PackageTarget
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
};

extern "C" uint32_t TESFile_GetTESChunk(TESFile* apFile);
extern "C" bool TESFile_NextChunk(TESFile* apFile);
extern "C" bool TESFile_GetChunkData(TESFile* apFile, void* apData, uint32_t auiSize);
extern "C" PackageTarget* PackageTarget_ctor(PackageTarget* apTarget, PACK_TARG_FILE* apData);
extern "C" PackageTarget* PackageTarget_ctor_2(PackageTarget* apTarget, PACK_TARG_FILE_ALT* apData);
extern "C" void PackageTarget_dtor(PackageTarget* apTarget);

class BGSPackageDataTargetSelector
{
public:
    virtual void InternalLoad(TESFile* apFile);

    void* pReserved08;
    PackageTarget* pTarget;
};

// src: PC_PDB_2019 0x1406aa280
void BGSPackageDataTargetSelector::InternalLoad(TESFile* apFile)
{
    uint32_t eChunk = TESFile_GetTESChunk(apFile);
    if (eChunk == 0x41445450)
    {
        PACK_TARG_FILE_ALT kData;
        memset(&kData, 0, sizeof(kData));
        TESFile_GetChunkData(apFile, &kData, sizeof(kData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor_2(&kTemp, &kData);
        PackageTarget_dtor(&kTemp);
    }
    else if (eChunk == 0x54445450)
    {
        PACK_TARG_FILE kData;
        memset(&kData, 0, sizeof(kData));
        TESFile_GetChunkData(apFile, &kData, sizeof(kData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor(&kTemp, &kData);
        PackageTarget_dtor(&kTemp);
    }
}
}   // namespace f4m_1406aa280

// @f4 0x1406aa340
// UnitTestBGSPackageDataFactory   bgspackagedata.cpp:544
namespace f4m_1406aa350 {
struct ValueInterface {
  void *methods;
};
struct ReferenceBase {
  void *methods;
};
struct ReferenceValue : ReferenceBase, ValueInterface {};
struct Factory {
  virtual void destroy() = 0;
  virtual ValueInterface *getValue() = 0;
};
struct Binding {
  const char *key;
  Factory *factory;
  Binding *next;
};
extern void BSCRC32_GenerateCRC(unsigned *, const char *, unsigned);
struct Registry {
  void *allocator;
  unsigned state, capacity, freeCount, nextFree;
  Binding *sentinel;
  Binding localBuckets[256];
  Binding *entries;
  Binding *find(const char *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    if (entries) {
      Binding *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry || entry == sentinel)
            return 0;
        }
        return entry;
      }
    }
    return 0;
  }
  bool locate(const char *const &key, Binding *&result) {
    result = find(key);
    return result != 0;
  }
  void lookup(const char *const &key, ValueInterface *&result) {
    Binding *entry = 0;
    locate(key, entry);
    if (entry && entry->factory)
      result = entry->factory->getValue();
  }
};
extern Registry *BSTSingletonImplicit_QInstance_2();
extern const char *kPackageDataRefTypeName_f, *kPackageDataIntTypeName_f, *kPackageDataFloatTypeName_f,
    *kPackageDataBoolTypeName_f;
struct ValueList {
  void *state[4];
  void BGSPackageDataList_ctor();
  void BGSPackageDataList_dtor();
  void BGSPackageDataList_Add(void *, unsigned char);
  void BGSPackageDataList_DeleteData();
};
void UnitTestBGSPackageDataFactory() {
  ValueList list;
  list.BGSPackageDataList_ctor();
  ValueInterface *value = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataRefTypeName_f, value);
  ReferenceValue *reference = static_cast<ReferenceValue *>(value);
  list.BGSPackageDataList_Add(static_cast<ValueInterface *>(reference), 255);
  ValueInterface *integer = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataIntTypeName_f, integer);
  list.BGSPackageDataList_Add(integer, 255);
  ValueInterface *number = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataFloatTypeName_f, number);
  list.BGSPackageDataList_Add(number, 255);
  ValueInterface *boolean = 0;
  BSTSingletonImplicit_QInstance_2()->lookup(kPackageDataBoolTypeName_f, boolean);
  list.BGSPackageDataList_Add(boolean, 255);
  list.BGSPackageDataList_DeleteData();
  list.BGSPackageDataList_dtor();
}
}   // namespace f4m_1406aa350

// @f4 0x1406aa5f0
// <lambda_ab0418bf8f018c0182175bd83ff90201>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406aa600 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ab0418bf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa600

// @f4 0x1406aa670
// <lambda_7d4d007a422633b5a2e72a841c213770>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406aa680 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7d4d007a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406aa680

// @f4 0x1406aa720
// <lambda_d1926287e9bff77933e08bbbd2c0a97b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406aa730 {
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

bool lambda_d1926287_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406aa730

// @f4 0x1406aa770
// <lambda_d1926287e9bff77933e08bbbd2c0a97b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406aa780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1926287(ManagedObject* const& object)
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
}   // namespace f4m_1406aa780

// @f4 0x1406aa7f0
// <lambda_3afa466a32cbc75092a3ae7ac4f553b5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406aa800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3afa466a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406aa800

// @f4 0x1406aa810
// <lambda_3afa466a32cbc75092a3ae7ac4f553b5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406aa820 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3afa466a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406aa820

// @f4 0x1406aa8a0
// <lambda_e0539b55c3d6584b3251c2792a926a48>::operator()   aiprocess.h:1441
namespace f4m_1406aa8b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406aa8b0 {
    TESForm* form;
};

struct FormTypeCollector1406aa8b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406aa8b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406aa8b0(FormTypeCollector1406aa8b0* collector, const FormEntry1406aa8b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406aa8b0

// @f4 0x1406aa8e0
// <lambda_8502e2d737769d46a8bf1f97ec27612d>::operator()   aiprocess.h:1453
namespace f4m_1406aa8f0 {
void BSTArray_Add_2(void* object);

struct Holder_1406aa8f0
{
    void* object; // 0x00
};

struct Visitor_1406aa8f0
{
    uint32_t lambda_8502e2d7_op_call();

    Holder_1406aa8f0* holder; // 0x00
};

// Processes the held object; always asks to continue.
uint32_t Visitor_1406aa8f0::lambda_8502e2d7_op_call()
{
    BSTArray_Add_2(holder->object);
    return 1;
}
}   // namespace f4m_1406aa8f0

// @f4 0x1406aa920
// <lambda_79b180f17d8742dfe820df36091aa169>::operator()   aiprocess.h:1441
namespace f4m_1406aa930 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_79b180f1_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406aa930

// @f4 0x1406ab100
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>   bgsnamedpackagedata.h:332
namespace f4m_1406ab110 {
// src: RTTI - constructor of BGSPackageDataBasicTemplate<IPackageData, int,
// kPackageDataIntTypeName, iPackageDataIntDefault>.  The named base installs
// its vtable and reference first, then the derived template installs its own
// vtable and zero-initializes the integer value.

extern "C" char  DAT_142cee258[];   // vtable: BGSNamedPackageData<IPackageData>
extern "C" char  DAT_142cee4b8[];   // vtable: BGSPackageDataBasicTemplate<...>
extern "C" void  BSFixedString_ctor(void* reference);

struct IntPackageData
{
    void*    vtable;     // 0x00
    uint64_t reference;  // 0x08 - bound by the shared reference initializer
    uint32_t value;      // 0x10 - the package's integer value
};

// src: reasoned name from the RTTI vtable the function installs.
IntPackageData* ConstructIntPackageData(IntPackageData* self)
{
    self->vtable = DAT_142cee258;
    self->reference = 1;
    uint64_t* reference = &self->reference;
    if (reference)
        BSFixedString_ctor(reference);
    self->value = 0;
    self->vtable = DAT_142cee4b8;
    return self;
}
}   // namespace f4m_1406ab110

// @f4 0x1406ab140
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>   bgsnamedpackagedata.h:332
namespace f4m_1406ab150 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee338[];

uint64_t BGSPackageDataBasicTemplate_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
    return arg1;
}
}   // namespace f4m_1406ab150

// @f4 0x1406ab2d0
// BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::BGSPackageDataSaveableTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>
namespace f4m_1406ab2e0 {
// Constructor of BGSPackageDataSaveableTemplate<IPackageData, int, ...> (src: RTTI vtable names).

class BSFixedString
{
public:
    void* data;
};

void BSFixedString_ctor(BSFixedString* a_name) throw();

// Registers a name in place; its storage already holds the initial flag bit.
class PackageName : public BSFixedString
{
public:
    PackageName() { BSFixedString_ctor(this); }
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

class IPackageData
{
public:
    virtual ~IPackageData() {}
    virtual void ResetValue();
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    // The name starts out with only its flag bit set and is then registered.
    BGSNamedPackageData()
    {
        packageName.data = reinterpret_cast<void*>(static_cast<unsigned __int64>(1));
        new (&packageName) PackageName();
    }

    virtual void ResetValue();

    BSFixedString packageName;
};

template <class T, class V, const BSFixedString& TypeName, const int* Default>
class BGSPackageDataSaveableTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataSaveableTemplate() :
        value(0)
    {
    }

    virtual void ResetValue();

    V value;
};

template BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::BGSPackageDataSaveableTemplate();
}   // namespace f4m_1406ab2e0

// @f4 0x1406ab310
// BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::BGSPackageDataSaveableTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDe
namespace f4m_1406ab320 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee3b8[];

uint64_t BGSPackageDataSaveableTemplate_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
    return arg1;
}
}   // namespace f4m_1406ab320

// @f4 0x1406ab480
// BGSPackageDataFloat::BGSPackageDataFloat
namespace f4m_1406ab490 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee438[];

uint64_t BGSPackageDataFloat_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
    return arg1;
}
}   // namespace f4m_1406ab490

// @f4 0x1406ab4c0
// BGSPackageDataInt::BGSPackageDataInt
namespace f4m_1406ab4d0 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee5b8[];

uint64_t BGSPackageDataInt_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
        return arg1;
    }
    BSFixedString_ctor((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
    return arg1;
}
}   // namespace f4m_1406ab4d0

// @f4 0x1406acad0
// BGSPackageDataLocationWrapper::`scalar deleting destructor'
namespace f4m_1406acae0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataLocationWrapper_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataLocationWrapper_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataLocationWrapper_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acae0

// @f4 0x1406acf10
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::Compare   bgsnamedpackagedata.h:356
namespace f4m_1406acf20 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735040[];
extern unsigned char DAT_143735100[];

// Runtime helper used by dynamic_cast; returns a pointer to the requested subobject.
extern "C" struct PackageView* RTDynamicCast(const void* object, int vfOffset,
                                             const unsigned char* fromType,
                                             const unsigned char* toType,
                                             int isReference);

// Layout of a package datum: AI-world-location and package vtables, name/flags word, value.
struct PackageView {
    void*    locationVftable;  // 0x00
    void*    packageVftable;   // 0x08
    uint64_t nameAndFlags;     // 0x10
    uint32_t data;             // 0x18
};

// Local holder that keeps the comparison result in a register across the branch.
struct CompareResult {
    bool value;
};

// src: PDB 1.10.155  BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,kPackageDataRefTypeName,0>::Compare
struct BGSPackageDataBasicTemplate {
    bool Compare(const void* apCompare);
};

bool BGSPackageDataBasicTemplate::Compare(const void* apCompare)
{
    PackageView* thisView = (PackageView*)this;
    PackageView* named = RTDynamicCast(apCompare, 0, DAT_143734e60, DAT_143735100, 0);
    CompareResult holder;
    holder.value = (named == nullptr) ||
        (((named->nameAndFlags ^ (uint64_t)thisView->packageVftable) & ~3ULL) != 0);
    bool result = holder.value;
    if (!result)
    {
        PackageView* typed = RTDynamicCast(apCompare, 0, DAT_143734e60, DAT_143735040, 0);
        result = (typed == nullptr) || ((uint32_t)thisView->nameAndFlags != typed->data);
    }
    return result;
}
}   // namespace f4m_1406acf20

// @f4 0x1406acfb0
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::Compare   bgsnamedpackagedata.h:356
namespace f4m_1406acfc0 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

// src: PC_PDB_2019 (BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>: the value at 0x10)
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    DataT Data;
};

// Whether the other package data differs from this one (in name, type or value).
// src: PC_PDB_2019 0x1406acfc0
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
bool BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<T>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataBasicTemplate* pOther = dynamic_cast<const BGSPackageDataBasicTemplate*>(apCompare);
        bDiffers = !pOther || Data != pOther->Data;
    }
    return bDiffers;
}

template class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>;
}   // namespace f4m_1406acfc0

// @f4 0x1406ad0f0
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::Compare   bgsnamedpackagedata.h:488
namespace f4m_1406ad100 {
// src: PC_PDB_2019 0x1406ad100

// The interface every piece of package data implements.
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// A resolved package target: what the package acts on.
class PackageTarget
{
public:
    bool Compare(PackageTarget* apTarget);
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataTargetSelectorTypeName;

// Package data that carries a name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
    uintptr_t m_name;   // 0x08
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    Target* m_pPointer;   // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
    const BGSNamedPackageData<Base>* pNamed =
        dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
    bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ this->m_name) & ~(uintptr_t)3) != 0;
    if (bDiffers << 1)
        return bDiffers;

    const BGSPackageDataPointerTemplate* pOther =
        dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
    if (pOther == 0 || this->m_pPointer->Compare(pOther->m_pPointer))
        return true;
    return false;
}

template class BGSPackageDataPointerTemplate<IPackageData, PackageTarget,
                                             kPackageDataTargetSelectorTypeName>;
}   // namespace f4m_1406ad100

// @f4 0x1406ad190
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::Compare   bgsnamedpackagedata.h:488
namespace f4m_1406ad1a0 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735140[];
extern unsigned char DAT_1437351e0[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
bool PackageLocation_Compare(__int64, __int64);

struct IPackageData;
struct IPackageDataAIWorldLocationHandle;
struct PackageLocation;
struct BSFixedString;

// src: PDB 1.10.155  kPackageDataLocationTypeName
extern const BSFixedString kPackageDataLocationTypeName;

template <class T, class U, const BSFixedString& Name>
struct BGSPackageDataPointerTemplate
{
    bool Compare(const IPackageData* apCompare) const;
};

// src: PDB 1.10.155  BGSNamedPackageData<IPackageDataAIWorldLocationHandle>
struct PackageDataLocation
{
    unsigned char reserved[8];
    const void* vftable;
    PackageLocation* nameAndFlags;
};

// src: PDB 1.10.155  BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>
struct NamedPackageData
{
    unsigned char reserved[0x10];
    const void* vftable;
    PackageLocation* location;
};

// src: PC_PDB_2019 0x1406ad1a0
bool BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Compare(const IPackageData* apCompare) const
{
    const PackageDataLocation* self = (const PackageDataLocation*)this;
    NamedPackageData* named = (NamedPackageData*)RTDynamicCast(
        (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_1437351e0, 0);
    bool result = named == nullptr
        || (((__int64)named->vftable ^ (__int64)self->vftable) & ~(__int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!result)
    {
        NamedPackageData* casted = (NamedPackageData*)RTDynamicCast(
            (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_143735140, 0);
        if (casted != nullptr)
        {
            if (PackageLocation_Compare((__int64)self->nameAndFlags, (__int64)casted->location))
                return true;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return false;
        }
        return true;
    }
    return result;
}
}   // namespace f4m_1406ad1a0

// @f4 0x1406ad5b0
// BSTDerivedCreator<BGSPackageDataFloat,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad5c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataFloat() : value(0.0f) {}
    virtual ~BGSPackageDataFloat();
private:
    float value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad5c0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::Create() const;
}   // namespace f4m_1406ad5c0

// @f4 0x1406ad630
// BSTDerivedCreator<BGSPackageDataInt,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad640 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataInt() : value(0) {}
    virtual ~BGSPackageDataInt();
private:
    int value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad640
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataInt, IPackageData>::Create() const;
}   // namespace f4m_1406ad640

// @f4 0x1406ad720
// BSTDerivedCreator<BGSPackageDataLocationWrapper,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406ad730 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class PackageLocation;

class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    BGSPackageDataLocationWrapper() : location(0) {}
    virtual ~BGSPackageDataLocationWrapper();
    PackageLocation* location;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1406ad730
IPackageData* BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Create() const
{
    return new BGSPackageDataLocationWrapper;
}
}   // namespace f4m_1406ad730

// @f4 0x1406ad9c0
// BGSAIWorldLocationFactory::DestroySafe   iaiworldlocation.h:148
namespace f4m_1406ad9d0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

extern "C" void BGSAIWorldLocationFactory_DestroySafe(void* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *FnB8)(void*);
    void* r = reinterpret_cast<FnB8>(vtable[0xb8 / 8])(self);
    void* a = BSTSingletonImplicit_QInstance();
    void* obj = BSTFactoryManager_GetFactory(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[0x10 / 8])(obj, self);
    }
}
}   // namespace f4m_1406ad9d0

// @f4 0x1406adf90
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::QData   bgsnamedpackagedata.h:387
namespace f4m_1406adfa0 {
// BGSPackageDataBasicTemplate_QData: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406adfa0 {
    Handle_1406adfa0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406adfa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406adfa0 BGSPackageDataBasicTemplate_QData();
};

Handle_1406adfa0 Object_1406adfa0::BGSPackageDataBasicTemplate_QData()
{
    return Handle_1406adfa0(handle);
}
}   // namespace f4m_1406adfa0

// @f4 0x1406adfa0
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::QData   bgsnamedpackagedata.h:558
namespace f4m_1406adfb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSPackageDataPointerTemplate_QData(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406adfb0

// @f4 0x1406ae010
// BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,kPackageDataRefTypeName,0>::QTypeS   bgsnamedpackagedata.h:383
namespace f4m_1406ae020 {
extern void* kPackageDataRefTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fa8.
void* BGSPackageDataBasicTemplate_QTypeS()
{
    return &kPackageDataRefTypeName_f;
}
}   // namespace f4m_1406ae020

// @f4 0x1406ae020
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>::QTypeS   bgsnamedpackagedata.h:554
namespace f4m_1406ae030 {
extern void* kPackageDataLocationTypeName_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fc8.
void* BGSPackageDataPointerTemplate_QTypeS()
{
    return &kPackageDataLocationTypeName_f;
}
}   // namespace f4m_1406ae030

// @f4 0x142a56090
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a560a0 {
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
}   // namespace f4m_142a560a0

// @f4 0x142a560c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a560d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a560d0

// @f4 0x142a560d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a560e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a560e0

// @f4 0x142a560e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a560f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a560f0

// @f4 0x142a560f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a56100 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a56100

// @f4 0x142a56100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a56110 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a56110

// @f4 0x142a56110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a56120 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a56120

// @f4 0x142a56120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a56130 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a56130

// @f4 0x142a56130
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a56140 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a56140

// @f4 0x142a56190
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a561a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a561a0

// @f4 0x142a561a0
// `dynamic initializer for 'autoRegBGSPackageDataBool''   bgspackagedata.cpp:532
namespace f4m_142a561b0 {
struct BSTScatterTable_142a561b0 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a561b0 {
    uint64_t pad;
    BSTScatterTable_142a561b0 table;
};

struct NoOpPreviousValueFunctor_142a561b0 {};

extern "C" {
    extern void* autoRegBGSPackageDataBool_f;
    extern uint64_t kPackageDataBoolTypeName_f;
    extern const void* DAT_142ceeed0[];
    void destroy_autoRegBGSPackageDataBool();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a561b0& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a561b0* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a561b0& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a561b0* tbl);
}

static inline void InsertEntry_142a561b0(BSTScatterTable_142a561b0* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a561b0 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a561b0
int InitCreator_142a561b0() {
    {
        void* creator = &autoRegBGSPackageDataBool_f;
        BSTFactoryManager_142a561b0& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a561b0(&mgr.table, kPackageDataBoolTypeName_f, creator);
        autoRegBGSPackageDataBool_f = const_cast<void*>(static_cast<const void*>(DAT_142ceeed0));
    }
    return atexit(destroy_autoRegBGSPackageDataBool);
}
}   // namespace f4m_142a561b0

// @f4 0x142a56270
// `dynamic initializer for 'autoRegBGSPackageDataFloat''   bgspackagedata.cpp:530
namespace f4m_142a56280 {
struct BSTScatterTable_142a56280 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56280 {
    uint64_t pad;
    BSTScatterTable_142a56280 table;
};

struct NoOpPreviousValueFunctor_142a56280 {};

extern "C" {
    extern void* autoRegBGSPackageDataFloat_f;
    extern uint64_t kPackageDataFloatTypeName_f;
    extern const void* DAT_142ceee10[];
    void destroy_autoRegBGSPackageDataFloat();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56280& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56280* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56280& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56280* tbl);
}

static inline void InsertEntry_142a56280(BSTScatterTable_142a56280* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56280 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56280
int InitCreator_142a56280() {
    {
        void* creator = &autoRegBGSPackageDataFloat_f;
        BSTFactoryManager_142a56280& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56280(&mgr.table, kPackageDataFloatTypeName_f, creator);
        autoRegBGSPackageDataFloat_f = const_cast<void*>(static_cast<const void*>(DAT_142ceee10));
    }
    return atexit(destroy_autoRegBGSPackageDataFloat);
}
}   // namespace f4m_142a56280

// @f4 0x142a56340
// `dynamic initializer for 'autoRegBGSPackageDataInt''   bgspackagedata.cpp:531
namespace f4m_142a56350 {
struct BSTScatterTable_142a56350 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56350 {
    uint64_t pad;
    BSTScatterTable_142a56350 table;
};

struct NoOpPreviousValueFunctor_142a56350 {};

extern "C" {
    extern void* autoRegBGSPackageDataInt_f;
    extern uint64_t kPackageDataIntTypeName_f;
    extern const void* DAT_142ceee70[];
    void destroy_autoRegBGSPackageDataInt();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56350& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56350* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56350& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56350* tbl);
}

static inline void InsertEntry_142a56350(BSTScatterTable_142a56350* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56350 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56350
int InitCreator_142a56350() {
    {
        void* creator = &autoRegBGSPackageDataInt_f;
        BSTFactoryManager_142a56350& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56350(&mgr.table, kPackageDataIntTypeName_f, creator);
        autoRegBGSPackageDataInt_f = const_cast<void*>(static_cast<const void*>(DAT_142ceee70));
    }
    return atexit(destroy_autoRegBGSPackageDataInt);
}
}   // namespace f4m_142a56350

// @f4 0x142a56410
// `dynamic initializer for 'autoRegBGSPackageDataLocation''   bgspackagedata.cpp:527
namespace f4m_142a56420 {
struct BSTScatterTable_142a56420 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56420 {
    uint64_t pad;
    BSTScatterTable_142a56420 table;
};

struct NoOpPreviousValueFunctor_142a56420 {};

extern "C" {
    extern void* autoRegBGSPackageDataLocation_f;
    extern uint64_t kPackageDataLocationTypeName_f;
    extern const void* DAT_142ceecf0[];
    void destroy_autoRegBGSPackageDataLocation();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56420& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56420* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56420& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56420* tbl);
}

static inline void InsertEntry_142a56420(BSTScatterTable_142a56420* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56420 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56420
int InitCreator_142a56420() {
    {
        void* creator = &autoRegBGSPackageDataLocation_f;
        BSTFactoryManager_142a56420& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56420(&mgr.table, kPackageDataLocationTypeName_f, creator);
        autoRegBGSPackageDataLocation_f = const_cast<void*>(static_cast<const void*>(DAT_142ceecf0));
    }
    return atexit(destroy_autoRegBGSPackageDataLocation);
}
}   // namespace f4m_142a56420

// @f4 0x142a564e0
// `dynamic initializer for 'autoRegBGSPackageDataLocationSelector''   bgspackagedata.cpp:539
namespace f4m_142a564f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142ceecd0[];
extern unsigned char DAT_142ceecf0[];
extern void* autoRegBGSPackageDataLocationSelector_f;
Object* BSTSingletonImplicit_QInstance_2();
void* BSTScatterTableBase_SetAtImpl_2(void*, void*, void*);
void* BSFixedString_ctor_3(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_f(void (*)());
void destroy_autoRegBGSPackageDataLocationSelector();

void init_autoRegBGSPackageDataLocationSelector()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor_3(&tmp, "LocationSelector");
        autoRegBGSPackageDataLocationSelector_f = DAT_142ceecd0;
        tmp2 = &autoRegBGSPackageDataLocationSelector_f;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance_2();
        BSTScatterTableBase_SetAtImpl_2(&result2->m8, result, &tmp2);
        autoRegBGSPackageDataLocationSelector_f = DAT_142ceecf0;
        BSFixedString_dtor(&tmp);
    }
    atexit_f(destroy_autoRegBGSPackageDataLocationSelector);
}
}   // namespace f4m_142a564f0

// @f4 0x142a56560
// `dynamic initializer for 'autoRegBGSPackageDataLocationWrapper''   bgspackagedata.cpp:534
namespace f4m_142a56570 {
struct BSTScatterTable_142a56570 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56570 {
    uint64_t pad;
    BSTScatterTable_142a56570 table;
};

struct NoOpPreviousValueFunctor_142a56570 {};

extern "C" {
    extern void* autoRegBGSPackageDataLocationWrapper_f;
    extern uint64_t kPackageDataLocationWrapperTypeName_f;
    extern const void* DAT_142ceef30[];
    void destroy_autoRegBGSPackageDataLocationWrapper();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56570& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56570* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56570& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56570* tbl);
}

static inline void InsertEntry_142a56570(BSTScatterTable_142a56570* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56570 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56570
int InitCreator_142a56570() {
    {
        void* creator = &autoRegBGSPackageDataLocationWrapper_f;
        BSTFactoryManager_142a56570& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56570(&mgr.table, kPackageDataLocationWrapperTypeName_f, creator);
        autoRegBGSPackageDataLocationWrapper_f = const_cast<void*>(static_cast<const void*>(DAT_142ceef30));
    }
    return atexit(destroy_autoRegBGSPackageDataLocationWrapper);
}
}   // namespace f4m_142a56570

// @f4 0x142a56630
// `dynamic initializer for 'autoRegBGSPackageDataRefOLD''   bgspackagedata.cpp:529
namespace f4m_142a56640 {
struct BSTScatterTable_142a56640 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56640 {
    uint64_t pad;
    BSTScatterTable_142a56640 table;
};

struct NoOpPreviousValueFunctor_142a56640 {};

extern "C" {
    extern void* autoRegBGSPackageDataRefOLD_f;
    extern uint64_t kPackageDataRefTypeName_f;
    extern const void* DAT_142ceedb0[];
    void destroy_autoRegBGSPackageDataRefOLD();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56640& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56640* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56640& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56640* tbl);
}

static inline void InsertEntry_142a56640(BSTScatterTable_142a56640* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56640 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56640
int InitCreator_142a56640() {
    {
        void* creator = &autoRegBGSPackageDataRefOLD_f;
        BSTFactoryManager_142a56640& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56640(&mgr.table, kPackageDataRefTypeName_f, creator);
        autoRegBGSPackageDataRefOLD_f = const_cast<void*>(static_cast<const void*>(DAT_142ceedb0));
    }
    return atexit(destroy_autoRegBGSPackageDataRefOLD);
}
}   // namespace f4m_142a56640

// @f4 0x142a56700
// `dynamic initializer for 'autoRegBGSPackageDataTargetSelector''   bgspackagedata.cpp:528
namespace f4m_142a56710 {
struct BSTScatterTable_142a56710 {
    uint8_t pad[0x1818];
    void* entries;
};

struct BSTFactoryManager_142a56710 {
    uint64_t pad;
    BSTScatterTable_142a56710 table;
};

struct NoOpPreviousValueFunctor_142a56710 {};

extern "C" {
    extern void* autoRegBGSPackageDataTargetSelector_f;
    extern uint64_t kPackageDataTargetSelectorTypeName_f;
    extern const void* DAT_142ceed50[];
    void destroy_autoRegBGSPackageDataTargetSelector();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a56710& BSTSingletonImplicit_QInstance_2();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a56710* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor_142a56710& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a56710* tbl);
}

static inline void InsertEntry_142a56710(BSTScatterTable_142a56710* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a56710 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56710
int InitCreator_142a56710() {
    {
        void* creator = &autoRegBGSPackageDataTargetSelector_f;
        BSTFactoryManager_142a56710& mgr = BSTSingletonImplicit_QInstance_2();
        InsertEntry_142a56710(&mgr.table, kPackageDataTargetSelectorTypeName_f, creator);
        autoRegBGSPackageDataTargetSelector_f = const_cast<void*>(static_cast<const void*>(DAT_142ceed50));
    }
    return atexit(destroy_autoRegBGSPackageDataTargetSelector);
}
}   // namespace f4m_142a56710

// @f4 0x142a567d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a567e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a567e0

// @f4 0x142a567f0
// `dynamic initializer for 'kPackageDataBoolTypeName''   bgspackagedata.cpp:47
namespace f4m_142a56800 {
class BSFixedString;

extern BSFixedString kPackageDataBoolTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataBoolTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataBoolTypeName()
{
    BSFixedString_ctor_3(&kPackageDataBoolTypeName_f, "Bool");
    atexit_f(destroy_kPackageDataBoolTypeName);
}
}   // namespace f4m_142a56800

// @f4 0x142a56820
// `dynamic initializer for 'kPackageDataFloatTypeName''   bgspackagedata.cpp:46
namespace f4m_142a56830 {
class BSFixedString;

extern BSFixedString kPackageDataFloatTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataFloatTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataFloatTypeName()
{
    BSFixedString_ctor_3(&kPackageDataFloatTypeName_f, "Float");
    atexit_f(destroy_kPackageDataFloatTypeName);
}
}   // namespace f4m_142a56830

// @f4 0x142a56850
// `dynamic initializer for 'kPackageDataIntTypeName''   bgspackagedata.cpp:48
namespace f4m_142a56860 {
extern unsigned char kPackageDataIntTypeName_f[];
void BSFixedString_ctor_3(void*, const char*);
void atexit_f(void (*)());
void destroy_kPackageDataIntTypeName();

void init_kPackageDataIntTypeName()
{
    BSFixedString_ctor_3(kPackageDataIntTypeName_f, "Int");
    atexit_f(destroy_kPackageDataIntTypeName);
}
}   // namespace f4m_142a56860

// @f4 0x142a56880
// `dynamic initializer for 'kPackageDataLocationTypeName''   bgspackagedata.cpp:49
namespace f4m_142a56890 {
class BSFixedString;

extern BSFixedString kPackageDataLocationTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataLocationTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataLocationTypeName()
{
    BSFixedString_ctor_3(&kPackageDataLocationTypeName_f, "Location");
    atexit_f(destroy_kPackageDataLocationTypeName);
}
}   // namespace f4m_142a56890

// @f4 0x142a568b0
// `dynamic initializer for 'kPackageDataLocationWrapperTypeName''   bgspackagedata.cpp:51
namespace f4m_142a568c0 {
class BSFixedString;

extern BSFixedString kPackageDataLocationWrapperTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataLocationWrapperTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataLocationWrapperTypeName()
{
    BSFixedString_ctor_3(&kPackageDataLocationWrapperTypeName_f, "LocWrapper");
    atexit_f(destroy_kPackageDataLocationWrapperTypeName);
}
}   // namespace f4m_142a568c0

// @f4 0x142a568e0
// `dynamic initializer for 'kPackageDataRefTypeName''   bgspackagedata.cpp:45
namespace f4m_142a568f0 {
extern unsigned char kPackageDataRefTypeName_f[];
void BSFixedString_ctor_3(void*, const char*);
void atexit_f(void (*)());
void destroy_kPackageDataRefTypeName();

void init_kPackageDataRefTypeName()
{
    BSFixedString_ctor_3(kPackageDataRefTypeName_f, "Ref");
    atexit_f(destroy_kPackageDataRefTypeName);
}
}   // namespace f4m_142a568f0

// @f4 0x142a56910
// `dynamic initializer for 'kPackageDataTargetSelectorTypeName''   bgspackagedata.cpp:50
namespace f4m_142a56920 {
class BSFixedString;

extern BSFixedString kPackageDataTargetSelectorTypeName_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_kPackageDataTargetSelectorTypeName();
extern int atexit_f(void (*cleanup)());

void init_kPackageDataTargetSelectorTypeName()
{
    BSFixedString_ctor_3(&kPackageDataTargetSelectorTypeName_f, "TargetSelector");
    atexit_f(destroy_kPackageDataTargetSelectorTypeName);
}
}   // namespace f4m_142a56920

// @f4 0x142bb8420
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb8430 {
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
}   // namespace f4m_142bb8430

// @f4 0x142bb8480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb8490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb8490

// @f4 0x142bb8490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bb84a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb84a0

// @f4 0x142bb84a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb84b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bb84b0

// @f4 0x142bb84b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb84c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bb84c0

// @f4 0x142bb84c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bb84d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bb84d0

// @f4 0x142bb84d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb84e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bb84e0

// @f4 0x142bb84e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb84f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb84f0

// @f4 0x142bb84f0
// `dynamic atexit destructor for 'autoRegBGSPackageDataBool''
namespace f4m_142bb8500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataBool_f;

void destroy_autoRegBGSPackageDataBool()
{
    autoRegBGSPackageDataBool_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8500

// @f4 0x142bb8500
// `dynamic atexit destructor for 'autoRegBGSPackageDataFloat''
namespace f4m_142bb8510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataFloat_f;

void destroy_autoRegBGSPackageDataFloat()
{
    autoRegBGSPackageDataFloat_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8510

// @f4 0x142bb8510
// `dynamic atexit destructor for 'autoRegBGSPackageDataInt''
namespace f4m_142bb8520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataInt_f;

void destroy_autoRegBGSPackageDataInt()
{
    autoRegBGSPackageDataInt_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8520

// @f4 0x142bb8520
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocation''
namespace f4m_142bb8530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocation_f;

void destroy_autoRegBGSPackageDataLocation()
{
    autoRegBGSPackageDataLocation_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8530

// @f4 0x142bb8530
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocationSelector''
namespace f4m_142bb8540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocationSelector_f;

void destroy_autoRegBGSPackageDataLocationSelector()
{
    autoRegBGSPackageDataLocationSelector_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8540

// @f4 0x142bb8540
// `dynamic atexit destructor for 'autoRegBGSPackageDataLocationWrapper''
namespace f4m_142bb8550 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataLocationWrapper_f;

void destroy_autoRegBGSPackageDataLocationWrapper()
{
    autoRegBGSPackageDataLocationWrapper_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8550

// @f4 0x142bb8550
// `dynamic atexit destructor for 'autoRegBGSPackageDataRefOLD''
namespace f4m_142bb8560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataRefOLD_f;

void destroy_autoRegBGSPackageDataRefOLD()
{
    autoRegBGSPackageDataRefOLD_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8560

// @f4 0x142bb8560
// `dynamic atexit destructor for 'autoRegBGSPackageDataTargetSelector''
namespace f4m_142bb8570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataTargetSelector_f;

void destroy_autoRegBGSPackageDataTargetSelector()
{
    autoRegBGSPackageDataTargetSelector_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb8570

// @f4 0x142bb8570
// `dynamic atexit destructor for 'kPackageDataBoolTypeName''
namespace f4m_142bb8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataBoolTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataBoolTypeName() { BSFixedString_dtor(&kPackageDataBoolTypeName_f); }
}   // namespace f4m_142bb8580

// @f4 0x142bb8580
// `dynamic atexit destructor for 'kPackageDataFloatTypeName''
namespace f4m_142bb8590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataFloatTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataFloatTypeName() { BSFixedString_dtor(&kPackageDataFloatTypeName_f); }
}   // namespace f4m_142bb8590

// @f4 0x142bb8590
// `dynamic atexit destructor for 'kPackageDataIntTypeName''
namespace f4m_142bb85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataIntTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataIntTypeName() { BSFixedString_dtor(&kPackageDataIntTypeName_f); }
}   // namespace f4m_142bb85a0

// @f4 0x142bb85a0
// `dynamic atexit destructor for 'kPackageDataLocationTypeName''
namespace f4m_142bb85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataLocationTypeName() { BSFixedString_dtor(&kPackageDataLocationTypeName_f); }
}   // namespace f4m_142bb85b0

// @f4 0x142bb85b0
// `dynamic atexit destructor for 'kPackageDataLocationWrapperTypeName''
namespace f4m_142bb85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationWrapperTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataLocationWrapperTypeName() { BSFixedString_dtor(&kPackageDataLocationWrapperTypeName_f); }
}   // namespace f4m_142bb85c0

// @f4 0x142bb85c0
// `dynamic atexit destructor for 'kPackageDataRefTypeName''
namespace f4m_142bb85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataRefTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataRefTypeName() { BSFixedString_dtor(&kPackageDataRefTypeName_f); }
}   // namespace f4m_142bb85d0

// @f4 0x142bb85d0
// `dynamic atexit destructor for 'kPackageDataTargetSelectorTypeName''
namespace f4m_142bb85e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataTargetSelectorTypeName_f;
void BSFixedString_dtor(void *object);

void destroy_kPackageDataTargetSelectorTypeName() { BSFixedString_dtor(&kPackageDataTargetSelectorTypeName_f); }
}   // namespace f4m_142bb85e0
