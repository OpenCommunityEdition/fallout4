#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfe9d0
// BSLagBoneController::LoadBinary   bslagbonecontroller.cpp:84
namespace f4m_141cfe9e0 {
extern const float DAT_142e34af8;
extern __declspec(thread) uint32_t etMemContextS;

class NiStream;

class NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);
    uint8_t pad8[0x40];
};

class NiBinaryStream
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

struct NiStreamLocal
{
    uint8_t pad0[0x398];
    NiBinaryStream* stream;
};

class BSLagBoneController : public NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);

    uint8_t pad48[0x1c];
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe9e0
void BSLagBoneController::LoadBinary(NiStream& arStream)
{
    struct SavedContext { uint32_t previousState; };
    SavedContext saved;
    saved.previousState = etMemContextS;
    etMemContextS = 0x74;

    NiTimeController::LoadBinary(arStream);

    NiBinaryStream* stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fLinVelocity, 4);

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fRotVelocity, 4);

    float minimum = DAT_142e34af8;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fMaxDistance, 4);

    etMemContextS = saved.previousState;
}
}   // namespace f4m_141cfe9e0

// @f4 0x141cfeac0
// BSLagBoneController::LinkObject   bslagbonecontroller.cpp:101
namespace f4m_141cfead0 {
void NiTimeController_LinkObject(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_LinkObject(void* apArg1)
{
    NiTimeController_LinkObject(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace f4m_141cfead0

// @f4 0x141cfeaf0
// BSLagBoneController::RegisterStreamables   bslagbonecontroller.cpp:115
namespace f4m_141cfeb00 {
void NiTimeController_RegisterStreamables();

void BSLagBoneController_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141cfeb00

// @f4 0x141cfeb00
// BSLagBoneController::SaveBinary   bslagbonecontroller.cpp:124
namespace f4m_141cfeb10 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLagBoneController@@); the fields this function streams
struct BSLagBoneControllerStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t value64;  // 64
    uint32_t value68;  // 68
    uint32_t value6C;  // 6C
};

void NiTimeController_SaveBinary(BSLagBoneControllerStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLagBoneController) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(BSLagBoneControllerStreamView* object, PairStream& stream)
{
    NiTimeController_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value64);
    PairSaveBinary(stream, object->value68);
    PairSaveBinary(stream, object->value6C);
}
}   // namespace f4m_141cfeb10

// @f4 0x141cfec80
// BSLagBoneController::BSLagBoneController   bslagbonecontroller.cpp:36
namespace f4m_141cfec90 {
// src: modding community (NiQuaternion)
struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
};

extern NiQuaternion NiQuaternion_IDENTITY; // NiQuaternion::IDENTITY
extern float NiPoint3_ZERO;        // NiPoint3::ZERO
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BSLagBoneController;
void NiTimeController_ctor(BSLagBoneController* controller) throw(); // base class constructor (NiTimeController)

// src: RTTI
class BSLagBoneController
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    BSLagBoneController() : lastRotation(NiQuaternion_IDENTITY)
    {
        lastPosition[0] = NiPoint3_ZERO;
        lastPosition[1] = DAT_145c08da4;
        lastPosition[2] = DAT_145c08da8;
        linearVelocity = 10.0f;
        maxDistance = 1.57f;
        rotationalVelocity = -1.0f;
    }
    virtual void unk00();

    BSLagBoneController* BSLagBoneController_ctor();

    uint8_t      unk08[0x40];
    NiQuaternion lastRotation;      // 0x48
    float        lastPosition[3];   // 0x58
    float        linearVelocity;    // 0x64
    float        maxDistance;       // 0x68
    float        rotationalVelocity; // 0x6C
};

// Constructor.
BSLagBoneController* BSLagBoneController::BSLagBoneController_ctor()
{
    NiTimeController_ctor(this);
    this->BSLagBoneController::BSLagBoneController();
    return this;
}
}   // namespace f4m_141cfec90

// @f4 0x141cff2e0
// BSLagBoneController::TargetIsRequiredType   bslagbonecontroller.cpp:202
namespace f4m_141cff2f0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSLagBoneController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141cff2f0

// @f4 0x141cff330
// BSLagBoneController::SetTarget   bslagbonecontroller.cpp:212
namespace f4m_141cff340 {
void NiTimeController_SetTarget(void*);
void BSLagBoneController_SetTargetLocalData(void*);

void BSLagBoneController_SetTarget(void* apArg1)
{
    NiTimeController_SetTarget(apArg1);
    BSLagBoneController_SetTargetLocalData(apArg1);
}
}   // namespace f4m_141cff340

// @f4 0x141cff430
// CreateNS_BSLagBoneController::Create   bslagbonecontroller.cpp:165
namespace f4m_141cff440 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSLagBoneController_CreateObject();

void CreateNS_BSLagBoneController_Create(void)
{
    BSLagBoneController_CreateObject();
    return;
}
}   // namespace f4m_141cff440

// @f4 0x141cff450
// BSLagBoneController::`scalar deleting destructor'
namespace f4m_141cff460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* BSLagBoneController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cff460

// @f4 0x141cff4c0
// BSLagBoneController::GetRTTI   bslagbonecontroller.h:48
namespace f4m_141cff4d0 {
class NiRTTI;
class BSLagBoneController;
extern const NiRTTI BSLagBoneController_ms_RTTI;

// src: RTTI identifies the receiver of BSLagBoneController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLagBoneController_GetRTTI(const BSLagBoneController*)
{
    return &BSLagBoneController_ms_RTTI;
}
}   // namespace f4m_141cff4d0

// @f4 0x141cff4d0
// BSLagBoneController::QLinVelocity   bslagbonecontroller.h:66
namespace f4m_141cff4e0 {
// movss xmm0, dword ptr [rcx + 0x64]. // src: reasoned name

float BSLagBoneController_QLinVelocity(void* self, void* a2)
{
    return *(float*)((char*)self + 0x64);
}
}   // namespace f4m_141cff4e0

// @f4 0x141cff4e0
// BSLagBoneController::QLocalPosition   bslagbonecontroller.h:69
namespace f4m_141cff4f0 {
// lea rax, [rcx + 0x58]. // src: reasoned name

void* BSLagBoneController_QLocalPosition(void* self)
{
    return (char*)self + 0x58;
}
}   // namespace f4m_141cff4f0

// @f4 0x141cff4f0
// BSLagBoneController::QLocalRotation   bslagbonecontroller.h:70
namespace f4m_141cff500 {
// lea rax, [rcx + 0x48]. // src: reasoned name

void* BSLagBoneController_QLocalRotation(void* self)
{
    return (char*)self + 0x48;
}
}   // namespace f4m_141cff500

// @f4 0x141cff500
// BSLagBoneController::QMaxDistance   bslagbonecontroller.h:72
namespace f4m_141cff510 {
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float BSLagBoneController_QMaxDistance(void* self, void* a2)
{
    return *(float*)((char*)self + 0x6c);
}
}   // namespace f4m_141cff510

// @f4 0x141cff510
// BSLagBoneController::QRotVelocity   bslagbonecontroller.h:67
namespace f4m_141cff520 {
// movss xmm0, dword ptr [rcx + 0x68]. // src: reasoned name

float BSLagBoneController_QRotVelocity(void* self, void* a2)
{
    return *(float*)((char*)self + 0x68);
}
}   // namespace f4m_141cff520

// @f4 0x141cff520
// BSLagBoneController::SetLinVelocity   bslagbonecontroller.h:58
namespace f4m_141cff530 {
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void BSLagBoneController_SetLinVelocity(void* self, float a1)
{
    *(float*)((char*)self + 0x64) = a1;
}
}   // namespace f4m_141cff530

// @f4 0x141cff530
// BSLagBoneController::SetLocalPosition   bslagbonecontroller.h:61
namespace f4m_141cff540 {
// src: REASONED copies the observed fields in order.
void CopyDword0To58And4To5CAnd8To60(uint32_t* dest, const uint32_t* src) {
    dest[22] = src[0];
    dest[23] = src[1];
    dest[24] = src[2];
}
}   // namespace f4m_141cff540

// @f4 0x141cff550
// BSLagBoneController::SetLocalRotation   bslagbonecontroller.h:62
namespace f4m_141cff560 {
// src: REASONED copies the observed fields in order.
void CopyDword0To48And4To4CAnd8To50AndCTo54(uint32_t* dest, const uint32_t* src) {
    dest[18] = src[0];
    dest[19] = src[1];
    dest[20] = src[2];
    dest[21] = src[3];
}
}   // namespace f4m_141cff560

// @f4 0x141cff570
// BSLagBoneController::SetMaxDistance   bslagbonecontroller.h:64
namespace f4m_141cff580 {
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void BSLagBoneController_SetMaxDistance(void* self, float a1)
{
    *(float*)((char*)self + 0x6c) = a1;
}
}   // namespace f4m_141cff580

// @f4 0x142af59d0
// `dynamic initializer for 'BSLagBoneController::ms_RTTI''   bslagbonecontroller.cpp:23
namespace f4m_142af59e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLagBoneController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLagBoneController type by name.  src: STRING "BSLagBoneController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLagBoneController_ms_RTTI, "BSLagBoneController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af59e0
