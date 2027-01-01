#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>

// @f4 0x1405597e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1405597f0 {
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
}   // namespace f4m_1405597f0

// @f4 0x140559800
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140559810 {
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
}   // namespace f4m_140559810

// @f4 0x140559840
// TESSoundDefs::RepeaterData::LoadFrom   tessound.cpp:183
namespace f4m_140559850 {
namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    // Read cursor over a byte buffer; the cursor advances even through a const streamer.
    template <class Allocator>
    class BaseT
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            uint8_t* pDest = reinterpret_cast<uint8_t*>(&arValue);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                pDest[i] = *pCurrent;
                ++pCurrent;
            }
        }

        uint16_t GetVersion() const { return usVersion; }

        void* pAllocator;                  // 0x00
        uint8_t* pBuffer;                  // 0x08
        mutable const uint8_t* pCurrent;   // 0x10
        uint16_t usVersion;                // 0x18
    };

    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

namespace TESSoundDefs
{
    struct RepeaterData
    {
        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

        float MinDelay;    // 0x00
        float MaxDelay;    // 0x04
        bool Stackable;    // 0x08
    };

    // Reads the repeat delays and, from version 0x71 on, the stackable flag.
    // src: PC_PDB_2019 0x140559850
    void RepeaterData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
    {
        arStreamer.Read(MinDelay);
        arStreamer.Read(MaxDelay);
        if (arStreamer.GetVersion() >= 0x71)
            arStreamer.Read(Stackable);
    }
}
}   // namespace f4m_140559850

// @f4 0x1405598e0
// TESSound::CalcBeamData   tessound.cpp:37
namespace f4m_1405598f0 {
// src: PC_PDB_2019 (NiPoint3A base and alignment)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(__m128 value) { Store(value); }

    NiPoint3A& operator=(const NiPoint3A& point) {
        Store(point.Load());
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& point) {
        Store(_mm_add_ps(point.Load(), Load()));
        return *this;
    }

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    __m128 Load() const { return _mm_load_ps(&x); }
    void Store(__m128 value) { _mm_store_ps(&x, value); }
};

extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 (GetOrientation signature)
class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3A& point) const {
        const __m128 value = point.Load();
        const NiMatrix3 columns = Transpose();
        const __m128 columnX = _mm_load_ps(columns.entries[0]);
        const __m128 columnY = _mm_load_ps(columns.entries[1]);
        const __m128 columnZ = _mm_load_ps(columns.entries[2]);
        const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, columnY), _mm_mul_ps(x, columnX)),
                                     _mm_mul_ps(z, columnZ)));
    }

private:
    NiMatrix3 Transpose() const {
        const __m128 rowX = _mm_load_ps(entries[0]);
        const __m128 rowY = _mm_load_ps(entries[1]);
        const __m128 rowZ = _mm_load_ps(entries[2]);
        const __m128 firstPairXY = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 lastPairXY = _mm_shuffle_ps(rowZ, DirectX_g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 firstPairZ = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 lastPairZ = _mm_shuffle_ps(rowZ, DirectX_g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 columnX = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 columnY = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 columnZ = _mm_shuffle_ps(firstPairZ, lastPairZ, _MM_SHUFFLE(2, 0, 2, 0));
        NiMatrix3 transposed;
        _mm_store_ps(transposed.entries[0], columnX);
        _mm_store_ps(transposed.entries[1], columnY);
        _mm_store_ps(transposed.entries[2], columnZ);
        return transposed;
    }

    __declspec(align(16)) float entries[3][4];
};

class TESFile;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

// src: modding community (form type and common form fields)
enum FormType : uint8_t {
    kFormType_Sound = 0x12
};

class TESForm {
public:
    virtual ~TESForm();

    const TESFile* const* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};

// src: PC_PDB_2019 (TESObjectREFR base classes)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community (array-backed event source with deferred registration)
template <class Event>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 (reference data), reasoned field names from its position and base object
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* baseObject;
};

// src: RTTI (BGSPrimitive), reasoned name for its dimensions
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    uint32_t primitiveType;
    NiPoint3 bounds;
};

// src: PC_PDB_2019 (CalcBeamData callees)
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    NiMatrix3& GetOrientation(NiMatrix3& rotation) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class TESSound {
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset);
};

// src: PC_PDB_2019 0x1405598f0
bool TESSound::CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset) {
    if (!arRef.data.baseObject || arRef.data.baseObject->formType != kFormType_Sound) {
        return false;
    }

    const BGSPrimitive* primitive = arRef.spExtraList->GetPrimitive();
    if (primitive) {
        NiMatrix3 rot;
        arRef.GetOrientation(rot);

        arOffset = primitive->bounds * -1.0f;
        arOffset = rot * arOffset;
        arOffset += arRef.data.location;

        arBeamLoc = primitive->bounds;
        arBeamLoc = rot * arBeamLoc;
        arBeamLoc += arRef.data.location;

        const float offsetY = arOffset.y;
        arOffset.y = arBeamLoc.y;
        arBeamLoc.y = offsetY;
        return true;
    }
    return false;
}
}   // namespace f4m_1405598f0

// @f4 0x140559ad0
// TESSound::TESSound   tessound.cpp:63
namespace f4m_140559ae0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};
extern void* DAT_142cb1658[];
void TESBoundAnimObject_ctor(Object* apThis);

Object* TESSound_ctor(Object* apThis)
{
	TESBoundAnimObject_ctor(apThis);
	apThis->pVtable = DAT_142cb1658;
	apThis->u1a = 0x12;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_140559ae0

// @f4 0x140559b30
// TESSound::Load   tessound.cpp:84
namespace f4m_140559b40 {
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
    CHUNK_SDSC = 0x43534453,
    CHUNK_REPT = 0x54504552,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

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


class BGSSoundDescriptorForm;

// src: symbol map (TESSoundDefs::RepeaterData, read with TESFile::GetChunkDataStructStream)
namespace TESSoundDefs
{
    struct RepeaterData
    {
        float m_minDelay;       // 00
        float m_maxDelay;       // 04
        bool m_stackable;       // 08
    };
}

// src: RTTI (TESSound)
class TESSound : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    BGSSoundDescriptorForm* m_descriptor;   // 68 SDSC
    TESSoundDefs::RepeaterData m_repeater;  // 70 REPT
};

// src: symbol map (TESSound::Load)
bool TESSound::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x12)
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
        case CHUNK_SDSC: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData_2(&formID, sizeof(formID)))
                m_descriptor = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_REPT:
            file->GetChunkDataStructStream(m_repeater);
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
}   // namespace f4m_140559b40

// @f4 0x140559d50
// TESSound::InitItemImpl   tessound.cpp:124
namespace f4m_140559d60 {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e0428[];
extern unsigned char DAT_1436cb140[];

void TESSound_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult331 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult331);
            const uint32_t value511 = outputValue1;
            const uint64_t callResult551 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult871 = RTDynamicCast(callResult551, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e0428), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = callResult871;
        }
        TESForm_SetInitialized(arg1, 1);
    }
}
}   // namespace f4m_140559d60

// @f4 0x140559dd0
// TESSound::InitializeData   tessound.cpp:75
namespace f4m_140559de0 {
// src: RTTI .?AVTESSound@@; slot 7 of its vtable resets the sound's runtime state. Its real name is not known yet.
class TESSound {
public:
    virtual void TESSound_InitializeData();  // vtable slot 7

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;  // 68
    void* unk70;  // 70
    bool unk78;   // 78
};

// Clears the two pointers and the flag that hold the sound's runtime state.
void TESSound::TESSound_InitializeData()
{
    unk68 = NULL;
    unk70 = NULL;
    unk78 = false;
}
}   // namespace f4m_140559de0

// @f4 0x140559df0
// TESSound::SetFormEditorID   tessound.cpp:172
namespace f4m_140559e00 {
// src: reasoned name

void BGSAudio_RegisterSoundForm(void*, void*);

bool TESSound_SetFormEditorID(char* rcx, char* rdx)
{
    BGSAudio_RegisterSoundForm(rdx, rcx);
    return 1;
}
}   // namespace f4m_140559e00

// @f4 0x140559e10
// TESSound::Clone3D   tessound.cpp:141
namespace f4m_140559e20 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct NiPointer {
    __int64 ptr;
};
typedef __int64 (*Callback)(void*);

extern float DAT_142c48d60;
extern unsigned char DAT_14378f110;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" void TESBoundObject_Clone3DMarker(void*, TESObjectREFR*, NiPointer&, __int64, __int64, float);
float TESObjectREFR_GetScale(TESObjectREFR*);
__int64 MemoryManager_Allocate(__int64, unsigned int, unsigned int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedString_ctor(__int64, __int64);
unsigned int BSFixedString_dtor(__int64);
extern "C" void NiObjectNET_SetName(__int64, __int64);
__int64 BSFadeNode_ctor(__int64);

class TESSound {
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d);
};

void TESSound::Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    float f;
    __int64 ptr = arsp3d.ptr;
    if (ptr != 0) {
        arsp3d.ptr = 0;
        long count0 = _InterlockedDecrement((long*)((unsigned char*)ptr + 8));
        if (count0 == 0) {
            *(__int64*)ptr;
            ((VObject*)ptr)->Unk_01();
        }
    }
    if (DAT_14378f110 != 0) {
        __int64 value3;
        f = (float)((apRequester != 0 ? TESObjectREFR_GetScale(apRequester) : DAT_142c48d60));
        TESBoundObject_Clone3DMarker(this, apRequester, arsp3d, BSFixedString_ctor((__int64)&value3, (__int64)"Sound Marker"), (__int64)"marker_soundtint.nif", f);
        BSFixedString_dtor((__int64)&value3);
        return;
    }
    if (*(int*)DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 value2 = (__int64)(MemoryManager_Allocate((__int64)DAT_1438cc980, 448, 16, 1));
    __int64 ptr2 = 0;
    if (value2 != 0) {
        ptr2 = BSFadeNode_ctor(value2);
    }
    __int64 ptr3 = arsp3d.ptr;
    if (ptr3 != ptr2) {
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)((signed char*)ptr2 + 8u));
        }
        arsp3d.ptr = ptr2;
        if (ptr3 != 0) {
            long count1 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
            if (count1 == 0) {
                *(__int64*)ptr3;
                ((VObject2*)ptr3)->Unk_01();
            }
        }
    }
    auto t2 = *(__int64*)this;
    auto t4 = arsp3d.ptr;
    __int64 name = ((Callback)*(__int64*)((char*)t2 + 464))(this);
    __int64 s = BSFixedString_ctor((__int64)&locals, name);
    NiObjectNET_SetName(t4, s);
    BSFixedString_dtor((__int64)&locals);
}
}   // namespace f4m_140559e20

// @f4 0x140559f70
// TESSound::UnClone3D   tessound.cpp:164
namespace f4m_140559f80 {
void TESObject_ClearRequesterHandle();

void TESSound_UnClone3D(void)
{
    TESObject_ClearRequesterHandle();
    return;
}
}   // namespace f4m_140559f80

// @f4 0x140559f80
// <lambda_69ec7c0310bf61514ffb577b6512ac60>::<lambda_69ec7c0310bf61514ffb577b6512ac60>   bsqueuedresourcecollection.h:216
namespace f4m_140559f90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_69ec7c03_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140559f90

// @f4 0x140559f90
// <lambda_69ec7c0310bf61514ffb577b6512ac60>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140559fa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_69ec7c03_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140559fa0

// @f4 0x14055a010
// <lambda_f86b5dd7381149c17bd7ad3c3ebb5145>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14055a020 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f86b5dd7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14055a020

// @f4 0x14055a0a0
// <lambda_e8e9046bf109b116f8ef5a1d35e1eedb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055a0b0 {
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

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_e8e9046b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055a0b0

// @f4 0x14055a0f0
// <lambda_e8e9046bf109b116f8ef5a1d35e1eedb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14055a100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e8e9046b(ManagedObject* const& object)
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
}   // namespace f4m_14055a100

// @f4 0x14055a170
// <lambda_133e822952628f5ed90570e1dfba00bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14055a180 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_133e8229_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14055a180

// @f4 0x14055a190
// <lambda_133e822952628f5ed90570e1dfba00bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14055a1a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_133e8229(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14055a1a0

// @f4 0x14055a1d0
// TESFile::GetChunkDataStructStream<TESSoundDefs::RepeaterData>   tesfile.h:638
namespace f4m_14055a1e0 {
namespace BSStreamer {
class ScrapAllocator {
public:
    void* data;
    uint32_t size;
protected:
    void Allocate();
    void Free();
};
}

struct ThreadSafeFileMapStandIn {
    uint64_t table[6];
};

struct FORM {
    uint32_t type;
    uint32_t size;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t unknown;
};

namespace TESSoundDefs {
struct RepeaterData {
    float MinDelay;
    float MaxDelay;
    bool Stackable;
};
}

struct StructStreamBuffer : BSStreamer::ScrapAllocator {
    void Acquire() { Allocate(); }
    void Release() { Free(); }
    const uint8_t* cursor;
    uint16_t formVersion;
    template <typename T> void Read(T& value)
    {
        uint8_t* dest = reinterpret_cast<uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); i++)
            dest[i] = *cursor++;
    }
};

class TESFile {
public:
    template <typename T> bool GetChunkDataStructStream(T& aStruct);
    bool GetChunkData(void* buffer, uint32_t size);

    int m_lastError;
    TESFile* pThreadSafeParent;
    ThreadSafeFileMapStandIn ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x14055a1e0
template <>
bool TESFile::GetChunkDataStructStream<TESSoundDefs::RepeaterData>(TESSoundDefs::RepeaterData& aStruct)
{
    StructStreamBuffer buffer;
    buffer.size = m_actualChunkSize;
    buffer.Acquire();
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.formVersion = m_currentform.formVersion;
    bool ok = GetChunkData(buffer.data, buffer.size);
    if (ok) {
        buffer.Read(aStruct.MinDelay);
        buffer.Read(aStruct.MaxDelay);
        if (buffer.formVersion >= 0x71)
            buffer.Read(aStruct.Stackable);
    }
    buffer.Release();
    return ok;
}
}   // namespace f4m_14055a1e0

// @f4 0x14055a2e0
// ConcreteFormFactory<TESSound,18>::ConcreteFormFactory<TESSound,18>   tesform.h:206
namespace f4m_14055a2f0 {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(18, this);
}
}   // namespace f4m_14055a2f0

// @f4 0x14055a360
// ConcreteFormFactory<TESSound,18>::~ConcreteFormFactory<TESSound,18>   tesform.h:207
namespace f4m_14055a370 {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(18);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14055a370

// @f4 0x14055a430
// ConcreteObjectFormFactory<TESSound,18,23,8>::`scalar deleting destructor'
namespace f4m_14055a440 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESSound (form type 0x12).
struct TESSoundFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb1998; // ConcreteFormFactory<TESSound, 18> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESSoundFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESSound, 18, 23, 8> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESSoundFormFactory* ConcreteObjectFormFactory_TESSound_ScalarDeletingDestructor(TESSoundFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb1998;
    IFormFactory_UnregisterFormFactory(0x12);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055a440

// @f4 0x14055a4a0
// TESSound::`scalar deleting destructor'
namespace f4m_14055a4b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundAnimObject_dtor(void* object);

// src: RTTI (TESSound, vtable slot 0 is its scalar deleting destructor)
class TESSound
{
public:
	virtual ~TESSound() { TESBoundAnimObject_dtor(this); }

	void* TESSound_scalar_deleting_destructor(unsigned int flags);
};

void* TESSound::TESSound_scalar_deleting_destructor(unsigned int flags)
{
	this->TESSound::~TESSound();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14055a4b0

// @f4 0x14055a500
// ConcreteFormFactory<TESSound,18>::Create   tesform.h:210
namespace f4m_14055a510 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb1658[];
void MemoryManager_UpdateInitState(void*, void*);
void TESBoundAnimObject_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x80, 0, false));
	if (r1)
	{
	TESBoundAnimObject_ctor(r1);
	r1->u1a = 0x12;
	r1->pVtable = DAT_142cb1658;
	r1->u68 = 0;
	r1->u70 = 0;
	r1->u78 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14055a510

// @f4 0x14055a580
// ConcreteFormFactory<TESSound,18>::GetFormID   tesform.h:219
namespace f4m_14055a590 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESSound;

const ENUM_FORM_ID kSOUN = static_cast<ENUM_FORM_ID>(0x12);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESSound, kSOUN>*)
{
    return kSOUN;
}
}   // namespace f4m_14055a590

// @f4 0x14055a590
// ConcreteFormFactory<TESSound,18>::GetFormName   tesform.h:215
namespace f4m_14055a5a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055a5a0

// @f4 0x14055a5a0
// ConcreteObjectFormFactory<TESSound,18,23,8>::GetObjectCategory   tesform.h:235
namespace f4m_14055a5b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_CATEGORY_TYPE kTESSoundObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(8);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    static_cast<OBJECT_TYPE>(23), kTESSoundObjectCategory> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESSoundObjectFactory*)
{
    return kTESSoundObjectCategory;
}
}   // namespace f4m_14055a5b0

// @f4 0x14055a5b0
// ConcreteObjectFormFactory<TESSound,18,23,8>::GetObjectName   tesform.h:233
namespace f4m_14055a5c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055a5c0

// @f4 0x14055a5c0
// ConcreteObjectFormFactory<TESSound,18,23,8>::GetObjectType   tesform.h:234
namespace f4m_14055a5d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_TYPE kTESSoundObjectType = static_cast<OBJECT_TYPE>(23);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    kTESSoundObjectType, static_cast<OBJECT_CATEGORY_TYPE>(8)> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESSoundObjectFactory*)
{
    return kTESSoundObjectType;
}
}   // namespace f4m_14055a5d0

// @f4 0x1429d29f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d2a00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d2a00

// @f4 0x1429d2a00
// `anonymous namespace'::`dynamic initializer for 'sSoundFactory''   tessound.cpp:28
namespace f4m_1429d2a10 {
extern void* sSoundFactory_f;
extern void* DAT_142cb19e8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundFactory();
int atexit_f(void (*apFunc)());

void init_sSoundFactory()
{
	IFormFactory_RegisterFormFactory(0x12, &sSoundFactory_f);
	sSoundFactory_f = DAT_142cb19e8;
	atexit_f(destroy_sSoundFactory);
}
}   // namespace f4m_1429d2a10
