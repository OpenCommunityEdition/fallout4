#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <string.h>
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1406119f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140611a00 {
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
}   // namespace f4m_140611a00

// @f4 0x140611a40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140611a50 {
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
}   // namespace f4m_140611a50

// @f4 0x140611b50
// <lambda_a86b6985ec769d5fdffacca1a7ece6b4>::operator()   bgsbasealias.h:166
namespace f4m_140611b60 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_a86b6985_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140611b60

// @f4 0x140611b80
// <lambda_a86b6985ec769d5fdffacca1a7ece6b4>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140611b90 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_a86b6985(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140611b90

// @f4 0x140611bb0
// RESPONSE_DATA_FILE::LoadFrom   tesresponse.cpp:761
namespace f4m_140611bc0 {
// src: RTTI
class TESForm
{
public:
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* vtable;
    void* sourceFiles;        // src: modding community
    uint32_t formFlags;       // src: modding community
    uint32_t formID;          // src: modding community
    uint16_t inGameFormFlags; // src: modding community
    uint8_t formType;         // src: modding community
};

// src: RTTI (form type 4)
class BGSKeyword : public TESForm
{
};

namespace BSStreamer
{
    // src: PC_PDB_2019 (class name from LoadFrom's signature)
    class ScrapStreamer
    {
    public:
        // src: reasoned name
        template <class T> void Read(T& value) const
        {
            uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                bytes[i] = *current++;
            }
        }

        // src: reasoned name
        void Skip(uint32_t size) const { current += size; }

        void* unk00;
        void* unk08;
        mutable const uint8_t* current; // src: reasoned name
        uint16_t version;               // src: reasoned name
    };
}

// src: PC_PDB_2019 (class name)
class RESPONSE_DATA_FILE
{
public:
    // src: PC_PDB_2019 0x140611bc0
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    BGSKeyword* keyword; // src: reasoned name
    uint64_t unk08;
    int32_t unk10;
    int32_t unk14;
    uint16_t unk18;
    uint8_t unk1A;
    uint8_t unk1B;
};

// src: PC_PDB_2019 0x140611bc0
void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& stream)
{
    uint32_t keywordID = 0;
    if (stream.version < 0x56)
    {
        stream.Skip(8);
    }
    else
    {
        stream.Read(keywordID);
        if (keywordID != 0xFFFFFFFF)
        {
            TESForm* form = TESForm::GetFormByNumericID(keywordID);
            keyword = (form && form->formType == 4) ? static_cast<BGSKeyword*>(form) : 0;
        }
    }
    if (stream.version < 0x77)
    {
        stream.Skip(4);
    }
    uint32_t value = 0;
    stream.Read(unk1A);
    stream.Read(value);
    stream.Read(unk1B);
    stream.Read(unk18);
    if (stream.version >= 0x74)
    {
        stream.Read(unk10);
        stream.Read(unk14);
    }
    else
    {
        unk10 = -1;
        unk14 = -1;
    }
    unk08 = value;
}
}   // namespace f4m_140611bc0

// @f4 0x140611d70
// TESResponse::TESResponse   tesresponse.cpp:92
namespace f4m_140611d80 {
class BSFixedStringCS
{
public:
    const void* entry;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty();
void BSFixedString_ctor(BSFixedString* self, const char* text);
const char* BSFixedString_QString(const BSFixedString* self);
void BSFixedStringCS_ctor(BSFixedStringCS* self, const char* text);
int atexit_f(void (*func)());

struct ExpressionDefaults
{
    uint16_t flags;
    uint16_t faceArchetype;
};

class TESResponse
{
public:
    TESResponse();

private:
    BSFixedStringCS responseText;
    TESResponse* next;
    uint16_t emotion;
    ExpressionDefaults expression;
};

// src: PC_PDB_2019 0x140611d80
TESResponse::TESResponse()
{
    unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedStringCS_ctor(&responseText, BSFixedString_QString(&DAT_1458d4170));
    TESResponse*& n = next;
    n = 0;
    emotion = 0;
    uint32_t defaults = 0xffff0000;
    memcpy(&expression, &defaults, sizeof(expression));
}
}   // namespace f4m_140611d80

// @f4 0x140611df0
// TESResponse::~TESResponse   tesresponse.cpp:103
namespace f4m_140611e00 {
extern "C" void TESResponse_SetCameraPath(void* self, int value);
extern "C" void TESResponse_SetStopOnSceneEnd(void* self, int value);
extern "C" void TESResponse_SetSpeakerIdle(void* self, int value);
extern "C" void TESResponse_SetListenerIdle(void* self, int value);
extern "C" void TESResponse_SetVoiceSound(void* self, int value);
extern "C" void TESResponse_SetCameraTargetAlias(void* self, uint32_t value);
extern "C" void TESResponse_SetCameraLocationAlias(void* self, uint32_t value);
extern "C" void BSFixedStringCS_dtor(void* self);

extern "C" void TESResponse_dtor(void* self)
{
    TESResponse_SetCameraPath(self, 0);
    TESResponse_SetStopOnSceneEnd(self, 0);
    TESResponse_SetSpeakerIdle(self, 0);
    TESResponse_SetListenerIdle(self, 0);
    TESResponse_SetVoiceSound(self, 0);
    TESResponse_SetCameraTargetAlias(self, 0xFFFFFFFFU);
    TESResponse_SetCameraLocationAlias(self, 0xFFFFFFFFU);
    BSFixedStringCS_dtor(self);
}
}   // namespace f4m_140611e00

// @f4 0x140611e60
// TESResponse::Copy   tesresponse.cpp:487
namespace f4m_140611e70 {
extern uint64_t BGSKeyword_GetIndexForTypedKeyword(uint64_t, uint64_t);
extern uint64_t BGSKeyword_GetTypedKeywordByIndex(uint64_t, uint64_t);
extern uint64_t TESResponse_GetSpeakerIdle(uint64_t);
extern void TESResponse_SetSpeakerIdle(uint64_t, uint64_t);
extern uint64_t TESResponse_GetListenerIdle(uint64_t);
extern void TESResponse_SetListenerIdle(uint64_t, uint64_t);
extern uint64_t TESResponse_GetVoiceSound(uint64_t);
extern void TESResponse_SetVoiceSound(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraPath(uint64_t);
extern void TESResponse_SetCameraPath(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraTargetAlias(uint64_t);
extern void TESResponse_SetCameraTargetAlias(uint64_t, uint64_t);
extern uint64_t TESResponse_GetCameraLocationAlias(uint64_t);
extern void TESResponse_SetCameraLocationAlias(uint64_t, uint64_t);
extern uint64_t TESResponse_GetStopOnSceneEnd(uint64_t);
extern void TESResponse_SetStopOnSceneEnd(uint64_t, uint64_t);
extern void BSFixedStringCS_op_assign(uint64_t, uint64_t);

void TESResponse_Copy(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint16_t value2;
  uint32_t value3;
  uint64_t value4;

  memcpy_s((void *)(argument1 + 0x10), (size_t)(4), (const void *)(argument2 + 0x10), (size_t)(4));
  BSFixedStringCS_op_assign((uint64_t)(argument1), (uint64_t)(argument2));
  value4 = TESResponse_GetSpeakerIdle((uint64_t)(argument2));
  TESResponse_SetSpeakerIdle((uint64_t)(argument1), (uint64_t)(value4));
  value4 = TESResponse_GetListenerIdle((uint64_t)(argument2));
  TESResponse_SetListenerIdle((uint64_t)(argument1), (uint64_t)(value4));
  *(uint16_t *)(argument1 + 0x10) = *(uint16_t *)(argument2 + 0x10);
  value4 = TESResponse_GetCameraPath((uint64_t)(argument2));
  TESResponse_SetCameraPath((uint64_t)(argument1), (uint64_t)(value4));
  value3 = (uint32_t)TESResponse_GetCameraTargetAlias((uint64_t)(argument2));
  TESResponse_SetCameraTargetAlias((uint64_t)(argument1), (uint64_t)(value3));
  value3 = (uint32_t)TESResponse_GetCameraLocationAlias((uint64_t)(argument2));
  TESResponse_SetCameraLocationAlias((uint64_t)(argument1), (uint64_t)(value3));
  value1 = (uint8_t)TESResponse_GetStopOnSceneEnd((uint64_t)(argument2));
  TESResponse_SetStopOnSceneEnd((uint64_t)(argument1), (uint64_t)(value1));
  value4 = TESResponse_GetVoiceSound((uint64_t)(argument2));
  TESResponse_SetVoiceSound((uint64_t)(argument1), (uint64_t)(value4));
  value4 = BGSKeyword_GetTypedKeywordByIndex((uint64_t)(0xf), (uint64_t)(*(uint16_t *)(argument2 + 0x14)));
  value2 = (uint16_t)BGSKeyword_GetIndexForTypedKeyword((uint64_t)(value4), (uint64_t)(0xf));
  *(uint16_t *)(argument1 + 0x14) = value2;
  return;
}
}   // namespace f4m_140611e70

// @f4 0x140611f70
// TESResponse::Load   tesresponse.cpp:547
namespace f4m_140611f80 {
enum ChunkID
{
    CHUNK_TRDA = 0x41445254,
    CHUNK_TRDT = 0x54445254,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void BSStreamer_ScrapAllocator_Allocate();                                     // Allocate
        void BSStreamer_ScrapAllocator_Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        // Copies the next value out of the chunk, byte by byte.  src: reasoned name
        template <class T> void Read(T& arValue) const
        {
            char* pDest = (char*)&arValue;
            for (uint32_t i = 0; i < sizeof(T); ++i)
                pDest[i] = *const_cast<ScrapStreamer*>(this)->m_cur++;
        }
        void Skip(uint32_t auiBytes) const { const_cast<ScrapStreamer*>(this)->m_cur += auiBytes; }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad00[0x1a];
    uint8_t cFormType;      // 1a
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_FACE_ARCHETYPE = 15,     // src: reasoned name (the type of BGSTypedKeywordValue<15>)
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class BGSSoundDescriptorForm;

// The TRDA chunk.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom); field names: reasoned
struct RESPONSE_DATA_FILE
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSKeyword* pFaceArchetype;             // 00
    BGSSoundDescriptorForm* pVoiceSound;    // 08
    uint32_t uiCameraTargetAlias;           // 10
    uint32_t uiCameraLocationAlias;         // 14
    uint16_t usInterruptPercentage;         // 18
    uint8_t cResponseNumber;                // 1a
    bool bUseEmotionAnim;                   // 1b
};

// The old TRDT chunk.  src: reasoned name (layout from the code)
struct RESPONSE_DATA_OLD
{
    uint32_t uiEmotionType;                 // 00
    uint32_t uiEmotionValue;                // 04
    uint32_t uiUnused;                      // 08
    uint8_t cResponseNumber;                // 0c
    uint32_t uiVoiceSoundFormID;            // 10
    bool bUseEmotionAnim;                   // 14
    uint16_t usInterruptPercentage;         // 16
};

// src: PC_PDB_2019
template <int N>
struct BGSTypedKeywordValue
{
    uint16_t usIndex;
};

// src: PC_PDB_2019
class TESResponse
{
public:
    // src: PC_PDB_2019 (field names: reasoned)
    struct RespData
    {
        uint16_t usInterruptPercentage;     // 00
        uint8_t cResponseNumber;            // 02
        bool bUseEmotionAnim;               // 03
    };

    void Load(TESFile* apFile);
    void SetVoiceSound(BGSSoundDescriptorForm* apSound);
    void SetCameraTargetAlias(uint32_t auiAlias);
    void SetCameraLocationAlias(uint32_t auiAlias);

    const char* ResponseText;                   // 00 (a BGSLocalizedStringIL)
    TESResponse* pNext;                         // 08
    RespData Data;                              // 10
    BGSTypedKeywordValue<15> FaceArchetype;     // 14
};

// Defined in this unit ahead of TESResponse::Load (the caller relies on it not keeping the address of the data).
// The body is reconstructed from 0x140611bc0 but not matched on its own.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom)
inline void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiFormID = 0;
    if (arStreamer.m_version < 0x56) {
        arStreamer.Skip(8);
    } else {
        arStreamer.Read(uiFormID);
        if (uiFormID != (uint32_t)-1) {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            pFaceArchetype = pForm && pForm->cFormType == 4 ? (BGSKeyword*)pForm : 0;
        }
    }
    if (arStreamer.m_version < 0x77)
        arStreamer.Skip(4);
    uiFormID = 0;
    arStreamer.Read(cResponseNumber);
    arStreamer.Read(uiFormID);
    arStreamer.Read(bUseEmotionAnim);
    arStreamer.Read(usInterruptPercentage);
    if (arStreamer.m_version >= 0x74) {
        arStreamer.Read(uiCameraTargetAlias);
        arStreamer.Read(uiCameraLocationAlias);
    } else {
        uiCameraTargetAlias = (uint32_t)-1;
        uiCameraLocationAlias = (uint32_t)-1;
    }
    pVoiceSound = (BGSSoundDescriptorForm*)(uintptr_t)uiFormID;
}

// src: PC_PDB_2019 (TESResponse::Load)
void TESResponse::Load(TESFile* apFile)
{
    if (!apFile)
        return;
    if (apFile->TESFile_GetTESChunk() == CHUNK_TRDA) {
        RESPONSE_DATA_FILE filedata;
        filedata.pFaceArchetype = 0;
        filedata.pVoiceSound = 0;
        filedata.uiCameraTargetAlias = (uint32_t)-1;
        filedata.uiCameraLocationAlias = (uint32_t)-1;
        filedata.usInterruptPercentage = 0;
        filedata.cResponseNumber = 0;
        filedata.bUseEmotionAnim = true;
        {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = apFile->m_chunkSize;
            stream.BSStreamer_ScrapAllocator_Allocate();
            stream.Start(apFile->m_formVersion);
            if (apFile->TESFile_GetChunkData(stream.m_data, stream.m_size))
                filedata.LoadFrom(stream);
            stream.BSStreamer_ScrapAllocator_Free();
        }
        Data.bUseEmotionAnim = filedata.bUseEmotionAnim;
        Data.cResponseNumber = filedata.cResponseNumber;
        Data.usInterruptPercentage = filedata.usInterruptPercentage;
        SetVoiceSound(filedata.pVoiceSound);
        FaceArchetype.usIndex = BGSKeyword::GetIndexForTypedKeyword(filedata.pFaceArchetype, BGSKeyword::KT_FACE_ARCHETYPE);
        SetCameraTargetAlias(filedata.uiCameraTargetAlias);
        SetCameraLocationAlias(filedata.uiCameraLocationAlias);
    } else if (apFile->TESFile_GetTESChunk() == CHUNK_TRDT) {
        RESPONSE_DATA_OLD oldData;
        oldData.uiEmotionType = 0;
        oldData.usInterruptPercentage = 0;
        oldData.uiEmotionValue = 50;
        oldData.uiUnused = 0;
        oldData.cResponseNumber = 0;
        oldData.uiVoiceSoundFormID = 0;
        oldData.bUseEmotionAnim = true;
        apFile->TESFile_GetChunkData(&oldData, sizeof(oldData));
        Data.bUseEmotionAnim = oldData.bUseEmotionAnim;
        Data.cResponseNumber = oldData.cResponseNumber;
        Data.usInterruptPercentage = oldData.usInterruptPercentage;
        SetVoiceSound((BGSSoundDescriptorForm*)(uintptr_t)oldData.uiVoiceSoundFormID);
    }
}
}   // namespace f4m_140611f80

// @f4 0x140612130
// TESResponse::LoadResponseText   tesresponse.cpp:581
namespace f4m_140612140 {
void BGSLocalizedStringIL_LoadChunk();

void TESResponse_LoadResponseText(void)
{
    BGSLocalizedStringIL_LoadChunk();
    return;
}
}   // namespace f4m_140612140

// @f4 0x140612140
// TESResponse::InitItem   tesresponse.cpp:611
namespace f4m_140612150 {
class TESFile;
class BGSBaseAlias;
class BGSSoundDescriptorForm;
class BGSCameraPath;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);

    void* pad08;
    unsigned int iFormFlags;      // 0x10
    unsigned int iFormID;         // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;      // 0x1a
};

class TESIdleForm : public TESForm
{
};

class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiID) const;
};

class TESTopic : public TESForm
{
public:
    char pad20[0x40 - 0x20];
    TESQuest* pOwnerQuest;        // 0x40
    TESQuest* GetOwnerQuest() const { return pOwnerQuest; }
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;       // 0x20
};

namespace BGSAudio
{
BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

// `anonymous namespace'::ResponseWarn
void ResponseWarn_f(const char* apType, TESForm* apOwner, unsigned int auiFormID);

class TESResponse
{
public:
    struct RespData
    {
        unsigned short usEmotionValue;
        unsigned short usPad;
    };

    void InitItem(TESForm* apOwner);

    BGSSoundDescriptorForm* GetVoiceSound() const;
    void SetVoiceSound(BGSSoundDescriptorForm* apSound);
    TESIdleForm* GetSpeakerIdle() const;
    void SetSpeakerIdle(TESIdleForm* apIdle);
    TESIdleForm* GetListenerIdle() const;
    void SetListenerIdle(TESIdleForm* apIdle);
    BGSCameraPath* GetCameraPath() const;
    void SetCameraPath(BGSCameraPath* apPath);
    unsigned int GetCameraTargetAlias() const;
    void SetCameraTargetAlias(unsigned int auiAlias);
    unsigned int GetCameraLocationAlias() const;
    void SetCameraLocationAlias(unsigned int auiAlias);

    void* ResponseText;           // 0x00
    TESResponse* pNext;           // 0x08
    RespData Data;                // 0x10
    unsigned int FaceArchetype;   // 0x14
};

// src: PC_PDB_2019 0x140612150
void TESResponse::InitItem(TESForm* apOwner)
{
    unsigned int formID = 0;

    BGSSoundDescriptorForm* pSound = GetVoiceSound();
    if (pSound)
    {
        formID = (unsigned int)(uintptr_t)pSound;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            pSound = BGSAudio::GetSoundDescriptor(formID);
            if (!pSound)
                ResponseWarn_f("Sound", apOwner, formID);
        }
        SetVoiceSound(pSound);
    }

    TESIdleForm* pSpeakerIdle = GetSpeakerIdle();
    if (pSpeakerIdle)
    {
        formID = (unsigned int)(uintptr_t)pSpeakerIdle;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
            if (!pSpeakerIdle)
                ResponseWarn_f("speaker idle", apOwner, formID);
        }
        SetSpeakerIdle(pSpeakerIdle);
    }

    TESIdleForm* pListenerIdle = GetListenerIdle();
    if (pListenerIdle)
    {
        formID = (unsigned int)(uintptr_t)pListenerIdle;
        if (formID && apOwner)
        {
            TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
            pListenerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
            if (!pListenerIdle)
                ResponseWarn_f("listener idle", apOwner, formID);
        }
        SetListenerIdle(pListenerIdle);
    }

    TESTopicInfo* pInfo = (apOwner && apOwner->cFormType == 0x4f) ? static_cast<TESTopicInfo*>(apOwner) : 0;
    TESTopic* pTopic = pInfo->pParentTopic;
    TESQuest* pQuest = pTopic ? pTopic->GetOwnerQuest() : 0;
    if (pQuest)
    {
        unsigned int uiTarget = GetCameraTargetAlias();
        if (uiTarget != 0xFFFFFFFF && !pQuest->GetAlias(uiTarget))
            SetCameraTargetAlias(0xFFFFFFFF);
        unsigned int uiLocation = GetCameraLocationAlias();
        if (uiLocation != 0xFFFFFFFF && !pQuest->GetAlias(uiLocation))
            SetCameraLocationAlias(0xFFFFFFFF);
    }
    else
    {
        SetCameraTargetAlias(0xFFFFFFFF);
        SetCameraLocationAlias(0xFFFFFFFF);
    }

    unsigned int uiPathID = (unsigned int)(uintptr_t)GetCameraPath();
    TESForm* pPathForm = TESForm::GetFormByNumericID(uiPathID);
    if (pPathForm && pPathForm->cFormType == 0x64)
        SetCameraPath((BGSCameraPath*)pPathForm);
    else
        SetCameraPath(0);
    if (Data.usEmotionValue > 100)
        Data.usEmotionValue = 0;
}
}   // namespace f4m_140612150

// @f4 0x140612390
// TESResponse::GetResponseText   tesresponse.cpp:114
namespace f4m_1406123a0 {
void BGSLocalizedStringIL_QString();

void TESResponse_GetResponseText(void)
{
    BGSLocalizedStringIL_QString();
    return;
}
}   // namespace f4m_1406123a0

// @f4 0x1406123a0
// TESResponse::GetAudioQuestTopicCombined   tesresponse.cpp:396
namespace f4m_1406123b0 {
// src: PC_PDB_2019 0x1406123b0  TESResponse::GetAudioQuestTopicCombined
extern int FormatTextBuffer(char* buf, unsigned __int64 size, const char* fmt, ...);
typedef const char* (*GetEDIDFn)(void*);
static inline const char* GetEDID(void* o) { return (*(GetEDIDFn**)o)[0x1d0 / 8](o); }
struct Topic { char pad[0x40]; void* quest; };

void TESResponse_GetAudioQuestTopicCombined(const Topic* apTopic, char* apOutBuffer, unsigned int auiBufferSize)
{
    if (!auiBufferSize) return;
    if (!apOutBuffer || !apTopic || !apTopic->quest) return;
    apOutBuffer[0] = 0;
    char pquestname[0x110];
    char ptopicname[0x110];
    const char* s = GetEDID(apTopic->quest);
    char* d = pquestname;
    while ((*d++ = *s++)) {}
    s = GetEDID((void*)apTopic);
    d = ptopicname;
    while ((*d++ = *s++)) {}
    unsigned __int64 ql = strlen(pquestname);
    unsigned __int64 tl = strlen(ptopicname);
    if (ql + tl > 0x19) {
        unsigned __int64 n = 0xf;
        if (ql > 10) pquestname[10] = 0;
        else n = 0x19 - ql;
        ptopicname[n] = 0;
    }
    FormatTextBuffer(apOutBuffer, auiBufferSize, "%s_%s", pquestname, ptopicname);
}
}   // namespace f4m_1406123b0

// @f4 0x1406124e0
// TESResponse::GetAudioFilename   tesresponse.cpp:439
namespace f4m_1406124f0 {
struct R24F0Form;

// A form as the name builder reads it: its id at +0x14, its topic at +0x20 and its shared info at +0x30.
struct R24F0Form {
    char unk00[0x14];         // 00
    uint32_t formID;          // 14
    char unk18[0x08];         // 18
    R24F0Form* topic;         // 20
    char unk28[0x08];         // 28
    R24F0Form* shared;        // 30
};

// A response: its number at +0x12.
struct R24F0Response {
    char unk00[0x12];         // 00
    uint8_t number;           // 12
};

const char* TESTopicInfo_GetOverrideFilename(R24F0Form* info);                    // the info's editor id, or NULL
void* TESForm_GetFile(R24F0Form* form, uint32_t index);          // the form's file
bool TESFile_GetSmallFile(void* file);                                // whether the file is a light file
void TESResponse_GetAudioQuestTopicCombined(R24F0Form* topic, char* buffer, uint32_t size);  // the topic's name
void BSsprintf_f(char* buffer, uint32_t size, const char* format, ...);  // formats text

// src: reasoned name (a response's file name; the real name is not known yet).
// Builds the response's file name: "New Response" for response 0, else the info's editor id or its file-local id
// (with the topic's name in front when asked) followed by the response number.
void TESResponse_GetAudioFilename(R24F0Response* response, char* name, R24F0Form* topic, R24F0Form* info, bool withTopic)
{
    if (!topic || !info) {
        return;
    }
    if (info->shared) {
        topic = info->shared->topic;
        info = info->shared;
    }
    const uint32_t number = response->number;
    if (number) {
        const char* editorID = TESTopicInfo_GetOverrideFilename(info);
        if (editorID) {
            BSsprintf_f(name, 0x104, "%s_%u", editorID, number);
            return;
        }
        void* file = TESForm_GetFile(info, 0);
        const uint32_t mask = file && TESFile_GetSmallFile(file) ? 0xFFF : 0xFFFFFF;
        const uint32_t localID = info->formID & mask;
        if (withTopic) {
            char topicName[0x104];
            TESResponse_GetAudioQuestTopicCombined(topic, topicName, sizeof(topicName));
            BSsprintf_f(name, 0x104, "%s_%08X_%u", topicName, localID, number);
        } else {
            BSsprintf_f(name, 0x104, "%08X_%u", localID, number);
        }
    } else {
        strcpy_s(name, 0x104, "New Response");
    }
}
}   // namespace f4m_1406124f0

// @f4 0x140612620
// TESResponse::GetAnimFaceArchType   tesresponse.cpp:310
namespace f4m_140612630 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned short u14;
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void TESResponse_GetAnimFaceArchType(Object* apThis)
{
	BGSKeyword_GetTypedKeywordByIndex(0xf, apThis->u14);
}
}   // namespace f4m_140612630

// @f4 0x140612640
// TESResponse::SetAnimFaceArchType   tesresponse.cpp:317
namespace f4m_140612650 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned short u14;
};

unsigned short BGSKeyword_GetIndexForTypedKeyword(unsigned __int64, unsigned int);

void TESResponse_SetAnimFaceArchType(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned short r0 = BGSKeyword_GetIndexForTypedKeyword(auiArg1, 0xf);
	unsigned __int64 v0 = r0;
	apThis->u14 = (unsigned short)v0;
}
}   // namespace f4m_140612650

// @f4 0x140612710
// TESResponse::SetSpeakerIdle   tesresponse.cpp:335
namespace f4m_140612720 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class TESIdleForm;

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, TESIdleForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, TESIdleForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    ResponseIdleTraits;

extern BSReadWriteLock DAT_1459db440;                          // guards the response override maps
extern BSTScatterTable<ResponseIdleTraits> DAT_143716310;      // response -> speaker idle

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetSpeakerIdle(TESIdleForm* apIdle);

    void* ResponseText;         // 00 (BGSLocalizedStringIL)
    TESResponse* pNext;         // 08
    uint32_t Data;              // 10 (TESResponse::RespData)
    uint32_t FaceArchetype;     // 14 (BGSTypedKeywordValue<15>)
};

// src: PC_PDB_2019 0x140612720
void TESResponse::SetSpeakerIdle(TESIdleForm* apIdle)
{
    DAT_1459db440.LockForWrite();
    if (!apIdle)
        DAT_143716310.Remove(this);
    else
        DAT_143716310.SetAt(this, apIdle);
    DAT_1459db440.UnlockWrite();
}
}   // namespace f4m_140612720

// @f4 0x140612930
// TESResponse::SetListenerIdle   tesresponse.cpp:358
namespace f4m_140612940 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class TESIdleForm;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, TESIdleForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, TESIdleForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db448;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_143716340;        // TESResponse -> listener idle

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetListenerIdle(TESIdleForm* apIdle);
};

// src: PC_PDB_2019 0x140612940
void TESResponse::SetListenerIdle(TESIdleForm* apIdle)
{
    DAT_1459db448.LockForWrite();
    if (!apIdle)
        DAT_143716340.Remove(this);
    else
        DAT_143716340.SetAt(this, apIdle);
    DAT_1459db448.UnlockWrite();
}
}   // namespace f4m_140612940

// @f4 0x140612b50
// TESResponse::SetVoiceSound   tesresponse.cpp:381
namespace f4m_140612b60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class BGSSoundDescriptorForm;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db450;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_143716370;        // TESResponse -> voice sound

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetVoiceSound(BGSSoundDescriptorForm* apVoiceSound);
};

// src: PC_PDB_2019 0x140612b60
void TESResponse::SetVoiceSound(BGSSoundDescriptorForm* apVoiceSound)
{
    DAT_1459db450.LockForWrite();
    if (!apVoiceSound)
        DAT_143716370.Remove(this);
    else
        DAT_143716370.SetAt(this, apVoiceSound);
    DAT_1459db450.UnlockWrite();
}
}   // namespace f4m_140612b60

// @f4 0x140612dd0
// TESResponse::SetCameraPath   tesresponse.cpp:228
namespace f4m_140612de0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class BGSCameraPath;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, BGSCameraPath*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, BGSCameraPath*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db420;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_143716250;        // TESResponse -> camera path

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraPath(BGSCameraPath* apPath);
};

// src: PC_PDB_2019 0x140612de0
void TESResponse::SetCameraPath(BGSCameraPath* apPath)
{
    DAT_1459db420.LockForWrite();
    if (!apPath)
        DAT_143716250.Remove(this);
    else
        DAT_143716250.SetAt(this, apPath);
    DAT_1459db420.UnlockWrite();
}
}   // namespace f4m_140612de0

// @f4 0x140612ff0
// TESResponse::SetCameraTargetAlias   tesresponse.cpp:275
namespace f4m_140613000 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db430;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_1437162b0;        // TESResponse -> camera target alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraTargetAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613000
void TESResponse::SetCameraTargetAlias(uint32_t aID)
{
    DAT_1459db430.LockForWrite();
    if (aID == (uint32_t)-1)
        DAT_1437162b0.Remove(this);
    else
        DAT_1437162b0.SetAt(this, aID);
    DAT_1459db430.UnlockWrite();
}
}   // namespace f4m_140613000

// @f4 0x140613210
// TESResponse::SetCameraLocationAlias   tesresponse.cpp:298
namespace f4m_140613220 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db438;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_1437162e0;        // TESResponse -> camera location alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraLocationAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613220
void TESResponse::SetCameraLocationAlias(uint32_t aID)
{
    DAT_1459db438.LockForWrite();
    if (aID == (uint32_t)-1)
        DAT_1437162e0.Remove(this);
    else
        DAT_1437162e0.SetAt(this, aID);
    DAT_1459db438.UnlockWrite();
}
}   // namespace f4m_140613220

// @f4 0x140613440
// TESResponse::SetStopOnSceneEnd   tesresponse.cpp:252
namespace f4m_140613450 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, bool, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, bool,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db428;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_143716280;        // TESResponse -> stop on scene end flag

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetStopOnSceneEnd(bool abFlag);
};

// src: PC_PDB_2019 0x140613450
void TESResponse::SetStopOnSceneEnd(bool abFlag)
{
    DAT_1459db428.LockForWrite();
    if (!abFlag)
        DAT_143716280.Remove(this);
    else
        DAT_143716280.SetAt(this, abFlag);
    DAT_1459db428.UnlockWrite();
}
}   // namespace f4m_140613450

// @f4 0x1406135c0
// TESResponse::GetAudioFullPath   tesresponse.cpp:157
namespace f4m_1406135d0 {
class TESForm_1406135d0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual const char* GetFormEditorID();   // 0x1d0
};

struct TopicInfo_1406135d0
{
    uint32_t FormID() const { return original ? original->formID : formID; }

    char pad00[0x14];
    uint32_t formID;                    // 0x14
    char pad18[0x30 - 0x18];
    TopicInfo_1406135d0* original;      // 0x30
};

struct TESFile_1406135d0
{
    char pad00[0x70];
    char filename[0x104];               // 0x70
};

struct FileArray_1406135d0
{
    TESFile_1406135d0** data;           // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

struct TESDataHandler_1406135d0
{
    TESFile_1406135d0* GetFile(uint32_t formID) const
    {
        uint32_t index = formID >> 24;
        if (index == 0xfe)
        {
            uint32_t lightIndex = (formID >> 12) & 0xfff;
            if (lightIndex < smallFiles.size)
                return smallFiles.data[lightIndex];
        }
        else if (index < files.size)
            return files.data[index];
        return 0;
    }

    char pad00[0xfc0];
    FileArray_1406135d0 files;          // 0xfc0
    FileArray_1406135d0 smallFiles;     // 0xfd8
};

extern TESDataHandler_1406135d0* DAT_1458cf080;
extern const char* DAT_1437161c0;
extern const char DAT_142cbcd68[];   // "Data\Sound\Voice"

void TESResponse_GetAudioFilename(const void* owner, char* fileName, void* speaker, TopicInfo_1406135d0* info, bool full);
bool BuildVoiceFilePath(const void* owner, char* path, const char* root, const char* plugin, const char* voiceType, const char* fileName, const char* extension);

// Builds the voice file path of a topic info line for a voice type.
bool TESResponse_GetAudioFullPath(const void* owner, char* path, TESForm_1406135d0* voiceType, void* speaker, TopicInfo_1406135d0* info)
{
    char fileName[260];
    TESResponse_GetAudioFilename(owner, fileName, speaker, info, false);
    if (voiceType)
    {
        uint32_t formID = info->FormID();
        TESDataHandler_1406135d0* dataHandler = DAT_1458cf080;
        TESFile_1406135d0* file = dataHandler->GetFile(formID);
        if (file)
        {
            const char* voiceName = voiceType->GetFormEditorID();
            if (voiceName)
            {
                const char* plugin = file->filename;
                if (plugin && BuildVoiceFilePath(owner, path, "Data\\Sound\\Voice", plugin, voiceName, fileName, DAT_1437161c0))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1406135d0

// @f4 0x1406136e0
// TESResponse::KillSDM   tesresponse.cpp:702
namespace f4m_1406136f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.destroy();
      next = 0;
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
  }
};
struct DialogueResponse;
struct TESForm;
struct TESIdleForm;
struct BGSSoundDescriptorForm;
void BSTScatterTableKernel_NoOpFunctor(DialogueResponse *&, TESForm *&);
struct ResponseForm {
  DialogueResponse *key;
  TESForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_2(DialogueResponse *&, bool &);
struct ResponseFlag {
  DialogueResponse *key;
  bool value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_2(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_3(DialogueResponse *&, TESIdleForm *&);
struct ResponseIdle {
  DialogueResponse *key;
  TESIdleForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_3(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_4(DialogueResponse *&, BGSSoundDescriptorForm *&);
struct ResponseSound {
  DialogueResponse *key;
  BGSSoundDescriptorForm *value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_4(key, value); }
};
void BSTScatterTableKernel_NoOpFunctor_5(DialogueResponse *&, int &);
struct ResponseAlias {
  DialogueResponse *key;
  int value;
  void destroy() { BSTScatterTableKernel_NoOpFunctor_5(key, value); }
};
extern ScatterTable<ResponseForm> DAT_143716250;
extern ScatterTable<ResponseFlag> DAT_143716280;
extern ScatterTable<ResponseIdle> DAT_143716310;
extern ScatterTable<ResponseIdle> DAT_143716340;
extern ScatterTable<ResponseSound> DAT_143716370;
extern ScatterTable<ResponseAlias> DAT_1437162b0;
extern ScatterTable<ResponseAlias> DAT_1437162e0;

void TESResponse_KillSDM() {
  if (DAT_143716250.entries) {
    DAT_143716250.destroyEntries();
    DAT_143716250.releaseStorage();
  } else {
    DAT_143716250.capacity = 0;
  }
  DAT_143716250.resetFreeSlots();
  if (DAT_143716280.entries) {
    DAT_143716280.destroyEntries();
    DAT_143716280.releaseStorage();
  } else {
    DAT_143716280.capacity = 0;
  }
  DAT_143716280.resetFreeSlots();
  if (DAT_143716310.entries) {
    DAT_143716310.destroyEntries();
    DAT_143716310.releaseStorage();
  } else {
    DAT_143716310.capacity = 0;
  }
  DAT_143716310.resetFreeSlots();
  if (DAT_143716340.entries) {
    DAT_143716340.destroyEntries();
    DAT_143716340.releaseStorage();
  } else {
    DAT_143716340.capacity = 0;
  }
  DAT_143716340.resetFreeSlots();
  if (DAT_143716370.entries) {
    DAT_143716370.destroyEntries();
    DAT_143716370.releaseStorage();
  } else {
    DAT_143716370.capacity = 0;
  }
  DAT_143716370.resetFreeSlots();
  if (DAT_1437162b0.entries) {
    DAT_1437162b0.destroyEntries();
    DAT_1437162b0.releaseStorage();
  } else {
    DAT_1437162b0.capacity = 0;
  }
  DAT_1437162b0.resetFreeSlots();
  if (DAT_1437162e0.entries) {
    DAT_1437162e0.destroyEntries();
    DAT_1437162e0.releaseStorage();
  } else {
    DAT_1437162e0.capacity = 0;
  }
  DAT_1437162e0.resetFreeSlots();
}
}   // namespace f4m_1406136f0

// @f4 0x140613ac0
// TESResponse::TestAudioFullPath   tesresponse.cpp:129
namespace f4m_140613ad0 {
// src: reasoned name: its only caller passes "Data\Sound\Voice", a plugin name, a voice type folder and a
// file name; this joins them as root\plugin\voicetype\file.extension into a MAX_PATH buffer.
bool BuildVoiceFilePath(const void* owner, char* path, const char* root, const char* pluginName,
                        const char* voiceType, const char* fileName, const char* extension)
{
    (void)owner;
    path[0] = '\0';
    strcat_s(path, 260, root);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, pluginName);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, voiceType);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, fileName);
    strcat_s(path, 260, ".");
    strcat_s(path, 260, extension);
    return true;
}
}   // namespace f4m_140613ad0

// @f4 0x140613ba0
// `anonymous namespace'::ResponseWarn   tesresponse.cpp:590
namespace f4m_140613bb0 {
extern const char DAT_142c4bb83[];
extern const char DAT_142cbcdb0[];  // "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)"
extern const char DAT_142cbcde8[];  // "TopicInfo %08X \"%s\" in UNKNOWN quest or topic"
extern unsigned char DAT_1436cb140[];  // TESForm RTTI descriptor
extern unsigned char DAT_1436d1440[];  // TESTopicInfo RTTI descriptor
extern unsigned char DAT_1438cc980[];  // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;     // MemoryManager init fence

// __RTDynamicCast  // src: PDB 1.10.155
extern void* RTDynamicCast(void* object, int baseOffset, void* fromType, void* toType, int flags);
// TESTopicInfo::GetInfoDisplayText  // src: PDB 1.10.155
extern void TESTopicInfo_GetInfoDisplayText(void* topicInfo, void* outText, bool fullText);
// BSsprintf  // src: PDB 1.10.155
extern int BSsprintf_f(char* buffer, unsigned __int64 size, const char* format, ...);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* buffer, void* memory, bool align);

struct TESForm {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;  // 0x14
};

struct TESTopic {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;       // 0x14
    unsigned char gap1[0x28];
    void* pOwnerQuest;          // 0x40
};

struct TESTopicInfo {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;       // 0x14
    unsigned char gap1[8];
    void* pParentTopic;         // 0x20
};

struct BSString {
    char* pString;      // 0x00
    unsigned int uiLen; // 0x08
};

struct TESFormVtable {
    unsigned char gap[0x1d0];
    const char* (*getEditorID)(TESForm*);
};

inline const char* GetEditorID(TESForm* form)
{
    return ((TESFormVtable*)form->vtbl)->getEditorID(form);
}

// `anonymous namespace'::ResponseWarn  // src: PC_PDB_2019 0x140613bb0
void ResponseWarn_f(const char* apTypeText, TESForm* apOwner, unsigned int auiID)
{
    char formstring[272];

    TESTopicInfo* pInfo = (TESTopicInfo*)RTDynamicCast(apOwner, 0, DAT_1436cb140, DAT_1436d1440, 0);
    TESTopic* pParentTopic = (TESTopic*)pInfo->pParentTopic;
    TESForm* pOwnerQuest = (TESForm*)pParentTopic->pOwnerQuest;

    BSString infotext;
    infotext.pString = nullptr;
    infotext.uiLen = 0;
    TESTopicInfo_GetInfoDisplayText(pInfo, &infotext, true);

    const char* pString = DAT_142c4bb83;
    if (pOwnerQuest != nullptr)
    {
        unsigned int questFormID = pOwnerQuest->iFormID;
        unsigned int topicFormID = pParentTopic->iFormID;
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        unsigned int iFormID = pInfo->iFormID;
        const char* topicEditorID = GetEditorID((TESForm*)pParentTopic);
        const char* questEditorID = GetEditorID(pOwnerQuest);
        BSsprintf_f(formstring, 0x104, DAT_142cbcdb0, iFormID, pString, questEditorID,
                      questFormID, topicEditorID, topicFormID);
    }
    else
    {
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        BSsprintf_f(formstring, 0x104, DAT_142cbcde8, pInfo->iFormID, pString);
    }

    char* allocated = infotext.pString;
    if (allocated != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, allocated, false);
    }
}
}   // namespace f4m_140613bb0

// @f4 0x140613d30
// <lambda_770fd4911dedfa1f5585749b9cb4c00e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140613d40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_770fd491_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140613d40

// @f4 0x140613db0
// <lambda_bd474d9ab2ce120e08478bdd99eb9547>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140613dc0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bd474d9a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140613dc0

// @f4 0x140613e40
// <lambda_625c27b19f21d8ee086b7500dce0c20a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140613e50 {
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

bool lambda_625c27b1_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140613e50

// @f4 0x140613e90
// <lambda_625c27b19f21d8ee086b7500dce0c20a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140613ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_625c27b1(ManagedObject* const& object)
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
}   // namespace f4m_140613ea0

// @f4 0x140613f10
// <lambda_f587d7cd49ff4bfd1051573ae3dc9568>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140613f20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f587d7cd_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140613f20

// @f4 0x140613f30
// <lambda_f587d7cd49ff4bfd1051573ae3dc9568>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140613f40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f587d7cd(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140613f40

// @f4 0x140614ae0
// BSTScatterTableKernel<BSTScatterTableTraits<TESResponse const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_140614af0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140614af0

// @f4 0x140614c50
// BSTScatterTableKernel<BSTScatterTableTraits<TESResponse const *,BGSCameraPath *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:438
namespace f4m_140614c60 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140614c60

// @f4 0x140614dc0
// BSTScatterTableKernel<BSTScatterTableTraits<TESResponse const *,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_140614dd0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140614dd0

// @f4 0x140614f30
// BSTScatterTableKernel<BSTScatterTableTraits<TESResponse const *,TESIdleForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:438
namespace f4m_140614f40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_4(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140614f40

// @f4 0x1406150a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESResponse const *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_1406150b0 {

struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1406150b0

// @f4 0x140615210
// BSTScatterTableBase<BSTScatterTableTraits<TESResponse const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_140615220 {
struct MapEntry
{
    uint64_t key;
    uint32_t value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocatorState;
    MapEntry* entries;

    bool BSTScatterTableBase_SetAtImpl(const uint64_t& key, const uint32_t& value, bool* inserted);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap* map, MapEntry* entries, uint32_t hash,
                  const uint64_t& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash(HashMap* map);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

bool HashMap::BSTScatterTableBase_SetAtImpl(const uint64_t& key, const uint32_t& value, bool* inserted)
{
    uint32_t hash = HashKey(key);
    bool complete = BSTScatterTableKernel_SetAt(this, entries, hash, key, value, inserted);
    while (!complete)
    {
        BSTScatterTableBase_Rehash(this);
        complete = BSTScatterTableKernel_SetAt(this, entries, hash, key, value, inserted);
    }
    return complete;
}
}   // namespace f4m_140615220

// @f4 0x1406152a0
// BSTScatterTableBase<BSTScatterTableTraits<TESResponse const *,BGSCameraPath *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_1406152b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1406152b0

// @f4 0x140615330
// BSTScatterTableBase<BSTScatterTableTraits<TESResponse const *,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_140615340 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140615340

// @f4 0x1406153c0
// BSTScatterTableBase<BSTScatterTableTraits<TESResponse const *,TESIdleForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1058
namespace f4m_1406153d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_1406153d0

// @f4 0x140615450
// BSTScatterTableBase<BSTScatterTableTraits<TESResponse const *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESResponse const *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_140615460 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_140615460

// @f4 0x140615a40
// BGSLocalizedStringIL::BGSLocalizedStringIL   bgslocalizedstring.h:163
namespace f4m_140615a50 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(void*, const char*);
void* BSFixedString_QString(void*);
void BSFixedStringCS_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void* BGSLocalizedStringIL_ctor(void* object)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    BSFixedStringCS_ctor(object, BSFixedString_QString(DAT_1458d4170));
    return object;
}
}   // namespace f4m_140615a50

// @f4 0x1429d7f20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d7f30 {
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
}   // namespace f4m_1429d7f30

// @f4 0x1429d7f50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d7f60 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d7f60

// @f4 0x1429d7f60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d7f70 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d7f70

// @f4 0x1429d7f70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d7f80 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d7f80

// @f4 0x1429d7f80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d7f90 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d7f90

// @f4 0x1429d81d0
// `anonymous namespace'::`dynamic initializer for 'AllCamLocMap''   tesresponse.cpp:69
namespace f4m_1429d81e0 {
extern uint8_t destroy_AllCamLocMap;
void* atexit_f(void*);

void* init_AllCamLocMap(void) {
    return atexit_f(&destroy_AllCamLocMap);
}
}   // namespace f4m_1429d81e0

// @f4 0x1429d81e0
// `anonymous namespace'::`dynamic initializer for 'AllCamTargetMap''   tesresponse.cpp:67
namespace f4m_1429d81f0 {
extern uint8_t destroy_AllCamTargetMap;
void* atexit_f(void*);

void* init_AllCamTargetMap(void) {
    return atexit_f(&destroy_AllCamTargetMap);
}
}   // namespace f4m_1429d81f0

// @f4 0x1429d81f0
// `anonymous namespace'::`dynamic initializer for 'AllCameraPathMap''   tesresponse.cpp:61
namespace f4m_1429d8200 {
extern uint8_t destroy_AllCameraPathMap;
void* atexit_f(void*);

void* init_AllCameraPathMap(void) {
    return atexit_f(&destroy_AllCameraPathMap);
}
}   // namespace f4m_1429d8200

// @f4 0x1429d8200
// `anonymous namespace'::`dynamic initializer for 'AllListenIdleMap''   tesresponse.cpp:74
namespace f4m_1429d8210 {
extern uint8_t destroy_AllListenIdleMap;
void* atexit_f(void*);

void* init_AllListenIdleMap(void) {
    return atexit_f(&destroy_AllListenIdleMap);
}
}   // namespace f4m_1429d8210

// @f4 0x1429d8210
// `anonymous namespace'::`dynamic initializer for 'AllSpeakIdleMap''   tesresponse.cpp:72
namespace f4m_1429d8220 {
extern uint8_t destroy_AllSpeakIdleMap;
void* atexit_f(void*);

void* init_AllSpeakIdleMap(void) {
    return atexit_f(&destroy_AllSpeakIdleMap);
}
}   // namespace f4m_1429d8220

// @f4 0x1429d8220
// `anonymous namespace'::`dynamic initializer for 'AllStopOnSceneEndMap''   tesresponse.cpp:64
namespace f4m_1429d8230 {
extern uint8_t destroy_AllStopOnSceneEndMap;
void* atexit_f(void*);

void* init_AllStopOnSceneEndMap(void) {
    return atexit_f(&destroy_AllStopOnSceneEndMap);
}
}   // namespace f4m_1429d8230

// @f4 0x1429d8230
// `anonymous namespace'::`dynamic initializer for 'AllVoiceSoundMap''   tesresponse.cpp:77
namespace f4m_1429d8240 {
extern uint8_t destroy_AllVoiceSoundMap;
void* atexit_f(void*);

void* init_AllVoiceSoundMap(void) {
    return atexit_f(&destroy_AllVoiceSoundMap);
}
}   // namespace f4m_1429d8240

// @f4 0x1429d8240
// `anonymous namespace'::`dynamic initializer for 'CamLocMapLock''   tesresponse.cpp:70
namespace f4m_1429d8250 {
extern uint8_t DAT_1459db438;
void* BSReadWriteLock_ctor(void*);

void* init_CamLocMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db438);
}
}   // namespace f4m_1429d8250

// @f4 0x1429d8250
// `anonymous namespace'::`dynamic initializer for 'CamTargetMapLock''   tesresponse.cpp:68
namespace f4m_1429d8260 {
extern uint8_t DAT_1459db430;
void* BSReadWriteLock_ctor(void*);

void* init_CamTargetMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db430);
}
}   // namespace f4m_1429d8260

// @f4 0x1429d8260
// `anonymous namespace'::`dynamic initializer for 'CameraPathMapLock''   tesresponse.cpp:62
namespace f4m_1429d8270 {
extern uint8_t DAT_1459db420;
void* BSReadWriteLock_ctor(void*);

void* init_CameraPathMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db420);
}
}   // namespace f4m_1429d8270

// @f4 0x1429d82b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d82c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d82c0

// @f4 0x1429d82c0
// `anonymous namespace'::`dynamic initializer for 'ListenIdleMapLock''   tesresponse.cpp:75
namespace f4m_1429d82d0 {
extern uint8_t DAT_1459db448;
void* BSReadWriteLock_ctor(void*);

void* init_ListenIdleMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db448);
}
}   // namespace f4m_1429d82d0

// @f4 0x1429d82d0
// `anonymous namespace'::`dynamic initializer for 'SpeakIdleMapLock''   tesresponse.cpp:73
namespace f4m_1429d82e0 {
extern uint8_t DAT_1459db440;
void* BSReadWriteLock_ctor(void*);

void* init_SpeakIdleMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db440);
}
}   // namespace f4m_1429d82e0

// @f4 0x1429d82e0
// `anonymous namespace'::`dynamic initializer for 'StopOnSceneEndMapLock''   tesresponse.cpp:65
namespace f4m_1429d82f0 {
extern uint8_t DAT_1459db428;
void* BSReadWriteLock_ctor(void*);

void* init_StopOnSceneEndMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db428);
}
}   // namespace f4m_1429d82f0

// @f4 0x1429d82f0
// `anonymous namespace'::`dynamic initializer for 'VoiceSoundMapLock''   tesresponse.cpp:78
namespace f4m_1429d8300 {
extern uint8_t DAT_1459db450;
void* BSReadWriteLock_ctor(void*);

void* init_VoiceSoundMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db450);
}
}   // namespace f4m_1429d8300

// @f4 0x1429d8300
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d8310 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d8310

// @f4 0x1429d8320
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d8330 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d8330

// @f4 0x1429d8340
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d8350 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d8350

// @f4 0x1429d8360
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d8370 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d8370

// @f4 0x1429d8380
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d8390 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db474;
extern float DAT_1459db478;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db474 = fBS2HkScaleSC_f;
	DAT_1459db478 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d8390

// @f4 0x1429d83b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d83c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db464;
extern float DAT_1459db468;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db464 = fHk2BSScaleSC;
	DAT_1459db468 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d83c0

// @f4 0x142b6f6d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6f6e0 {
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
void DestroyNiPtrArray_142b6f6e0() {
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
}   // namespace f4m_142b6f6e0

// @f4 0x142b6f730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6f740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6f740

// @f4 0x142b6f740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6f750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6f750

// @f4 0x142b6f750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6f760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6f760

// @f4 0x142b6f8e0
// `anonymous namespace'::`dynamic atexit destructor for 'AllCamLocMap''
namespace f4m_142b6f8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437162e0;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllCamLocMap_2() { BSTScatterTableBase_dtor(&DAT_1437162e0); }
}   // namespace f4m_142b6f8f0

// @f4 0x142b6f8f0
// `anonymous namespace'::`dynamic atexit destructor for 'AllCamTargetMap''
namespace f4m_142b6f900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437162b0;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllCamTargetMap_2() { BSTScatterTableBase_dtor(&DAT_1437162b0); }
}   // namespace f4m_142b6f900

// @f4 0x142b6f900
// `anonymous namespace'::`dynamic atexit destructor for 'AllCameraPathMap''
namespace f4m_142b6f910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716250;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_AllCameraPathMap_2() { BSTScatterTableBase_dtor_2(&DAT_143716250); }
}   // namespace f4m_142b6f910

// @f4 0x142b6f910
// `anonymous namespace'::`dynamic atexit destructor for 'AllListenIdleMap''
namespace f4m_142b6f920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716340;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AllListenIdleMap_2() { BSTScatterTableBase_dtor_4(&DAT_143716340); }
}   // namespace f4m_142b6f920

// @f4 0x142b6f920
// `anonymous namespace'::`dynamic atexit destructor for 'AllSpeakIdleMap''
namespace f4m_142b6f930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716310;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AllSpeakIdleMap_2() { BSTScatterTableBase_dtor_4(&DAT_143716310); }
}   // namespace f4m_142b6f930

// @f4 0x142b6f930
// `anonymous namespace'::`dynamic atexit destructor for 'AllStopOnSceneEndMap''
namespace f4m_142b6f940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716280;
void BSTScatterTableBase_dtor_5(void *object);

void destroy_AllStopOnSceneEndMap_2() { BSTScatterTableBase_dtor_5(&DAT_143716280); }
}   // namespace f4m_142b6f940

// @f4 0x142b6f940
// `anonymous namespace'::`dynamic atexit destructor for 'AllVoiceSoundMap''
namespace f4m_142b6f950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716370;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_AllVoiceSoundMap_2() { BSTScatterTableBase_dtor_3(&DAT_143716370); }
}   // namespace f4m_142b6f950
