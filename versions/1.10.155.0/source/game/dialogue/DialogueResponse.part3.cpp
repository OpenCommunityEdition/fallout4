#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>

// @f4 0x140ca1e70
// DialogueResponse::SaveGame   dialogueresponse.cpp:93
namespace f4m_140ca1e80 {
// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1e80
void DialogueResponse::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveString(cText.QString(), 0);
    apSaveGameBuffer->SaveString(strVoice.QString(), 0);
    apSaveGameBuffer->Write(bUseEmotion);
    apSaveGameBuffer->SaveFormID(pSpeakerIdle, 0);
    apSaveGameBuffer->SaveFormID(pListenIdle, 0);
    apSaveGameBuffer->SaveFormID(pVoiceSound, 0);
    apSaveGameBuffer->Write(bSoundLip);
    apSaveGameBuffer->Write(uiPercent);
    apSaveGameBuffer->SaveFormID(pAnimFaceArchType, 0);
    apSaveGameBuffer->Write(bEndonSceneEnd);
}
}   // namespace f4m_140ca1e80

// @f4 0x140ca1fb0
// DialogueResponse::LoadGame   dialogueresponse.cpp:111
namespace f4m_140ca1fc0 {
// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    char* LoadStringA(char* apString);
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: symbol map (AssignStringHandle)
void** AssignStringHandle(void** apHandle, const char* apString);

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pString, apString);
        return *this;
    }

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1fc0
void DialogueResponse::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    char pstring[1000];
    apLoadGameBuffer->LoadStringA(pstring);
    cText = pstring;
    apLoadGameBuffer->LoadStringA(pstring);
    strVoice = pstring;
    apLoadGameBuffer->LoadDataEndian(&bUseEmotion, sizeof(bool), sizeof(bool));
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pListenIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pVoiceSound = dynamic_cast<BGSSoundDescriptorForm*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bSoundLip, sizeof(bool), sizeof(bool));
    apLoadGameBuffer->LoadDataEndian(&uiPercent, sizeof(uint16_t), sizeof(uint16_t));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pAnimFaceArchType = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndonSceneEnd, sizeof(bool), sizeof(bool));
}
}   // namespace f4m_140ca1fc0

// @f4 0x142a9a880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9a890 {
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
}   // namespace f4m_142a9a890

// @f4 0x142a9a8b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9a8c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9a8c0

// @f4 0x142bd7200
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7210 {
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
void DestroyNiPtrArray_142bd7210() {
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
}   // namespace f4m_142bd7210
