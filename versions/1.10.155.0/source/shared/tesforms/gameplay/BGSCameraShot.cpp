#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <cstring>
#include "BSTArray.h"

// @f4 0x1404a2b20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a2b30 {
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
}   // namespace f4m_1404a2b30

// @f4 0x1404a2b70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a2b80 {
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
}   // namespace f4m_1404a2b80

// @f4 0x1404a2be0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1404a2bf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404a2bf0

// @f4 0x1404a2c40
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1404a2c50 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404a2c50;

class Checker_1404a2c50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404a2c50* a_item);  // 20
};

struct Callback_1404a2c50 {
    bool*              result;   // 00
    Checker_1404a2c50* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1404a2c50* a_item);
};

uint32_t Callback_1404a2c50::lambda_8070c6ed_op_call(void* a_key, Item_1404a2c50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404a2c50

// @f4 0x1404a2c80
// BGSCameraShot::BGSCameraShot   bgscamerashot.cpp:241
namespace f4m_1404a2c90 {
uint64_t TESForm_ctor();
uint64_t TESModel_ctor(uint64_t);
uint64_t TESImageSpaceModifiableForm_ctor(uint64_t);
uint64_t TESCondition_ctor(uint64_t);

extern unsigned char DAT_142c8b828[];
extern unsigned char DAT_142c8ba88[];
extern unsigned char DAT_142c8bae8[];

uint64_t BGSCameraShot_ctor(uint64_t arg1)
{
    TESForm_ctor();
    TESModel_ctor(arg1 + 0x20);
    TESImageSpaceModifiableForm_ctor(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8b828);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c8ba88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c8bae8);
    TESCondition_ctor(arg1 + 0xa0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x63;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x7c) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x84) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8c) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x94) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x9c) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x64) = 2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x6c) = 3;
    return arg1;
}
}   // namespace f4m_1404a2c90

// @f4 0x1404a2d40
// BGSCameraShot::~BGSCameraShot   bgscamerashot.cpp:253
namespace f4m_1404a2d50 {
uint64_t BGSCameraShotContext_ResetCamera(uint64_t);
uint64_t TESCondition_dtor(uint64_t);
uint64_t TESModel_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char DAT_142c8b828[];
extern unsigned char DAT_142c8ba88[];
extern unsigned char DAT_142c8bae8[];
extern uint64_t BGSCameraShot_rContext;
extern unsigned char DAT_142c4bf38[];

uint64_t BGSCameraShot_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8b828);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c8ba88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c8bae8);
    const uint64_t value4 = BGSCameraShot_rContext;
    BGSCameraShotContext_ResetCamera(value4);
    TESCondition_dtor(arg1 + 0xa0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c4bf38);
    TESModel_dtor(arg1 + 0x20);
    return TESForm_dtor(arg1);
}
}   // namespace f4m_1404a2d50

// @f4 0x1404a2dc0
// BGSCameraShot::InitializeData   bgscamerashot.cpp:261
namespace f4m_1404a2dd0 {
// Reset a record to its defaults; returns 0. src: reasoned name

struct Set1404a2dd0 {
    uint64_t u00, u08, u10, u18, u20, u28;
    uint64_t u30, u38, u40, u48, u50, u58;   // up to 0x60
    uint32_t count;                          // 0x60
};

int BGSCameraShot_InitializeData(Set1404a2dd0* self)
{
    char* base = (char*)self;

    self->count = 2;
    *(uint64_t*)(base + 0x64) = 2;
    *(float*)(base + 0x78) = 1.0f;
    *(uint32_t*)(base + 0x6c) = 3;
    *(uint64_t*)(base + 0x70) = 0;
    *(uint64_t*)(base + 0x7c) = 0;
    *(uint64_t*)(base + 0x84) = 0;
    *(uint64_t*)(base + 0x8c) = 0;
    *(uint64_t*)(base + 0x94) = 0;
    *(uint32_t*)(base + 0x9c) = 0;
    return 0;
}
}   // namespace f4m_1404a2dd0

// @f4 0x1404a2e10
// BGSCameraShot::ClearData   bgscamerashot.cpp:283
namespace f4m_1404a2e20 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char m8; // +0x8
};

void TESCondition_ClearAllConditionItems(void*);

void BGSCameraShot_ClearData(Object* apArg1)
{
    TESCondition_ClearAllConditionItems(&apArg1->m8);
}
}   // namespace f4m_1404a2e20

// @f4 0x1404a2e30
// BGSCameraShot::InitItemImpl   bgscamerashot.cpp:339
namespace f4m_1404a2e40 {
extern "C" void TESCondition_InitItem(void* self, void* obj);
extern "C" void TESForm_SetInitialized(void* self, uint8_t flag);

extern "C" void BGSCameraShot_InitItemImpl(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(p + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 3);
    if ((bit & 1) != 0) {
        return;
    }
    TESCondition_InitItem(p + 0xA0, self);
    TESForm_SetInitialized(self, 1);
}
}   // namespace f4m_1404a2e40

// @f4 0x1404a2e70
// BGSCameraShot::Load   bgscamerashot.cpp:291
namespace f4m_1404a2e80 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CTDA = 0x41445443,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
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
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

class TESImageSpaceModifier;

// DATA of a camera shot.  src: reasoned name (0x40 bytes, 8-aligned: cleared with qword stores before every read)
struct CameraShotData
{
    uint64_t m_values[0x40 / 8];
};

// src: RTTI (BGSCameraShot)
class BGSCameraShot : public TESForm, public TESModel
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad50[0x58 - 0x50];
    TESImageSpaceModifier* m_imageSpaceModifier;    // 58 MNAM
    CameraShotData m_data;                          // 60 DATA
    TESCondition m_conditions;                      // a0 CTDA
};

// src: symbol map (BGSCameraShot::Load)
bool BGSCameraShot::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x63)
        return false;
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
            break;
        case CHUNK_DATA:
            memset(&m_data, 0, sizeof(m_data));
            file->TESFile_GetChunkData_2(&m_data, sizeof(m_data));
            break;
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_imageSpaceModifier = (TESImageSpaceModifier*)(uintptr_t)formID;
            break;
        }
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1404a2e80

// @f4 0x1404a34b0
// BGSCameraShot::IsInitialized   bgscamerashot.cpp:926
namespace f4m_1404a34c0 {
uint64_t BSFixedString_QLength(uint64_t);

extern uint64_t BGSCameraShot_rContext;

bool BGSCameraShot_IsInitialized(uint64_t arg1)
{
    bool result;
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    if (!(value41 != 3)) {
        result = static_cast<bool>(0);
    } else {
        const uint64_t callResult211 = BSFixedString_QLength((arg1 + 0x28));
        if (!(static_cast<uint32_t>(callResult211) != 0)) {
            result = static_cast<bool>(1);
        } else {
            const uint64_t value371 = BGSCameraShot_rContext;
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0xf8);
            result = value441 != 0;
        }
    }
    return result;
}
}   // namespace f4m_1404a34c0

// @f4 0x1404a3500
// BGSCameraShot::FreeCamera   bgscamerashot.cpp:614
namespace f4m_1404a3510 {
extern void* BGSCameraShot_rContext;
void BGSCameraShotContext_ResetCamera(void*);

void BGSCameraShot_FreeCamera()
{
    BGSCameraShotContext_ResetCamera(BGSCameraShot_rContext);
}
}   // namespace f4m_1404a3510

// @f4 0x1404a3890
// BGSCameraShot::SetCameraTarget   bgscamerashot.cpp:523
namespace f4m_1404a38a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
struct FixedString {
  const char *entry;
  const char *BSFixedString_QString() const;
};
struct CameraTransform {
  char transformState[0xd0];
  NiPoint3 direction;
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  FixedString name;
  char sceneState[0xa0 - 0x18];
  NiPoint3 position;
  float scale;
  NiBound worldBound;
  CameraTransform *TESObjectREFR_FindReferenceFor3D();
  void NiObjectNET_SetName(const FixedString &);
  CameraNode *NiNode_ctor(unsigned);
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct CameraNodeRef {
  CameraNode *node;
  void operator=(CameraNode *incoming) {
    if (node != incoming) {
      CameraNode *previous = node;
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
  }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
int FormatTextBuffer(char *, size_t, const char *, ...);
struct ShotState {
  char settings[0x44];
  NiPoint3 position, velocity;
  char motionState[0x7c - 0x5c];
  NiPoint3 direction;
  char targetState[0x98 - 0x88];
  float angles[3];
  NiPoint3 angularVelocity;
  char tracking[0xe0 - 0xb0];
  CameraNodeRef follow;
  CameraNode *target;
  char handleState[0x100 - 0xf0];
  CameraNodeRef targetNode;
  char viewSettings[0x129 - 0x108];
  bool reset;
};
extern ShotState *BGSCameraShot_rContext;
struct BGSCameraShot {
  char settings[0x6c];
  unsigned flags;
  char shotSettings[0x94 - 0x70];
  float angles[3];
  bool keepTarget() const { return ((flags >> 7) & 1) != 0; }
  bool followTarget() const { return ((flags >> 1) & 1) != 0; }
  void BGSCameraShot_SetCameraTarget(CameraNode *);
};
void BGSCameraShot::BGSCameraShot_SetCameraTarget(CameraNode *target) {
  bool keep = keepTarget() ||
              (BGSCameraShot_rContext->target == target && !BGSCameraShot_rContext->reset);
  if (target && (!BGSCameraShot_rContext->target || !keep)) {
    BGSCameraShot_rContext->position = target->position;
    for (int i = 0; i < 3; ++i)
      BGSCameraShot_rContext->angles[i] = angles[i];
    CameraTransform *transform = target->TESObjectREFR_FindReferenceFor3D();
    BGSCameraShot_rContext->direction = transform ? transform->direction : NiPoint3_INFINITY_POINT3;
  }
  BGSCameraShot_rContext->velocity = NiPoint3_ZERO;
  BGSCameraShot_rContext->angularVelocity = NiPoint3_ZERO;
  BGSCameraShot_rContext->target = target;
  if (!target) {
    BGSCameraShot_rContext->follow = 0;
    BGSCameraShot_rContext->targetNode = 0;
  } else {
    if (followTarget())
      BGSCameraShot_rContext->follow = target;
    else {
      NiBound bound;
      char label[260];
      FormatTextBuffer(label, sizeof(label), "Don't follow target, '%s'",
                       target->name.BSFixedString_QString()
                           ? target->name.BSFixedString_QString()
                           : "NO NAME");
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
      CameraNode *node = static_cast<CameraNode *>(
          MemoryManager_Allocate(&DAT_1438cc980, 0x140, 16, true));
      BGSCameraShot_rContext->follow = node ? node->NiNode_ctor(0) : 0;
      BGSCameraShot_rContext->follow.node->NiObjectNET_SetName(target->name);
      CameraNode *follow = BGSCameraShot_rContext->follow.node;
      bound.center = target->position;
      follow->worldBound = bound;
      follow->position = target->position;
    }
    BGSCameraShot_rContext->targetNode = target;
  }
}
}   // namespace f4m_1404a38a0

// @f4 0x1404a3c40
// BGSCameraShot::SetCameraLocationRef   bgscamerashot.cpp:573
namespace f4m_1404a3c50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  void *pData;
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiBound {
public:
  NiBound() : m_iRadius(0) {}
  NiBound &operator=(const NiBound &kBound) {
    m_kCenter = kBound.m_kCenter;
    m_fRadius = kBound.m_fRadius;
    return *this;
  }
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadius;
  };
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DeleteThisNoThrow() throw() { DeleteThis(); }
};

template <class T> class NiPointer {
public:
  NiPointer(T *apObject) throw() : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  ~NiPointer() throw() {
    if (_InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
      m_pObject->DeleteThisNoThrow();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiObjectNET;
extern void NiObjectNET_SetName_2(NiObjectNET *self, BSFixedString &&amName) throw();
class NiObjectNET : public NiRefObject {
public:
  void SetName(BSFixedString &&amName) throw() { NiObjectNET_SetName_2(this, static_cast<BSFixedString &&>(amName)); }
  char netData[0x28 - 0x10];
};

class NiAVObject : public NiObjectNET {
public:
  char avData[0x70 - 0x28];
  NiTransform m_kWorld;
  NiBound m_kWorldBound;
};

class NiNode : public NiAVObject {
public:
  NiNode(unsigned int uiChildArraySize = 0) throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 16, true);
  }
  char nodeData[0x140 - 0xc0];
};

class TESObjectREFR {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char *GetFormEditorID() const;
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const throw();
  const char *GetFormEditorIDNoThrow() const throw() { return GetFormEditorID(); }
  char refData[0xd0 - 8];
  NiPoint3 location;
};

class BGSCameraShot {
public:
  void SetCameraLocation(NiAVObject *apLocation) throw();
  void SetCameraLocationRef(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x1404a3c50
void BGSCameraShot::SetCameraLocationRef(TESObjectREFR *apRef) {
  NiPointer<NiNode> spNode = new NiNode;
  NiMatrix3 refRot;
  NiBound nodeBound;
  nodeBound.m_kCenter = apRef->location;
  spNode->SetName(BSFixedString(apRef->GetFormEditorIDNoThrow()));
  spNode->m_kWorld.m_Translate = nodeBound.m_kCenter;
  apRef->GetOrientation(refRot);
  spNode->m_kWorld.m_Rotate = refRot;
  spNode->m_kWorldBound = nodeBound;
  SetCameraLocation(spNode);
}
}   // namespace f4m_1404a3c50

// @f4 0x1404a5470
// BGSCameraShot::GetLocationNode   bgscamerashot.cpp:377
namespace f4m_1404a5480 {
extern "C" void* BGSCameraShot_rContext;
struct Obj {
    char m_pad_0[0xd0];
    void* m_v;
};

void* BGSCameraShot_GetLocationNode() { return ((Obj*)BGSCameraShot_rContext)->m_v; }
}   // namespace f4m_1404a5480

// @f4 0x1404a5490
// BGSCameraShot::GetTargetNode   bgscamerashot.cpp:378
namespace f4m_1404a54a0 {
extern "C" void* BGSCameraShot_rContext;
struct Obj {
    char m_pad_0[0xe0];
    void* m_v;
};

void* BGSCameraShot_GetTargetNode() { return ((Obj*)BGSCameraShot_rContext)->m_v; }
}   // namespace f4m_1404a54a0

// @f4 0x1404a54b0
// BGSCameraShot::GetAttackerRef   bgscamerashot.cpp:379
namespace f4m_1404a54c0 {
extern void *BGSCameraShot_rContext;

uint32_t *BGSCameraShot_GetAttackerRef(void *, uint32_t *destination) {
  const char *global = static_cast<const char *>(BGSCameraShot_rContext);
  uint32_t value = *reinterpret_cast<const uint32_t *>(global + 0xf0);
  *destination = value;
  return destination;
}
}   // namespace f4m_1404a54c0

// @f4 0x1404a54d0
// BGSCameraShot::GetImagespaceTarget   bgscamerashot.cpp:380
namespace f4m_1404a54e0 {
struct Singleton1404a54e0 {
    uint8_t unk000[0x100];
    void* entry100;
};

extern Singleton1404a54e0* BGSCameraShot_rContext;

// Returns the entry the global singleton keeps at +0x100.
void* BGSCameraShot_GetImagespaceTarget()
{
    return BGSCameraShot_rContext->entry100;
}
}   // namespace f4m_1404a54e0

// @f4 0x1404a54f0
// BGSCameraShot::QCurrentCameraPos   bgscamerashot.cpp:351
namespace f4m_1404a5500 {
extern "C" void* BGSCameraShot_rContext;

char* BGSCameraShot_QCurrentCameraPos() { return (char*)BGSCameraShot_rContext + 0x130; }
}   // namespace f4m_1404a5500

// @f4 0x1404a5510
// BGSCameraShot::QCurrentLocationSpring   bgscamerashot.cpp:352
namespace f4m_1404a5520 {
struct Settings_1404a5520
{
    uint8_t unk00[0x18];
    float value; // 0x18
};

extern Settings_1404a5520* BGSCameraShot_rContext;

// Returns the setting.
float BGSCameraShot_QCurrentLocationSpring()
{
    return BGSCameraShot_rContext->value;
}
}   // namespace f4m_1404a5520

// @f4 0x1404a5530
// BGSCameraShot::QCurrentLocationPitchSpring   bgscamerashot.cpp:353
namespace f4m_1404a5540 {
struct Settings_1404a5540
{
    uint8_t unk00[0x38];
    float value; // 0x38
};

extern Settings_1404a5540* BGSCameraShot_rContext;

// Returns the setting.
float BGSCameraShot_QCurrentLocationPitchSpring()
{
    return BGSCameraShot_rContext->value;
}
}   // namespace f4m_1404a5540

// @f4 0x1404a5550
// BGSCameraShot::QCurrentTargetSpring   bgscamerashot.cpp:354
namespace f4m_1404a5560 {
struct Settings_1404a5560
{
    uint8_t unk00[0x5C];
    float value; // 0x5C
};

extern Settings_1404a5560* BGSCameraShot_rContext;

// Returns the setting.
float BGSCameraShot_QCurrentTargetSpring()
{
    return BGSCameraShot_rContext->value;
}
}   // namespace f4m_1404a5560

// @f4 0x1404a5570
// BGSCameraShot::QLocationRadiusAdjustment   bgscamerashot.cpp:355
namespace f4m_1404a5580 {
extern unsigned __int64 BGSCameraShot_rContext;

unsigned __int64 BGSCameraShot_QLocationRadiusAdjustment()
{

	return BGSCameraShot_rContext + 0x1c;
}
}   // namespace f4m_1404a5580

// @f4 0x1404a5590
// BGSCameraShot::QRotationOffset   bgscamerashot.cpp:356
namespace f4m_1404a55a0 {
extern "C" void* BGSCameraShot_rContext;

char* BGSCameraShot_QRotationOffset() { return (char*)BGSCameraShot_rContext + 0x98; }
}   // namespace f4m_1404a55a0

// @f4 0x1404a55b0
// BGSCameraShot::ResetContext   bgscamerashot.cpp:360
namespace f4m_1404a55c0 {
extern void* BGSCameraShot_rContext;
void BGSCameraShotContext_ResetContext(void*);

void BGSCameraShot_ResetContext()
{
    BGSCameraShotContext_ResetContext(BGSCameraShot_rContext);
}
}   // namespace f4m_1404a55c0

// @f4 0x1404a55d0
// BGSCameraShot::ResetPath   bgscamerashot.cpp:366
namespace f4m_1404a55e0 {
struct State {
    uint8_t unk000[0x120];
    void*   object;
    uint8_t unk128[3];
    bool    flag;
};
extern State* BGSCameraShot_rContext;
void BGSCameraShot_ResetPath() {
    State* s = BGSCameraShot_rContext;
    s->flag = false;
    memset(&s->object, 0, 8);
}
}   // namespace f4m_1404a55e0

// @f4 0x1404a55f0
// BGSCameraShot::SetEnableFOVChange   bgscamerashot.cpp:372
namespace f4m_1404a5600 {
struct Type_1436eb8d0;

struct Type_1436eb8d0
{
	char pad00[0x12c];
	unsigned char u12c;
};

extern Type_1436eb8d0* BGSCameraShot_rContext;

void BGSCameraShot_SetEnableFOVChange(unsigned char auiArg0)
{
	Type_1436eb8d0* v0 = BGSCameraShot_rContext;
	BGSCameraShot_rContext->u12c = (unsigned char)auiArg0;
}
}   // namespace f4m_1404a5600

// @f4 0x1404a5610
// <lambda_26123e6f5254de3fee4aa7690825bfa8>::<lambda_26123e6f5254de3fee4aa7690825bfa8>   aiprocess.h:1380
namespace f4m_1404a5620 {
void* lambda_26123e6f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1404a5620

// @f4 0x1404a5620
// <lambda_26123e6f5254de3fee4aa7690825bfa8>::operator()   aiprocess.h:1380
namespace f4m_1404a5630 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_26123e6f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1404a5630

// @f4 0x1404a5650
// <lambda_fdb409ff5308673cdc6908c1b6b0f5bc>::operator()   aiprocess.h:1395
namespace f4m_1404a5660 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_fdb409ff_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1404a5660

// @f4 0x1404a5680
// <lambda_fa8bd4efffb77dd45712588702201195>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a5690 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fa8bd4ef_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a5690

// @f4 0x1404a5700
// <lambda_347c94d03d6691bafdff100d9e47eb17>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a5710 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_347c94d0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a5710

// @f4 0x1404a57b0
// <lambda_72323da00a54ac3d22c216a5dd70d3fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a57c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_72323da0_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404a57c0

// @f4 0x1404a57d0
// <lambda_72323da00a54ac3d22c216a5dd70d3fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404a57e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_72323da0(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404a57e0

// @f4 0x1404a5820
// <lambda_91bea0c67d463a19f567b6d2f2d7d2a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a5830 {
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

bool lambda_91bea0c6_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a5830

// @f4 0x1404a5870
// <lambda_91bea0c67d463a19f567b6d2f2d7d2a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404a5880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_91bea0c6(ManagedObject* const& object)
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
}   // namespace f4m_1404a5880

// @f4 0x1404a58f0
// <lambda_570142b3aed65f392240c6bff9da7801>::operator()   aiprocess.h:1441
namespace f4m_1404a5900 {
class TESForm;
class FormEntryArray;

struct FormEntry1404a5900 {
    TESForm* form;
};

struct FormTypeCollector1404a5900 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1404a5900* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1404a5900(FormTypeCollector1404a5900* collector, const FormEntry1404a5900& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1404a5900

// @f4 0x1404a5930
// <lambda_4f41edb0fb7c15affb71b4bbe73881fb>::operator()   aiprocess.h:1453
namespace f4m_1404a5940 {
void BSTArray_Add_2(void* apArg1);

int lambda_4f41edb0_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1404a5940

// @f4 0x1404a5970
// <lambda_4fa4cba88f75b94c2b1270ffad8011ce>::operator()   aiprocess.h:1441
namespace f4m_1404a5980 {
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
int lambda_4fa4cba8_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1404a5980

// @f4 0x1404a5a90
// IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>   ianimationgraphmanagerholder.h:98
namespace f4m_1404a5aa0 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1404a5aa0 {
public:
    virtual ~Result_1404a5aa0();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_1404a5aa0* a_result, void* a_arg);

class Object_1404a5aa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1404a5aa0** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_1404a5aa0::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_1404a5aa0* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_1404a5aa0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1404a5aa0

// @f4 0x1404a5ae0
// ConcreteFormFactory<BGSCameraShot,99>::ConcreteFormFactory<BGSCameraShot,99>   tesform.h:206
namespace f4m_1404a5af0 {
class TESForm;
class BGSCameraShot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(99, this);
}
}   // namespace f4m_1404a5af0

// @f4 0x1404a5bc0
// BGSCameraShotContext::BGSCameraShotContext   bgscamerashot.cpp:75
namespace f4m_1404a5bd0 {
// SkyLightingState constructor (initializes color blend pairs, object pointers, handles, effect name, and resets state) // src: reasoned

struct NiColor {
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(const NiColor& other) : r(other.r), g(other.g), b(other.b) {}
    NiColor& operator=(const NiColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        return *this;
    }
};

extern NiColor NiPoint3_ZERO;

struct ColorBlendPair {
    NiColor start;
    NiColor end;
    float blend;

    void Init() {
        start = NiPoint3_ZERO;
        end = NiPoint3_ZERO;
        blend = 1.0f;
    }
};

template <class T>
struct NiPointer {
    T* ptr;

    NiPointer& operator=(T* rhs) {
        ptr = rhs;
        return *this;
    }
};

struct NiAVObject;
struct BSFixedString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* str);

struct BSFixedString {
    const char* data;

    void Init() {
        BSFixedString_ctor(this);
    }
};

struct SkyLightingState;
extern void BGSCameraShotContext_ResetCamera(SkyLightingState* state);

struct SkyLightingState {
    ColorBlendPair primaryBlend;
    ColorBlendPair secondaryBlend;
    uint32_t activeMode;
    uint32_t pendingMode;
    float transitionAlpha;
    ColorBlendPair upperBlend;
    ColorBlendPair lowerBlend;
    ColorBlendPair horizonBlend;
    ColorBlendPair fogBlend;
    NiColor cachedColor;
    NiColor defaultColor;
    uint32_t colorFlags;
    NiPointer<NiAVObject> primaryObject;
    void* primaryContext;
    NiPointer<NiAVObject> secondaryObject;
    void* secondaryContext;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    NiPointer<NiAVObject> auxiliaryObject;
    NiPointer<NiAVObject> overlayObject;
    NiPointer<NiAVObject> effectTarget;
    BSFixedString effectName;
    uint32_t effectFlags;
    float fadeDelay;
    float fadeDuration;
    float fadeElapsed;
    uint8_t effectStage;
    bool enablePrimary;
    bool enableSecondary;
    uint8_t effectMode;
    bool enableUpdate;

    SkyLightingState* BGSCameraShotContext_ctor();
};

SkyLightingState* SkyLightingState::BGSCameraShotContext_ctor() {
    primaryBlend.Init();
    secondaryBlend.Init();
    activeMode = 0;
    pendingMode = 0;
    transitionAlpha = 1.0f;
    upperBlend.Init();
    lowerBlend.Init();
    horizonBlend.Init();
    fogBlend.Init();
    primaryObject = 0;
    primaryContext = 0;
    secondaryObject = 0;
    secondaryContext = 0;
    sourceHandle = 0;
    targetHandle = 0;
    auxiliaryObject = 0;
    overlayObject = 0;
    effectTarget = 0;
    effectName.Init();
    effectFlags = 0;
    enablePrimary = true;
    enableSecondary = false;
    enableUpdate = true;
    BGSCameraShotContext_ResetCamera(this);
    return this;
}
}   // namespace f4m_1404a5bd0

// @f4 0x1404a5e80
// ConcreteFormFactory<BGSCameraShot,99>::~ConcreteFormFactory<BGSCameraShot,99>   tesform.h:207
namespace f4m_1404a5e90 {
class TESForm;
class BGSCameraShot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(99);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404a5e90

// @f4 0x1404a6010
// ConcreteFormFactory<BGSCameraShot,99>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCameraShot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraShot, 99>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a6080
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCameraShot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraShot, 99>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6090
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a60f0
// BGSCameraShot::`scalar deleting destructor'
namespace f4m_1404a6100 {
class BGSCameraShot;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSCameraShot_dtor(BGSCameraShot* shot);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSCameraShot* BGSCameraShot_scalar_deleting_destructor(BGSCameraShot* shot, unsigned int flags)
{
    BGSCameraShot_dtor(shot);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, shot, false);
    }
    return shot;
}
}   // namespace f4m_1404a6100

// @f4 0x1404a6150
// ConcreteFormFactory<BGSCameraShot,99>::Create   tesform.h:210
namespace f4m_1404a6160 {
class MemoryManager;
class BGSCameraShot;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCameraShot* BGSCameraShot_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCameraShot* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCameraShot* ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSCameraShot_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404a6160

// @f4 0x1404a61f0
// ConcreteFormFactory<BGSCameraShot,99>::GetFormID   tesform.h:219
namespace f4m_1404a6200 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCameraShotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x63);
}
}   // namespace f4m_1404a6200

// @f4 0x1404a6200
// ConcreteFormFactory<BGSCameraShot,99>::GetFormName   tesform.h:215
namespace f4m_1404a6210 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6210

// @f4 0x1404a6210
// BGSCameraShot::GetKeepLocationSpring   bgscamerashot.h:191
namespace f4m_1404a6220 {
struct Object_1404a6220
{
    uint32_t BGSCameraShot_GetKeepLocationSpring() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 6; // 0x6C
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_1404a6220::BGSCameraShot_GetKeepLocationSpring() const
{
    return flag;
}
}   // namespace f4m_1404a6220

// @f4 0x1404a6220
// BGSCameraShot::GetKeepTargetSpring   bgscamerashot.h:193
namespace f4m_1404a6230 {
struct Object_1404a6230
{
    uint32_t BGSCameraShot_GetKeepTargetSpring() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 7; // 0x6C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_1404a6230::BGSCameraShot_GetKeepTargetSpring() const
{
    return flag;
}
}   // namespace f4m_1404a6230

// @f4 0x1404a6230
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectCategory   tesform.h:235
namespace f4m_1404a6240 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCameraShotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404a6240

// @f4 0x1404a6240
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectName   tesform.h:233
namespace f4m_1404a6250 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6250

// @f4 0x1404a6250
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectType   tesform.h:234
namespace f4m_1404a6260 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSCameraShot factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(43);
}
}   // namespace f4m_1404a6260

// @f4 0x1404a6260
// BGSCameraShot::GetPosFollowsTarget   bgscamerashot.h:166
namespace f4m_1404a6270 {
struct Record_1404a6270
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    bool flag : 1;
};
bool BGSCameraShot_GetPosFollowsTarget(const Record_1404a6270* record)
{
    return record->flag;
}
}   // namespace f4m_1404a6270

// @f4 0x1404a6270
// NiTransformData::GetRotAnim   nitransformdata.inl:25
namespace f4m_1404a6280 {
// src: reasoned name
struct Entry {
    char unknown000[0x10];
    uint16_t id;
    char unknown012[6];
    uint32_t count;
    char unknown01c[8];
    uint8_t kind;
    char unknown025[3];
    void* data;

    void* NiTransformData_GetRotAnim(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const;
};

// Reports the id, count and kind, and returns the data.
void* Entry::NiTransformData_GetRotAnim(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const
{
    *outId = id;
    *outCount = count;
    *outKind = kind;
    return data;
}
}   // namespace f4m_1404a6280

// @f4 0x1404a6290
// NiTransformInterpolator::GetRotData   nitransforminterpolator.inl:86
namespace f4m_1404a62a0 {
uint64_t NiTransformInterpolator_GetRotData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x18);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_1404a62a0

// @f4 0x1404a62c0
// BGSCameraShot::GetRotFollowsTarget   bgscamerashot.h:170
namespace f4m_1404a62d0 {
class Unk4A62D0 {
public:
    unsigned char BGSCameraShot_GetRotFollowsTarget();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
};

unsigned char Unk4A62D0::BGSCameraShot_GetRotFollowsTarget()
{
    return (unk6C & 2) != 0;
}
}   // namespace f4m_1404a62d0

// @f4 0x1404a62d0
// BGSCameraShot::GetStartAtTimeZero   bgscamerashot.h:186
namespace f4m_1404a62e0 {
struct Record_1404a62e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned int unk68;
    unsigned int flags;
};
unsigned char BGSCameraShot_GetStartAtTimeZero(const Record_1404a62e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404a62e0

// @f4 0x1404a62e0
// BGSCameraShot::GetTargetPercentBetweenActors   bgscamerashot.h:203
namespace f4m_1404a62f0 {
float BGSCameraShot_GetTargetPercentBetweenActors(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace f4m_1404a62f0

// @f4 0x1404a62f0
// BSSpring::SpringState<float>::Reset   bsspring.h:50
namespace f4m_1404a6300 {
struct Vector_1404a6300
{
    float x, y, z;
};

// src: reasoned - initializes a three-component vector to the positive Z axis.
void InitializeUnitZ(Vector_1404a6300* value)
{
    value->x = 0.0f;
    value->y = 0.0f;
    value->z = 1.0f;
}
}   // namespace f4m_1404a6300

// @f4 0x1404a6300
// BSSpring::SpringState<NiPoint3>::Reset   bsspring.h:71
namespace f4m_1404a6310 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_1404a6310 
{
    float v[3];
};

struct Vector3Pair_1404a6310
{
    Vector3_1404a6310 first;
    Vector3_1404a6310 second;
    float scale;
};

void BSSpring_SpringState_Reset(Vector3Pair_1404a6310* pair)
{
    const float* source[3] = { &NiPoint3_ZERO, &DAT_145c08da4, &DAT_145c08da8 };
    for (int i = 0; i < 3; ++i)
    {
        pair->first.v[i] = *source[i];
    }
    for (int i = 0; i < 3; ++i)
    {
        pair->second.v[i] = *source[i];
    }
    pair->scale = 1.0f;
}
}   // namespace f4m_1404a6310

// @f4 0x1404a6360
// BGSCameraShotContext::ResetCamera   bgscamerashot.cpp:81
namespace f4m_1404a6370 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
extern unsigned BSUntypedPointerHandle_hNull;

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  long release() {
    long left = _InterlockedDecrement(&refCount);
    if (!left)
      DeleteThis();
    return left;
  }
};

struct CameraNodeRef {
  NiRefObject *ptr;
  void reset() {
    NiRefObject *old = ptr;
    if (old) {
      ptr = 0;
      old->release();
    }
  }
};

struct CameraTask;
extern void BSResource_RHandleType_op_assign(CameraTask **, CameraTask *);

struct ShotMotion {
  NiPoint3 position, velocity;
  float scale;
  void reset() {
    position = NiPoint3_ZERO;
    velocity = NiPoint3_ZERO;
    scale = 1.0f;
  }
};

struct CameraShotState {
  char cameraSettings[0x38];
  float time, timeRate, timeScale;
  char shotSettings[0x1c];
  ShotMotion motion, focusMotion;
  char interpolation[0x28];
  NiPoint3 direction;
  CameraNodeRef source;
  void *sourceContext;
  CameraNodeRef target;
  void *targetContext;
  unsigned sourceHandle, targetHandle;
  CameraNodeRef sourceNode, targetNode;
  CameraTask *task;
  void *taskContext;
  void *currentShot;
  void *shotContext;
  unsigned char index, shotMode, playing, blend, enabled;
  NiPoint3 offset;
};

void BGSCameraShotContext_ResetCamera(CameraShotState *state) {
  state->time = 0;
  state->timeRate = 0;
  state->timeScale = 1;
  state->motion.reset();
  state->direction = NiPoint3_INFINITY_POINT3;
  state->focusMotion.reset();
  state->focusMotion.position = NiPoint3_INFINITY_POINT3;
  state->source.reset();
  state->target.reset();
  state->sourceHandle = BSUntypedPointerHandle_hNull;
  state->targetHandle = BSUntypedPointerHandle_hNull;
  state->sourceNode.reset();
  state->targetNode.reset();
  BSResource_RHandleType_op_assign(&state->task, 0);
  state->index = 0xff;
  state->offset = NiPoint3_ZERO;
  state->currentShot = 0;
  state->playing = false;
  state->enabled = true;
}
}   // namespace f4m_1404a6370

// @f4 0x1404a65a0
// BGSCameraShotContext::ResetContext   bgscamerashot.cpp:112
namespace f4m_1404a65b0 {
struct Vector3
{
    float x;
    float y;
    float z;

    void Set(const Vector3& value)
    {
        x = value.x;
        y = value.y;
        z = value.z;
    }
};

extern Vector3 NiPoint3_ZERO;

struct Pose
{
    Vector3 position;
    Vector3 rotation;
    float scale;

    void Reset()
    {
        position.Set(NiPoint3_ZERO);
        rotation.Set(NiPoint3_ZERO);
        scale = 1.0f;
    }
};

struct FixedString
{
    const void* entry;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
FixedString* BSFixedString_ctor_2(FixedString* destination, const char* value);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());

struct PoseState
{
    Pose initialPose;
    Pose currentPose;
    Vector3 referenceOffset;
    Pose targetPose;
    Pose previousPose;
    Pose referencePose;
    Pose blendedPose;
    Vector3 linearVelocity;
    Vector3 angularVelocity;
    Vector3 localOffset;
    void* activeTarget;
    void* previousTarget;
    void* pendingTarget;
    Pose fallbackPose;
    FixedString label;
    Vector3 labelOffset;
    uint32_t flags;
    bool active;
    bool dirty;
};

void BGSCameraShotContext_ResetContext(PoseState* state)
{
    state->initialPose.Reset();
    state->currentPose.Reset();
    state->targetPose.Reset();
    state->blendedPose.Reset();

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&state->label, &DAT_1458d4170);
    state->dirty = true;
    state->activeTarget = 0;
    state->pendingTarget = 0;
}
}   // namespace f4m_1404a65b0

// @f4 0x1404a67e0
// NiAVObject::SetWorldRotate   niavobject.inl:298
namespace f4m_1404a67f0 {
struct NiPoint4 // src: PDB 1.10.155
{
    float x, y, z, w;
};

struct NiMatrix3 // src: PDB 1.10.155
{
    NiPoint4 m_pEntry[3];
};

struct NiTransform // src: PDB 1.10.155
{
    NiMatrix3 m_Rotate;
};

static inline void setComponents(NiPoint4& dst, float x, float y, float z, float w)
{
    dst.x = x;
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

static inline void setYzw(NiPoint4& dst, float y, float z, float w)
{
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

class NiAVObject // src: PDB 1.10.155
{
public:
    void SetWorldRotate(const NiMatrix3& kRot); // src: PC_PDB_2019 0x1404a67f0

private:
    char pad0[0x70];
    NiTransform m_kWorld;
};

void NiAVObject::SetWorldRotate(const NiMatrix3& kRot)
{
    setComponents(m_kWorld.m_Rotate.m_pEntry[0], kRot.m_pEntry[0].x, kRot.m_pEntry[0].y, kRot.m_pEntry[0].z, kRot.m_pEntry[0].w);
    {
        float x = kRot.m_pEntry[1].x;
        float y = kRot.m_pEntry[1].y;
        float z = kRot.m_pEntry[1].z;
        float w = kRot.m_pEntry[1].w;
        m_kWorld.m_Rotate.m_pEntry[1].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[1], y, z, w);
    }
    {
        float x = kRot.m_pEntry[2].x;
        float y = kRot.m_pEntry[2].y;
        float z = kRot.m_pEntry[2].z;
        float w = kRot.m_pEntry[2].w;
        m_kWorld.m_Rotate.m_pEntry[2].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[2], y, z, w);
    }
}
}   // namespace f4m_1404a67f0

// @f4 0x1404a6870
// NiAVObject::SetWorldTranslate   niavobject.inl:289
namespace f4m_1404a6880 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToA0And4ToA4And8ToA8(uint32_t* dest, const uint32_t* src) {
    dest[40] = src[0];
    dest[41] = src[1];
    dest[42] = src[2];
}
}   // namespace f4m_1404a6880

// @f4 0x1429cf6a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429cf6b0 {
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
}   // namespace f4m_1429cf6b0

// @f4 0x1429cf6d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429cf6e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429cf6e0

// @f4 0x1429cf6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429cf6f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429cf6f0

// @f4 0x1429cf6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cf700 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cf700

// @f4 0x1429cf700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429cf710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429cf710

// @f4 0x1429cf710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429cf720 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429cf720

// @f4 0x1429cf720
// `anonymous namespace'::`dynamic initializer for 'CamShotContext''   bgscamerashot.cpp:160
namespace f4m_1429cf730 {
void BGSCameraShotContext_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_CamShotContext();
extern uint64_t DAT_1459d9890;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_CamShotContext() {
    BGSCameraShotContext_ctor(&DAT_1459d9890);
    atexit_f(destroy_CamShotContext);
}
}   // namespace f4m_1429cf730

// @f4 0x1429cf740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429cf750 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429cf750

// @f4 0x1429cf760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429cf770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429cf770

// @f4 0x1429cf780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cf790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cf790

// @f4 0x1429cf7f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429cf800 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429cf800

// @f4 0x1429cfab0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429cfac0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429cfac0

// @f4 0x1429cfad0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429cfae0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429cfae0

// @f4 0x1429cfaf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429cfb00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429cfb00

// @f4 0x1429cfb10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429cfb20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429cfb20

// @f4 0x1429cfb30
// `anonymous namespace'::`dynamic initializer for 'sCameraShotFactory''   bgscamerashot.cpp:157
namespace f4m_1429cfb40 {
extern void* sCameraShotFactory_f;
extern void* DAT_142c8bc68[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sCameraShotFactory();
int atexit_f(void (*apFunc)());

void init_sCameraShotFactory()
{
	IFormFactory_RegisterFormFactory(0x63, &sCameraShotFactory_f);
	sCameraShotFactory_f = DAT_142c8bc68;
	atexit_f(destroy_sCameraShotFactory);
}
}   // namespace f4m_1429cfb40

// @f4 0x1429cfb60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429cfb70 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d99e4;
extern "C" float DAT_1459d99e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d99e4 = v;
    DAT_1459d99e8 = v;
}
}   // namespace f4m_1429cfb70

// @f4 0x1429cfb90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429cfba0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d99d4;
extern "C" float DAT_1459d99d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d99d4 = v;
    DAT_1459d99d8 = v;
}
}   // namespace f4m_1429cfba0

// @f4 0x142b6b580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6b590 {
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
void DestroyNiPtrArray_142b6b590() {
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
}   // namespace f4m_142b6b590

// @f4 0x142b6b5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6b5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6b5f0

// @f4 0x142b6b5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6b600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6b600

// @f4 0x142b6b600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6b610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6b610

// @f4 0x142b6b610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6b620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6b620

// @f4 0x142b6b620
// `anonymous namespace'::`dynamic atexit destructor for 'CamShotContext''
namespace f4m_142b6b630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9890;
void BGSCameraShotContext_dtor(void *object);

void destroy_CamShotContext_2() { BGSCameraShotContext_dtor(&DAT_1459d9890); }
}   // namespace f4m_142b6b630
