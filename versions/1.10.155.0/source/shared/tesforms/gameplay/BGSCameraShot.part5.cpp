#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <cstring>
#include "BSTArray.h"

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

// @f4 0x142b6b620
// `anonymous namespace'::`dynamic atexit destructor for 'CamShotContext''
namespace f4m_142b6b630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9890;
void BGSCameraShotContext_dtor(void *object);

void destroy_CamShotContext_2() { BGSCameraShotContext_dtor(&DAT_1459d9890); }
}   // namespace f4m_142b6b630
