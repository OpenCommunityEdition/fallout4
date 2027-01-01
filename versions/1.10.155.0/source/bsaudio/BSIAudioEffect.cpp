#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aeb9a0
// BSIAudioEffectChain::~BSIAudioEffectChain   bsiaudioeffect.cpp:15
namespace f4m_141aeb9b0 {
// src: RTTI
class BSIAudioEffectChain
{
public:
    BSIAudioEffectChain() {}
    virtual ~BSIAudioEffectChain();

    void BSIAudioEffectChain_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIAudioEffectChain::BSIAudioEffectChain_dtor()
{
    this->BSIAudioEffectChain::BSIAudioEffectChain();
}
}   // namespace f4m_141aeb9b0

// @f4 0x141aeb9c0
// BSAudioEffects::ForEachEffectTypeImpl   bsiaudioeffect.cpp:50
namespace f4m_141aeb9d0 {
struct Element
{
    void* unknown000;
    uint32_t unknown008;
};

class Visitor
{
public:
    virtual uint32_t unknown000(void* source, uint32_t value);
};

extern uint32_t DAT_145b0d5a0;
extern Element** DAT_145b0d590;

void BSAudioEffects_ForEachEffectTypeImpl(Visitor* object)
{
    uint32_t count = DAT_145b0d5a0;
    Element** data = DAT_145b0d590;
    Element** begin = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (Element** iterator = begin; iterator != end; ++iterator)
    {
        Element* element = *iterator;
        uint32_t result = object->unknown000(element->unknown000, element->unknown008);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141aeb9d0

// @f4 0x141aeba60
// BSAudioEffects::BSOverdriveParams::GetKeyS   bsiaudioeffect.cpp:69
namespace f4m_141aeba70 {
extern unsigned int DAT_145b0d60c;
extern unsigned int uiid;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSOverdrive", cached in a function-local static)
unsigned int GetTypeCRC_BSOverdrive()
{
    if (!(DAT_145b0d60c & 1))
    {
        DAT_145b0d60c |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "BSOverdrive", 0, 0);
        uiid = crc;
    }
    return uiid;
}
}   // namespace f4m_141aeba70

// @f4 0x141aebab0
// BSAudioEffects::BSOverdriveParams::GetKey   bsiaudioeffect.cpp:69
namespace f4m_141aebac0 {
extern unsigned int DAT_145b0d60c;
extern unsigned int uiid;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSOverdrive type object's CRC getter (it does not use the object).
struct BSOverdrive_141aebac0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSOverdrive", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int BSOverdrive_141aebac0::GetTypeCRC() const
{
    if (!(DAT_145b0d60c & 1))
    {
        DAT_145b0d60c |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "BSOverdrive", 0, 0);
        uiid = crc;
    }
    return uiid;
}
}   // namespace f4m_141aebac0

// @f4 0x141aebb00
// BSAudioEffects::BSOverdriveParams::GetNameS   bsiaudioeffect.cpp:69
namespace f4m_141aebb10 {
extern char BSAudioEffects_sBSOverdriveParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSOverdriveParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSOverdriveParams_GetNameS() const
{
    return &BSAudioEffects_sBSOverdriveParamsNameC;
}
}   // namespace f4m_141aebb10

// @f4 0x141aebb10
// BSAudioEffects::BSOverdriveParams::GetName   bsiaudioeffect.cpp:69
namespace f4m_141aebb20 {
extern char BSAudioEffects_sBSOverdriveParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSOverdriveParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSOverdriveParams_GetName() const
{
    return &BSAudioEffects_sBSOverdriveParamsNameC;
}
}   // namespace f4m_141aebb20

// @f4 0x141aebb20
// BSAudioEffects::BSOverdriveParams::Clone   bsiaudioeffect.cpp:76
namespace f4m_141aebb30 {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0,
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (IBSTCreator: makes one object of its class)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTFactoryManager: the creators by class id, in a hash map; capacity at 0x0c, the end-of-chain entry at
// 0x18, the entries at 0xe0)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> >
{
public:
    struct Entry
    {
        Key kKey;
        const Creator* pValue;
        Entry* pNext;
    };

    // Copies the key's creator to arCreator; whether the key is registered.
    bool GetAt(const Key& arKey, const Creator*& arCreator) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arCreator = pEntry->pValue;
        return bFound;
    }

    // The entry of the key, or null.
    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // A new object of the class with the id, or null.
    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0xc0];
    Entry* pEntries;           // 0xe0
};

// src: PC_PDB_2019 (BSIAudioEffectParameters)
class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual BSIAudioEffectParameters* Clone() const = 0;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> AudioEffectFactory;

extern unsigned int DAT_145b0d60c;   // first-use guard of the class id
extern unsigned int uiid;   // the class id

namespace BSAudioEffects
{
    // src: PC_PDB_2019 (BSOverdriveParams, 24 bytes)
    class BSOverdriveParams : public BSIAudioEffectParameters
    {
    public:
        virtual BSIAudioEffectParameters* Clone() const;

        // The id the factory knows this class by: the CRC of its name.
        static unsigned int GetClassID()
        {
            if (!(DAT_145b0d60c & 1))
            {
                DAT_145b0d60c |= 1;
                unsigned int uiCRC;
                BSCRC32::GenerateCRC(uiCRC, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
                uiid = uiCRC;
            }
            return uiid;
        }

        float fInGain;       // 0x08
        float fOutGain;      // 0x0c
        float fLowThresh;    // 0x10
        float fHighThresh;   // 0x14
    };

    // A new set of the same parameters, made by the factory.
    // src: PC_PDB_2019 0x141aebb30
    BSIAudioEffectParameters* BSOverdriveParams::Clone() const
    {
        const unsigned int uiClassID = GetClassID();
        BSIAudioEffectParameters* pNew = 0;
        const AudioEffectFactory::Entry* pEntry = AudioEffectFactory::QInstance().Find(uiClassID);
        if (pEntry && pEntry->pValue)
            pNew = pEntry->pValue->Create();
        BSOverdriveParams* pClone = static_cast<BSOverdriveParams*>(pNew);
        pClone->fInGain = fInGain;
        pClone->fOutGain = fOutGain;
        pClone->fLowThresh = fLowThresh;
        pClone->fHighThresh = fHighThresh;
        return pClone;
    }
}
}   // namespace f4m_141aebb30

// @f4 0x141aebcb0
// BSAudioEffects::BSOverdriveParams::QSerializationSize   bsiaudioeffect.cpp:101
namespace f4m_141aebcc0 {
struct BSIntrusiveRefCounted
{
	BSIntrusiveRefCounted() : refCount(0) {}
	uint32_t refCount;     // 0x08
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	BSStorage() : info(0) {}
	virtual void v0();

	void* info;         // 0x10
};

class BSCounterStorage : public BSStorage
{
public:
	BSCounterStorage() : flag(0), b(0), c(0) {}
	virtual void v0();

	uint8_t flag;       // 0x18
	uint64_t b;         // 0x20
	uint64_t c;         // 0x28
};

class Target_141aebcc0
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void Run(BSCounterStorage* storage);
};

uint64_t BSCounterStorage_GetPosition(BSCounterStorage* storage) throw();
void BSStorage_dtor(BSCounterStorage* storage) throw();

uint32_t BSAudioEffects_BSOverdriveParams_QSerializationSize(Target_141aebcc0* self)
{
	BSCounterStorage storage;
	self->Run(&storage);
	uint64_t result = BSCounterStorage_GetPosition(&storage);
	BSStorage_dtor(&storage);
	return (uint32_t)result;
}
}   // namespace f4m_141aebcc0

// @f4 0x141aebd10
// BSAudioEffects::BSOverdriveParams::Serialize   bsiaudioeffect.cpp:111
namespace f4m_141aebd20 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct OverdriveParams {
    void* methods;
    float gain, mix, output, drive;
};

bool BSAudioEffects_BSOverdriveParams_Serialize(const OverdriveParams* effect, BinaryOutput* stream) {
    {
        unsigned version = 1;
        if (stream->put(version)) goto failed;
    }
    {
        float gain = effect->gain;
        if (stream->put(gain)) goto failed;
    }
    {
        float mix = effect->mix;
        if (stream->put(mix)) goto failed;
    }
    {
        float drive = effect->drive;
        if (stream->put(drive)) goto failed;
    }
    {
        float output = effect->output;
        if (stream->put(output)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace f4m_141aebd20

// @f4 0x141aebf30
// BSAudioEffects::BSOverdriveParams::Deserialize   bsiaudioeffect.cpp:124
namespace f4m_141aebf40 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;

    template <class T> BSStorageDefs::ErrorCode Read(T& value) const
    {
        T stored;
        const BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess) {
            value = stored;
        }
        return result;
    }
};

namespace BSAudioEffects
{
    class BSOverdriveParams
    {
    public:
        virtual bool Deserialize(const BSStorage& aStorage);

    private:
        float inputGain;
        float drive;
        float outputGain;
        float mix;
    };

    // src: PC_PDB_2019 0x141aebf40
    bool BSOverdriveParams::Deserialize(const BSStorage& aStorage)
    {
        unsigned int version = 0;
        bool readVersion = aStorage.Read(version) == BSStorageDefs::kSuccess;
        if (readVersion) {
            switch (version) {
            case 1:
                readVersion = aStorage.Read(inputGain) == BSStorageDefs::kSuccess &&
                    aStorage.Read(drive) == BSStorageDefs::kSuccess &&
                    aStorage.Read(mix) == BSStorageDefs::kSuccess &&
                    aStorage.Read(outputGain) == BSStorageDefs::kSuccess &&
                    aStorage.GetPosition() == aStorage.GetSize();
                break;
            default:
                readVersion = false;
                break;
            }
        }
        return readVersion;
    }
}
}   // namespace f4m_141aebf40

// @f4 0x141aec090
// BSAudioEffects::BSStateVariableFilterParams::CalculateMaxCenterFreq   bsiaudioeffect.cpp:172
namespace f4m_141aec0a0 {
float asinf(float, float, float);

float BSAudioEffects_BSStateVariableFilterParams_CalculateMaxCenterFreq(float arg1, float arg2)
{
    const float value41 = 2.0f;
    const float value201 = 1.0f;
    const float callResult391 = asinf((value201 - (value201 / (arg2 * value41))), (arg2 * value41), (value201 / (arg2 * value41)));
    const float value441 = 0.318309873f;
    return (callResult391 * (arg1 * value441));
}
}   // namespace f4m_141aec0a0

// @f4 0x141aec0e0
// BSAudioEffects::BSStateVariableFilterParams::GetKeyS   bsiaudioeffect.cpp:154
namespace f4m_141aec0f0 {
extern unsigned int DAT_145b0d614;
extern unsigned int uiid_2;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static)
unsigned int GetTypeCRC_BSStateVariableFilter()
{
    if (!(DAT_145b0d614 & 1))
    {
        DAT_145b0d614 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "BSStateVariableFilter", 0, 0);
        uiid_2 = crc;
    }
    return uiid_2;
}
}   // namespace f4m_141aec0f0

// @f4 0x141aec130
// BSAudioEffects::BSStateVariableFilterParams::GetKey   bsiaudioeffect.cpp:154
namespace f4m_141aec140 {
extern unsigned int DAT_145b0d614;
extern unsigned int uiid_2;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSStateVariableFilter type object's CRC getter (it does not use the object).
struct BSStateVariableFilter_141aec140 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int BSStateVariableFilter_141aec140::GetTypeCRC() const
{
    if (!(DAT_145b0d614 & 1))
    {
        DAT_145b0d614 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "BSStateVariableFilter", 0, 0);
        uiid_2 = crc;
    }
    return uiid_2;
}
}   // namespace f4m_141aec140

// @f4 0x141aec180
// BSAudioEffects::BSStateVariableFilterParams::GetNameS   bsiaudioeffect.cpp:154
namespace f4m_141aec190 {
extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSStateVariableFilterParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSStateVariableFilterParams_GetNameS() const
{
    return &BSAudioEffects_sBSStateVariableFilterParamsNameC;
}
}   // namespace f4m_141aec190

// @f4 0x141aec190
// BSAudioEffects::BSStateVariableFilterParams::GetName   bsiaudioeffect.cpp:154
namespace f4m_141aec1a0 {
extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSStateVariableFilterParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSStateVariableFilterParams_GetName() const
{
    return &BSAudioEffects_sBSStateVariableFilterParamsNameC;
}
}   // namespace f4m_141aec1a0

// @f4 0x141aec1a0
// BSAudioEffects::BSStateVariableFilterParams::Clone   bsiaudioeffect.cpp:181
namespace f4m_141aec1b0 {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kNone = 0
    };

    unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiInitialCRC);
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiInitialCRC);
}

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual BSIAudioEffectParameters* Clone() const = 0;
};

struct IBSTCreator_AudioParams
{
    virtual ~IBSTCreator_AudioParams();
    virtual BSIAudioEffectParameters* Create() const = 0;
};

struct FactoryEntry
{
    uint32_t key;
    IBSTCreator_AudioParams* value;
    FactoryEntry* pNext;
};

struct FactoryManager
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const FactoryEntry* pSentinel;
    uint8_t pad20[0xc0];
    FactoryEntry* pEntries;
};

FactoryManager& BSTSingletonImplicit_QInstance();

extern uint32_t uiid_2;
extern uint32_t DAT_145b0d614;

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual BSIAudioEffectParameters* Clone() const;

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

inline uint32_t GetFilterTypeCRC()
{
    if ((DAT_145b0d614 & 1) == 0)
    {
        DAT_145b0d614 |= 1;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, "BSStateVariableFilter", BSCRC32::kNone, 0);
        uiid_2 = crc;
    }
    return uiid_2;
}

inline uint32_t CalcHash(uint32_t auiKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

inline const FactoryEntry* FindEntryInChain(const FactoryEntry* pEntry, uint32_t uiKey, const FactoryEntry* pSentinel)
{
    const FactoryEntry* pFound = 0;
    do
    {
        if (pEntry->key == uiKey)
        {
            pFound = pEntry;
            break;
        }
        pEntry = pEntry->pNext;
    } while (pEntry && pEntry != pSentinel);
    return pFound;
}

// src: PC_PDB_2019 0x141aec1b0
BSIAudioEffectParameters* BSAudioEffects::BSStateVariableFilterParams::Clone() const
{
    uint32_t uiKey = GetFilterTypeCRC();
    BSIAudioEffectParameters* pCreated = 0;
    FactoryManager& rFactory = BSTSingletonImplicit_QInstance();
    uint32_t uiHash = CalcHash(uiKey);
    if (rFactory.pEntries)
    {
        const FactoryEntry* pEntry = &rFactory.pEntries[uiHash & (rFactory.uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            const FactoryEntry* pFound = FindEntryInChain(pEntry, uiKey, rFactory.pSentinel);
            if (pFound && pFound->value)
            {
                pCreated = pFound->value->Create();
            }
        }
    }
    BSStateVariableFilterParams* pClone = static_cast<BSStateVariableFilterParams*>(pCreated);
    pClone->fCenterFreq = fCenterFreq;
    pClone->fQValue = fQValue;
    pClone->eFilterMode = eFilterMode;
    return pClone;
}
}   // namespace f4m_141aec1b0

// @f4 0x141aec320
// BSAudioEffects::BSStateVariableFilterParams::QSerializationSize   bsiaudioeffect.cpp:205
namespace f4m_141aec330 {
struct BSIntrusiveRefCounted
{
	BSIntrusiveRefCounted() : refCount(0) {}
	uint32_t refCount;     // 0x08
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	BSStorage() : info(0) {}
	virtual void v0();

	void* info;         // 0x10
};

class BSCounterStorage : public BSStorage
{
public:
	BSCounterStorage() : flag(0), b(0), c(0) {}
	virtual void v0();

	uint8_t flag;       // 0x18
	uint64_t b;         // 0x20
	uint64_t c;         // 0x28
};

class Target_141aec330
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void Run(BSCounterStorage* storage);
};

uint64_t BSCounterStorage_GetPosition(BSCounterStorage* storage) throw();
void BSStorage_dtor(BSCounterStorage* storage) throw();

uint32_t BSAudioEffects_BSStateVariableFilterParams_QSerializationSize(Target_141aec330* self)
{
	BSCounterStorage storage;
	self->Run(&storage);
	uint64_t result = BSCounterStorage_GetPosition(&storage);
	BSStorage_dtor(&storage);
	return (uint32_t)result;
}
}   // namespace f4m_141aec330

// @f4 0x141aec380
// BSAudioEffects::BSStateVariableFilterParams::Serialize   bsiaudioeffect.cpp:215
namespace f4m_141aec390 {
// Storage the audio-effect parameters serialize through. The stream buffer is the byte
// window PrepareStreamBuffer grows; pvCurrent is where the next value lands.
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSucceeded = 0,
    };

    struct StreamBuffer
    {
        void* unk00;
        void* unk08;
        float* pvCurrent;
    };
}

class BSIntrusiveRefCounted
{
public:
    volatile int iRefCount;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual BSStorageDefs::ErrorCode Write(unsigned long long uiSize, const void* pvData);

    // Append one value: straight into the stream buffer when there is one, otherwise
    // through the storage's own write. Four bytes for every parameter field.
    template <class T>
    __forceinline bool Put(T value);

    BSIntrusiveRefCounted refCounted;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// Growing the stream buffer is private to BSStorage; called through its address.
extern BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* pStorage, unsigned long long uiSize);

template <class T>
__forceinline bool BSStorage::Put(T value)
{
    if (UseStreamBuffer && upStreamBuffer) {
        if (BSStorage_PrepareStreamBuffer(this, sizeof(T)) != 0) {
            return false;
        }
        BSStorageDefs::StreamBuffer* buf = upStreamBuffer;
        *(T*)buf->pvCurrent = value;
        buf->pvCurrent += 1;
    } else {
        if (Write(sizeof(T), &value) != 0) {
            return false;
        }
    }
    return true;
}

namespace BSAudioEffects
{
    class BSIAudioEffectParameters
    {
    public:
        virtual ~BSIAudioEffectParameters();
        virtual int unk08();
        virtual int unk10();
        virtual int unk18();
        virtual int unk20();
        virtual int unk28();
    };

    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kModeLowPass = 0,
            kModeHighPass = 1,
        };

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;

        virtual bool Serialize(BSStorage& arBuffer) const;
    };

    // src: PC_PDB_2019 0x141aec390
    bool BSStateVariableFilterParams::Serialize(BSStorage& arBuffer) const
    {
        // The parameters are written as a version word, then the two filter floats and
        // the filter mode, each four bytes wide.
        if (!arBuffer.Put((uint32_t)1)) {
            goto fail;
        }
        if (!arBuffer.Put(fCenterFreq)) {
            goto fail;
        }
        if (!arBuffer.Put(fQValue)) {
            goto fail;
        }
        if (!arBuffer.Put(eFilterMode)) {
            goto fail;
        }
        return true;

    fail:
        return false;
    }
}
}   // namespace f4m_141aec390

// @f4 0x141aec530
// BSAudioEffects::BSStateVariableFilterParams::Deserialize   bsiaudioeffect.cpp:227
namespace f4m_141aec540 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, int aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiBytes, uint8_t* apBuffer) const;

    template <class T>
    bool ReadValue(T& arValue) const
    {
        T tmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&tmp));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = tmp;
        return eResult == BSStorageDefs::kSuccess;
    }
};

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual bool Deserialize(const BSStorage& arBuffer);

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

// src: PC_PDB_2019 0x141aec540
bool BSAudioEffects::BSStateVariableFilterParams::Deserialize(const BSStorage& arBuffer)
{
    uint32_t uiVersion = 0;
    bool bResult = arBuffer.ReadValue(uiVersion);
    if (bResult)
    {
        switch (uiVersion)
        {
        case 1:
            {
            bResult = arBuffer.ReadValue(fCenterFreq) && arBuffer.ReadValue(fQValue);
            uint32_t uiMode = 0;
            bResult = bResult && arBuffer.ReadValue(uiMode);
            eFilterMode = (FILTER_MODE)uiMode;
            bResult = bResult && arBuffer.GetPosition() == arBuffer.GetSize();
            }
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141aec540

// @f4 0x141aec670
// BSAudioEffects::BSDelayEffectParams::GetKeyS   bsiaudioeffect.cpp:256
namespace f4m_141aec680 {
extern uint32_t DAT_145b0d61c;
extern uint32_t uiid_3;

void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the delay effect: the hash of its name, computed on first use.
uint32_t BSAudioEffects_BSDelayEffectParams_GetKeyS()
{
    if (!(DAT_145b0d61c & 1))
    {
        DAT_145b0d61c |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, "BSDelayEffect", 0, 0);
        uiid_3 = hash;
    }
    return uiid_3;
}
}   // namespace f4m_141aec680

// @f4 0x141aec6c0
// BSAudioEffects::BSDelayEffectParams::GetKey   bsiaudioeffect.cpp:256
namespace f4m_141aec6d0 {
extern unsigned int DAT_145b0d61c;
extern unsigned int uiid_3;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSDelayEffect type object's CRC getter (it does not use the object).
struct BSDelayEffect_141aec6d0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSDelayEffect", cached in a function-local static)
unsigned int BSDelayEffect_141aec6d0::GetTypeCRC() const
{
    if (!(DAT_145b0d61c & 1))
    {
        DAT_145b0d61c |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "BSDelayEffect", 0, 0);
        uiid_3 = crc;
    }
    return uiid_3;
}
}   // namespace f4m_141aec6d0

// @f4 0x141aec710
// BSAudioEffects::BSDelayEffectParams::GetNameS   bsiaudioeffect.cpp:256
namespace f4m_141aec720 {
extern char BSAudioEffects_sBSDelayEffectParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSDelayEffectParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSDelayEffectParams_GetNameS() const
{
    return &BSAudioEffects_sBSDelayEffectParamsNameC;
}
}   // namespace f4m_141aec720

// @f4 0x141aec720
// BSAudioEffects::BSDelayEffectParams::GetName   bsiaudioeffect.cpp:256
namespace f4m_141aec730 {
extern char BSAudioEffects_sBSDelayEffectParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSDelayEffectParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSDelayEffectParams_GetName() const
{
    return &BSAudioEffects_sBSDelayEffectParamsNameC;
}
}   // namespace f4m_141aec730

// @f4 0x141aec730
// BSAudioEffects::BSDelayEffectParams::Clone   bsiaudioeffect.cpp:271
namespace f4m_141aec740 {
// src: PC_PDB_2019 0x141aec740
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects {
// src: PC_PDB_2019 0x141aec740
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    static unsigned int GetKeyS(); // src: PC_PDB_2019 0x141aec680
    virtual BSIAudioEffectParameters* Clone() const;

private:
    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32 {
enum ForceCaseMode {
    PreserveCase // src: reasoned name for the default CRC mode
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed) throw();
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed); // src: PC_PDB_2019 0x141b107a0
}

// src: RTTI and PC_PDB_2019 0x141aed920
template <class Product>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual Product* Create() const = 0;
};

// src: PC_PDB_2019 0x1402cb120
template <class Singleton>
class BSTSingletonImplicit {
public:
    static Singleton& QInstance();
};

// src: PC_PDB_2019 0x1402cb120
template <class Key, class Creator, int CapacityBits, template <class> class Singleton>
class BSTFactoryManager {
public:
    // src: reasoned names for the creator table and its collision chains
    struct Entry {
        Key key;
        const Creator* creator;
        Entry* next;
    };

    // src: reasoned names for looking up an effect's registered creator
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);

        if (!entries) {
            return nullptr;
        }

        const Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry || !entry->next) {
            return nullptr;
        }

        do {
            if (entry->key == key) {
                goto found;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        entry = nullptr;

    found:
        return entry;
    }

    // src: reasoned names for the scatter table layout
    uint64_t reserved;
    unsigned int reservedFlags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry inlineEntries[1 << CapacityBits];
    Entry* entries;
};

extern unsigned int uiid_3; // src: cached "BSDelayEffect" CRC
extern unsigned int DAT_145b0d61c; // src: initialization flags for the cached CRC

inline unsigned int BSAudioEffects::BSDelayEffectParams::GetKeyS() {
    const unsigned int initialized = 1;
    const unsigned int flags = DAT_145b0d61c;
    if (!(flags & initialized)) {
        DAT_145b0d61c = flags | initialized;
        unsigned int key;
        BSCRC32::GenerateCRC(key, "BSDelayEffect", BSCRC32::PreserveCase, 0);
        uiid_3 = key;
        return key;
    }
    return uiid_3;
}

// src: PC_PDB_2019 0x141aec740
BSIAudioEffectParameters* BSAudioEffects::BSDelayEffectParams::Clone() const {
    const unsigned int key = GetKeyS();

    typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> Factory;
    BSIAudioEffectParameters* result = nullptr;
    Factory& factory = BSTSingletonImplicit<Factory>::QInstance();
    const Factory::Entry* entry = factory.Find(key);
    if (entry) {
        const IBSTCreator<BSIAudioEffectParameters>* creator = entry->creator;
        if (creator) {
            result = creator->Create();
        }
    }

    *static_cast<BSDelayEffectParams*>(result) = *this;
    return result;
}
}   // namespace f4m_141aec740

// @f4 0x141aec8b0
// BSAudioEffects::BSDelayEffectParams::QSerializationSize   bsiaudioeffect.cpp:298
namespace f4m_141aec8c0 {
class BSCounterStorage;

extern "C" uint64_t BSCounterStorage_GetPosition(BSCounterStorage* aStorage);
extern "C" void BSStorage_dtor(BSCounterStorage* aStorage);

class BSStorage
{
public:
    BSStorage() : field08(0), field10(0), field18(0) {}
    virtual void vf0();

    uint32_t field08;
    void* field10;
    uint8_t field18;
};

class BSCounterStorage : public BSStorage
{
public:
    BSCounterStorage() : field20(0), field28(0) {}

    void* field20;
    void* field28;
};

namespace BSAudioEffects
{
class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Serialize(BSCounterStorage& aStorage) const;
    virtual unsigned int QSerializationSize() const;
};

class BSDelayEffectParams : public BSIAudioEffectParameters
{
public:
    virtual unsigned int QSerializationSize() const;

    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141aec8c0
unsigned int BSAudioEffects::BSDelayEffectParams::QSerializationSize() const
{
    BSCounterStorage storage;
    Serialize(storage);
    uint64_t size = BSCounterStorage_GetPosition(&storage);
    BSStorage_dtor(&storage);
    return static_cast<unsigned int>(size);
}
}   // namespace f4m_141aec8c0

// @f4 0x141aec910
// BSAudioEffects::BSDelayEffectParams::Serialize   bsiaudioeffect.cpp:309
namespace f4m_141aec920 {
namespace BSStorageDefs {
enum ErrorCode {
  kNone = 0
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

class BSIAudioEffectParameters {
public:
  virtual ~BSIAudioEffectParameters();
  virtual bool Serialize(BSStorage &arBuffer) const = 0;
};

namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
  virtual bool Serialize(BSStorage &arBuffer) const;
  float WetPct;
  float FeedbackPct;
  unsigned int DelayMS;
};
} // namespace BSAudioEffects

// src: PC_PDB_2019 0x141aec920
bool BSAudioEffects::BSDelayEffectParams::Serialize(BSStorage &arBuffer) const {
  {
    unsigned version = 1;
    if (arBuffer.WriteData(version))
      goto failed;
  }
  {
    float wetPct = WetPct;
    if (arBuffer.WriteData(wetPct))
      goto failed;
  }
  {
    float feedbackPct = FeedbackPct;
    if (arBuffer.WriteData(feedbackPct))
      goto failed;
  }
  {
    unsigned delayMS = DelayMS;
    if (arBuffer.WriteData(delayMS))
      goto failed;
  }
  return true;
failed:
  return false;
}
}   // namespace f4m_141aec920

// @f4 0x141aecac0
// BSAudioEffects::BSDelayEffectParams::Deserialize   bsiaudioeffect.cpp:322
namespace f4m_141aecad0 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kSeekSet = 0 };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;                                                    // +0x08
    virtual unsigned __int64 GetPosition() const;                                                // +0x10
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, BSStorageDefs::SeekMode aeMode) const;   // +0x18
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;         // +0x20

    template <class T>
    __forceinline bool ReadValue(T& arValue) const
    {
        T kValue;
        if (Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue)) != BSStorageDefs::kSuccess)
            return false;
        arValue = kValue;
        return true;
    }

    template <class T>
    bool ReadVersion(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult == BSStorageDefs::kSuccess;
    }

    char pad08[0x18];
};

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual bool Deserialize(const BSStorage& arBuffer) = 0;
};

namespace BSAudioEffects
{
    class BSDelayEffectParams : public BSIAudioEffectParameters
    {
    public:
        virtual bool Deserialize(const BSStorage& arBuffer);

        float WetPct;          // +0x08
        float FeedbackPct;     // +0x0c
        unsigned int DelayMS;  // +0x10
    };
}

// src: PC_PDB_2019 0x141aecad0
bool BSAudioEffects::BSDelayEffectParams::Deserialize(const BSStorage& arBuffer)
{
    unsigned int uiVersion = 0;
    bool bResult = arBuffer.ReadVersion(uiVersion);
    if (bResult) {
        switch (uiVersion) {
        case 1:
            bResult = arBuffer.ReadValue(WetPct) && arBuffer.ReadValue(FeedbackPct) && arBuffer.ReadValue(DelayMS)
                && arBuffer.GetPosition() == arBuffer.GetSize();
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141aecad0

// @f4 0x141aecc00
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::ForEach<<lambda_1a25823b6d1d5e5e03b7edc46ee12ab9> >   bstarray.h:700
namespace f4m_141aecc10 {
class Callback
{
public:
    virtual uint32_t unknown000(void* data, uint32_t value);
};

class Visitor
{
public:
    Callback* callback;
};

class Item
{
public:
    void* data;
    uint32_t value;
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor) const;

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor) const
{
    uint32_t result = 1;
    Item* const* begin = count == 0 ? 0 : items;
    Item* const* end = count == 0 ? 0 : items + count;
    for (Item* const* element = begin; element != end; ++element)
    {
        Item* item = *element;
        Callback* callback = visitor->callback;
        uint32_t value = item->value;
        result = callback->unknown000(item->data, value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141aecc10

// @f4 0x141aecc80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:438
namespace f4m_141aecc90 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141aecc90

// @f4 0x141aecdf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:1058
namespace f4m_141aece00 {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, uint32_t* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *a, 0);
    uint32_t r14d = local;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    if (!BSTScatterTableKernel_SetAt(self, rdx, r14d, a, b, c)) {
        do {
            BSTScatterTableBase_Rehash(self);
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
        } while (!BSTScatterTableKernel_SetAt(self, rdx, r14d, a, b, c));
    }
}
}   // namespace f4m_141aece00

// @f4 0x141aece90
// AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams,BSTCreateFactoryMana   bstcreatefactory.h:124
namespace f4m_141aecea0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e095f8[];
extern const void* const DAT_142e09618[];

struct FixedString141aecea0 {
    const char* data;
};

struct FactoryManager141aecea0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecea0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString141aecea0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecea0 {
    const void* const* vftable;

    AutoRegisterCreator141aecea0* AutoRegisterCreator_ctor(const FixedString141aecea0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecea0* AutoRegisterCreator141aecea0::AutoRegisterCreator_ctor(const FixedString141aecea0& name)
{
    vftable = DAT_142e095f8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142e09618;
    return this;
}
}   // namespace f4m_141aecea0

// @f4 0x141aecee0
// AutoRegisterCreator<BSAudioEffects::BSOverdriveParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterCreator<BSAudioEffects::BSOverdriveParams,BSTCreateFactoryManager<   bstcreatefactory.h:124
namespace f4m_141aecef0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e09510[];
extern const void* const DAT_142e09530[];

struct FixedString141aecef0 {
    const char* data;
};

struct FactoryManager141aecef0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecef0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString141aecef0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecef0 {
    const void* const* vftable;

    AutoRegisterCreator141aecef0* AutoRegisterCreator_ctor_2(const FixedString141aecef0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecef0* AutoRegisterCreator141aecef0::AutoRegisterCreator_ctor_2(const FixedString141aecef0& name)
{
    vftable = DAT_142e09510;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142e09530;
    return this;
}
}   // namespace f4m_141aecef0

// @f4 0x141aecf30
// AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams,BSTC   bstcreatefactory.h:124
namespace f4m_141aecf40 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e09588[];
extern const void* const DAT_142e095a8[];

struct FixedString141aecf40 {
    const char* data;
};

struct FactoryManager141aecf40 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecf40* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString141aecf40& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecf40 {
    const void* const* vftable;

    AutoRegisterCreator141aecf40* AutoRegisterCreator_ctor_3(const FixedString141aecf40& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecf40* AutoRegisterCreator141aecf40::AutoRegisterCreator_ctor_3(const FixedString141aecf40& name)
{
    vftable = DAT_142e09588;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142e095a8;
    return this;
}
}   // namespace f4m_141aecf40

// @f4 0x141aecf80
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterFactory<BSTDerivedCr   bstfactory.h:205
namespace f4m_141aecf90 {
namespace BSAudioEffects
{
    class BSDelayEffectParams;
}
class BSIAudioEffectParameters;

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> DelayEffectCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<DelayEffectCreator, AudioEffectFactoryManager> DelayEffectFactory;

struct AudioEffectFactoryMap
{
    void BSTScatterTableBase_SetAtImpl_2(const uint32_t& key, DelayEffectFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl_2(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor(const uint32_t& key);
};

template <>
DelayEffectFactory* DelayEffectFactory::AutoRegisterFactory_ctor(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_141aecf90

// @f4 0x141aecfd0
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterFactory<BSTDerivedCrea   bstfactory.h:205
namespace f4m_141aecfe0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142e09510[];

struct Key141aecfe0 {
    const void* data;
};

struct FactoryManager141aecfe0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager141aecfe0* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const Key141aecfe0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory141aecfe0 {
    const void* const* vftable;

    AutoRegisterFactory141aecfe0* AutoRegisterFactory_ctor_2(const Key141aecfe0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory141aecfe0* AutoRegisterFactory141aecfe0::AutoRegisterFactory_ctor_2(const Key141aecfe0& key)
{
    vftable = DAT_142e09510;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_141aecfe0

// @f4 0x141aed020
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::AutoRegisterFactory<BSTD   bstfactory.h:205
namespace f4m_141aed030 {
namespace BSAudioEffects
{
    class BSStateVariableFilterParams;
}
class BSIAudioEffectParameters;

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> StateVariableFilterCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<StateVariableFilterCreator, AudioEffectFactoryManager> StateVariableFilterFactory;

struct AudioEffectFactoryMap
{
    void BSTScatterTableBase_SetAtImpl_2(const uint32_t& key, StateVariableFilterFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl_2(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_3(const uint32_t& key);
};

template <>
StateVariableFilterFactory* StateVariableFilterFactory::AutoRegisterFactory_ctor_3(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_141aed030

// @f4 0x141aed070
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141aed080 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141aed080

// @f4 0x141aed180
// `anonymous namespace'::EffectIDData::EffectIDData   bsiaudioeffect.cpp:26
namespace f4m_141aed190 {
class Registered;

extern BSTArrayHeapAllocator DAT_145b0d590;
extern BSTArrayBase DAT_145b0d5a0;

class Registered {
public:
    __forceinline Registered(void* newOwner, uint32_t newId) : owner(newOwner), id(newId) {
        uint32_t index = DAT_145b0d5a0.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&DAT_145b0d590), DAT_145b0d590.capacity, sizeof(Registered*));
        if (index != 0xffffffff) {
            new (&static_cast<Registered**>(DAT_145b0d590.data)[index]) Registered*(this);
        }
    }

    void* owner;
    uint32_t id;
};

// Constructs an entry and records it in the global registry.
Registered EffectIDData_ctor(void* owner, uint32_t id) {
    return Registered(owner, id);
}
}   // namespace f4m_141aed190

// @f4 0x141aed260
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141aed270 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_EffectIDDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141aed270

// @f4 0x141aed3b0
// AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destructor'
namespace f4m_141aed3c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSDelayEffectParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed3c0

// @f4 0x141aed400
// AutoRegisterCreator<BSAudioEffects::BSOverdriveParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destructor'
namespace f4m_141aed410 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSOverdriveParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed410

// @f4 0x141aed450
// AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destructor'
namespace f4m_141aed460 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSStateVariableFilterParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed460

// @f4 0x141aed4a0
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destructor'
namespace f4m_141aed4b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed4b0

// @f4 0x141aed4f0
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destructor'
namespace f4m_141aed500 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed500

// @f4 0x141aed540
// AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams,BSIAudioEffectParameters>,BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3> >::`scalar deleting destruc
namespace f4m_141aed550 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed550

// @f4 0x141aed590
// BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams,BSIAudioEffectParameters>::`scalar deleting destructor'
namespace f4m_141aed5a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed5a0

// @f4 0x141aed5e0
// BSTDerivedCreator<BSAudioEffects::BSOverdriveParams,BSIAudioEffectParameters>::`scalar deleting destructor'
namespace f4m_141aed5f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed5f0

// @f4 0x141aed630
// BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams,BSIAudioEffectParameters>::`scalar deleting destructor'
namespace f4m_141aed640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed640

// @f4 0x141aed680
// IBSTCreator<BSIAudioEffectParameters>::`scalar deleting destructor'
namespace f4m_141aed690 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSIAudioEffectParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->IBSTCreator<BSIAudioEffectParameters>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed690

// @f4 0x141aed6d0
// BSAudioEffects::BSDelayEffectParams::`scalar deleting destructor'
namespace f4m_141aed6e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSDelayEffectParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSDelayEffectParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSDelayEffectParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSDelayEffectParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSDelayEffectParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSDelayEffectParams::~BSDelayEffectParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed6e0

// @f4 0x141aed720
// BSIAudioEffectParameters::`scalar deleting destructor'
namespace f4m_141aed730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (slot 0 of BSIAudioEffectParameters's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSIAudioEffectParameters* object, unsigned int flags)
{
    object->BSIAudioEffectParameters::~BSIAudioEffectParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed730

// @f4 0x141aed770
// BSAudioEffects::BSOverdriveParams::`scalar deleting destructor'
namespace f4m_141aed780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSOverdriveParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSOverdriveParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSOverdriveParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSOverdriveParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSOverdriveParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSOverdriveParams::~BSOverdriveParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed780

// @f4 0x141aed7c0
// BSAudioEffects::BSStateVariableFilterParams::`scalar deleting destructor'
namespace f4m_141aed7d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSStateVariableFilterParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSStateVariableFilterParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSStateVariableFilterParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSStateVariableFilterParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSStateVariableFilterParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSStateVariableFilterParams::~BSStateVariableFilterParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed7d0

// @f4 0x141aed810
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141aed820 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141aed820

// @f4 0x141aed870
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141aed880 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_EffectIDDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_EffectIDData*));
}
}   // namespace f4m_141aed880

// @f4 0x141aed8c0
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141aed8d0 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_EffectIDDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141aed8d0

// @f4 0x141aed910
// BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams,BSIAudioEffectParameters>::Create   bstcreatefactory.h:110
namespace f4m_141aed920 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    BSDelayEffectParams() : feedback(0.0f), wetMix(0.0f), delayMS(0) {}
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    virtual ~BSDelayEffectParams();
private:
    float feedback;
    float wetMix;
    unsigned delayMS;
};
}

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

typedef BSAudioEffects::BSDelayEffectParams DelayParams;

template <>
// src: PC_PDB_2019 0x141aed920
BSIAudioEffectParameters* BSTDerivedCreator<DelayParams, BSIAudioEffectParameters>::Create() const {
    return new DelayParams;
}
}   // namespace f4m_141aed920

// @f4 0x141aed970
// BSTDerivedCreator<BSAudioEffects::BSOverdriveParams,BSIAudioEffectParameters>::Create   bstcreatefactory.h:110
namespace f4m_141aed980 {
// 107 B: once-init + Allocate(0x18) + BSOverdriveParams vftable factory with
// four float constants.
namespace BSAudioEffects {
    class BSOverdriveParams {
    public:
        virtual void v00();
    };
}

struct O {
    void* vptr;
    float f8;
    float fc;
    float f10;
    float f14;
};

extern unsigned char DAT_1438cc980;               // MemoryManager object
extern int DAT_1438cce00;                         // heap once-init state
extern void MemoryManager_UpdateInitState(void* a, void* b);
extern void* MemoryManager_Allocate(void* heap, unsigned long long size, unsigned int align, bool zero);

// src: reasoned name (audio effect params factory)
void* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (mem)
    {
        O* p = (O*)mem;
        p->f8 = 1.0f;
        p->fc = 1.0f;
        p->f10 = 0.25f;
        p->f14 = 0.75f;
        ((BSAudioEffects::BSOverdriveParams*)mem)
            ->BSAudioEffects::BSOverdriveParams::BSOverdriveParams();
        return mem;
    }
    return 0;
}
}   // namespace f4m_141aed980

// @f4 0x141aed9e0
// BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams,BSIAudioEffectParameters>::Create   bstcreatefactory.h:110
namespace f4m_141aed9f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters() {}
};

namespace BSAudioEffects
{
    // src: RTTI
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        BSStateVariableFilterParams() : frequency(1000.0f), gain(1.0f), q(0.0f) {}
        virtual ~BSStateVariableFilterParams() {}

        float frequency;    // 0x08
        float gain;         // 0x0c
        float q;            // 0x10
    };
}

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* BSTDerivedCreator_Create_2();
};

template <>
BSIAudioEffectParameters* BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::BSTDerivedCreator_Create_2()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x18, 0, false);
    return memory ? new (memory) BSAudioEffects::BSStateVariableFilterParams() : 0;
}
}   // namespace f4m_141aed9f0

// @f4 0x141aeda40
// BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams,BSIAudioEffectParameters>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda50
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda60
// BSTDerivedCreator<BSAudioEffects::BSOverdriveParams,BSIAudioEffectParameters>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda70
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda80
// BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams,BSIAudioEffectParameters>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda90
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aedaa0
// BSTArray<`anonymous namespace'::EffectIDData *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141aedab0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141aedab0

// @f4 0x141aedab0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:236
namespace f4m_141aedac0 {
// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIAudioEffectParameters>*: the counts of a hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntryKernel::GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries)
{
    UintIBSTCreatorBSIAudioEffectParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141aedac0

// @f4 0x141aedb50
// BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,3,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_141aedb60 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_2(&member, first, &second);
    return true;
}
}   // namespace f4m_141aedb60

// @f4 0x141aedb70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:916
namespace f4m_141aedb80 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_141aedb80

// @f4 0x141aedc30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:370
namespace f4m_141aedc40 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141aedc40

// @f4 0x141aedd80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:1077
namespace f4m_141aedd90 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash(Unk1402cd100* self);

void BSTScatterTableBase_SetAtImpl_2(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *value, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt(self, self->field_d8, id, value, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash(self);
        } while (!BSTScatterTableKernel_SetAt(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_141aedd90

// @f4 0x142aeb4d0
// BSAudioEffects::`dynamic initializer for 'BSDelayEffectParamsEffectIDData''   bsiaudioeffect.cpp:256
namespace f4m_142aeb4e0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb4e0;

struct Entry_142aeb4e0 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0 : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t BSAudioEffects_sBSDelayEffectParamsNameC[];
extern Entry_142aeb4e0 BSAudioEffects_BSDelayEffectParamsEffectIDData;
extern uint32_t uiid_3;
extern uint32_t DAT_145b0d61c;

void BSAudioEffects_init_BSDelayEffectParamsEffectIDData()
{
    if (!(DAT_145b0d61c & 1)) {
        DAT_145b0d61c |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC(&identifier, "BSDelayEffect", 0, 0);
        uiid_3 = identifier;
    }
    BSAudioEffects_BSDelayEffectParamsEffectIDData.unk00 = BSAudioEffects_sBSDelayEffectParamsNameC;
    BSAudioEffects_BSDelayEffectParamsEffectIDData.unk08 = uiid_3;
    HeapAllocatorFunctor_142aeb4e0 allocator(&DAT_145b0d590);
    uint32_t capacity = DAT_145b0d590.capacity;
    uint32_t index = DAT_145b0d590.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb4e0** slot = (Entry_142aeb4e0**)DAT_145b0d590.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSDelayEffectParamsEffectIDData;
    }
}
}   // namespace f4m_142aeb4e0

// @f4 0x142aeb580
// BSAudioEffects::`dynamic initializer for 'BSOverdriveParamsEffectIDData''   bsiaudioeffect.cpp:69
namespace f4m_142aeb590 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb590;

struct Entry_142aeb590 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0;

struct EntryArrayView_142aeb590 : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t BSAudioEffects_sBSOverdriveParamsNameC[];
extern Entry_142aeb590 BSAudioEffects_BSOverdriveParamsEffectIDData;
extern uint32_t uiid;
extern uint32_t DAT_145b0d60c;

void BSAudioEffects_init_BSOverdriveParamsEffectIDData()
{
    if (!(DAT_145b0d60c & 1)) {
        DAT_145b0d60c |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC(&identifier, "BSOverdrive", 0, 0);
        uiid = identifier;
    }
    EntryArrayView_142aeb590& entries = (EntryArrayView_142aeb590&)DAT_145b0d590;
    BSAudioEffects_BSOverdriveParamsEffectIDData.unk00 = BSAudioEffects_sBSOverdriveParamsNameC;
    BSAudioEffects_BSOverdriveParamsEffectIDData.unk08 = uiid;
    HeapAllocatorFunctor_142aeb590 allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb590** slot = (Entry_142aeb590**)entries.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSOverdriveParamsEffectIDData;
    }
}
}   // namespace f4m_142aeb590

// @f4 0x142aeb630
// BSAudioEffects::`dynamic initializer for 'BSStateVariableFilterParamsEffectIDData''   bsiaudioeffect.cpp:154
namespace f4m_142aeb640 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb640;

struct Entry_142aeb640 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0;

struct EntryArrayView_142aeb640 : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t BSAudioEffects_sBSStateVariableFilterParamsNameC[];
extern Entry_142aeb640 BSAudioEffects_BSStateVariableFilterParamsEffectIDData;
extern uint32_t uiid_2;
extern uint32_t DAT_145b0d614;

void BSAudioEffects_init_BSStateVariableFilterParamsEffectIDData()
{
    if (!(DAT_145b0d614 & 1)) {
        DAT_145b0d614 |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC(&identifier, "BSStateVariableFilter", 0, 0);
        uiid_2 = identifier;
    }
    EntryArrayView_142aeb640& entries = (EntryArrayView_142aeb640&)DAT_145b0d590;
    BSAudioEffects_BSStateVariableFilterParamsEffectIDData.unk00 = BSAudioEffects_sBSStateVariableFilterParamsNameC;
    BSAudioEffects_BSStateVariableFilterParamsEffectIDData.unk08 = uiid_2;
    HeapAllocatorFunctor_142aeb640 allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb640** slot = (Entry_142aeb640**)entries.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSStateVariableFilterParamsEffectIDData;
    }
}
}   // namespace f4m_142aeb640

// @f4 0x142aeb6e0
// `anonymous namespace'::`dynamic initializer for 'EffectIDA''   bsiaudioeffect.cpp:21
namespace f4m_142aeb6f0 {
extern unsigned char DAT_145b0d590[];
extern unsigned char DAT_145b0d5a0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_EffectIDA();

void init_EffectIDA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b0d590);
    BSTArrayBase_ctor(DAT_145b0d5a0);
    atexit_f(destroy_EffectIDA);
}
}   // namespace f4m_142aeb6f0

// @f4 0x142aeb710
// BSAudioEffects::`dynamic initializer for 'sBSDelayEffectParamsCreator''   bsiaudioeffect.cpp:256
namespace f4m_142aeb720 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSDelayEffectParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSDelayEffectParamsCreator;
extern uint32_t uiid_3;
extern uint32_t DAT_145b0d61c;

void BSAudioEffects_destroy_sBSDelayEffectParamsCreator();
void atexit_f(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d61c & 1) == 0) {
        DAT_145b0d61c |= 1;
        BSCRC32_GenerateCRC(&result, "BSDelayEffect", 0, 0);
        return uiid_3 = result;
    }
    return uiid_3;
}

// src: reasoned from registration of the BSDelayEffect creator
void InitializeDelayEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSDelayEffectParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_f(BSAudioEffects_destroy_sBSDelayEffectParamsCreator);
}
}   // namespace f4m_142aeb720

// @f4 0x142aeb820
// BSAudioEffects::`dynamic initializer for 'sBSDelayEffectParamsNameC''   bsiaudioeffect.cpp:256
namespace f4m_142aeb830 {
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSDelayEffectParamsNameC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSAudioEffects_destroy_sBSDelayEffectParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSDelayEffectFixedString()
{
    BSFixedString_ctor(&BSAudioEffects_sBSDelayEffectParamsNameC, "BSDelayEffect");
    atexit_f(BSAudioEffects_destroy_sBSDelayEffectParamsNameC);
}
}   // namespace f4m_142aeb830

// @f4 0x142aeb850
// BSAudioEffects::`dynamic initializer for 'sBSOverdriveParamsCreator''   bsiaudioeffect.cpp:69
namespace f4m_142aeb860 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSOverdriveParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSOverdriveParamsCreator;
extern uint32_t uiid;
extern uint32_t DAT_145b0d60c;

void BSAudioEffects_destroy_sBSOverdriveParamsCreator();
void atexit_f(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d60c & 1) == 0) {
        DAT_145b0d60c |= 1;
        BSCRC32_GenerateCRC(&result, "BSOverdrive", 0, 0);
        return uiid = result;
    }
    return uiid;
}

// src: reasoned from registration of the BSOverdrive creator
void InitializeOverdriveEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSOverdriveParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_f(BSAudioEffects_destroy_sBSOverdriveParamsCreator);
}
}   // namespace f4m_142aeb860

// @f4 0x142aeb960
// BSAudioEffects::`dynamic initializer for 'sBSOverdriveParamsNameC''   bsiaudioeffect.cpp:69
namespace f4m_142aeb970 {
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSOverdriveParamsNameC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSAudioEffects_destroy_sBSOverdriveParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSOverdriveFixedString()
{
    BSFixedString_ctor(&BSAudioEffects_sBSOverdriveParamsNameC, "BSOverdrive");
    atexit_f(BSAudioEffects_destroy_sBSOverdriveParamsNameC);
}
}   // namespace f4m_142aeb970

// @f4 0x142aeb990
// BSAudioEffects::`dynamic initializer for 'sBSStateVariableFilterParamsCreator''   bsiaudioeffect.cpp:154
namespace f4m_142aeb9a0 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSStateVariableFilterParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSStateVariableFilterParamsCreator;
extern uint32_t uiid_2;
extern uint32_t DAT_145b0d614;

void BSAudioEffects_destroy_sBSStateVariableFilterParamsCreator();
void atexit_f(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d614 & 1) == 0) {
        DAT_145b0d614 |= 1;
        BSCRC32_GenerateCRC(&result, "BSStateVariableFilter", 0, 0);
        return uiid_2 = result;
    }
    return uiid_2;
}

// src: reasoned from registration of the BSStateVariableFilter creator
void InitializeStateVariableFilterEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSStateVariableFilterParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_f(BSAudioEffects_destroy_sBSStateVariableFilterParamsCreator);
}
}   // namespace f4m_142aeb9a0

// @f4 0x142aebaa0
// BSAudioEffects::`dynamic initializer for 'sBSStateVariableFilterParamsNameC''   bsiaudioeffect.cpp:154
namespace f4m_142aebab0 {
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSStateVariableFilterParamsNameC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSAudioEffects_destroy_sBSStateVariableFilterParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSStateVariableFilterFixedString()
{
    BSFixedString_ctor(&BSAudioEffects_sBSStateVariableFilterParamsNameC, "BSStateVariableFilter");
    atexit_f(BSAudioEffects_destroy_sBSStateVariableFilterParamsNameC);
}
}   // namespace f4m_142aebab0

// @f4 0x142bfccf0
// `anonymous namespace'::`dynamic atexit destructor for 'EffectIDA''
namespace f4m_142bfcd00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b0d590;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_EffectIDA()
{
    if (DAT_145b0d590.heap.data) {
        BSTArray_DestructItems(&DAT_145b0d590, 0, DAT_145b0d590.base.size);
        DAT_145b0d590.heap.Deallocate();
        DAT_145b0d590.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b0d590.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b0d590.heap);
}
}   // namespace f4m_142bfcd00

// @f4 0x142bfcd50
// BSAudioEffects::`dynamic atexit destructor for 'sBSDelayEffectParamsCreator''
namespace f4m_142bfcd60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* BSAudioEffects_sBSDelayEffectParamsCreator;

void BSAudioEffects_destroy_sBSDelayEffectParamsCreator_2()
{
    BSAudioEffects_sBSDelayEffectParamsCreator = &DAT_142e094d0;
}
}   // namespace f4m_142bfcd60

// @f4 0x142bfcd60
// BSAudioEffects::`dynamic atexit destructor for 'sBSDelayEffectParamsNameC''
namespace f4m_142bfcd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSDelayEffectParamsNameC;
void BSFixedString_dtor(void *object);

void BSAudioEffects_destroy_sBSDelayEffectParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSDelayEffectParamsNameC); }
}   // namespace f4m_142bfcd70

// @f4 0x142bfcd70
// BSAudioEffects::`dynamic atexit destructor for 'sBSOverdriveParamsCreator''
namespace f4m_142bfcd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* BSAudioEffects_sBSOverdriveParamsCreator;

void BSAudioEffects_destroy_sBSOverdriveParamsCreator_2()
{
    BSAudioEffects_sBSOverdriveParamsCreator = &DAT_142e094d0;
}
}   // namespace f4m_142bfcd80

// @f4 0x142bfcd80
// BSAudioEffects::`dynamic atexit destructor for 'sBSOverdriveParamsNameC''
namespace f4m_142bfcd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSOverdriveParamsNameC;
void BSFixedString_dtor(void *object);

void BSAudioEffects_destroy_sBSOverdriveParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSOverdriveParamsNameC); }
}   // namespace f4m_142bfcd90

// @f4 0x142bfcd90
// BSAudioEffects::`dynamic atexit destructor for 'sBSStateVariableFilterParamsCreator''
namespace f4m_142bfcda0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* BSAudioEffects_sBSStateVariableFilterParamsCreator;

void BSAudioEffects_destroy_sBSStateVariableFilterParamsCreator_2()
{
    BSAudioEffects_sBSStateVariableFilterParamsCreator = &DAT_142e094d0;
}
}   // namespace f4m_142bfcda0

// @f4 0x142bfcda0
// BSAudioEffects::`dynamic atexit destructor for 'sBSStateVariableFilterParamsNameC''
namespace f4m_142bfcdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;
void BSFixedString_dtor(void *object);

void BSAudioEffects_destroy_sBSStateVariableFilterParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSStateVariableFilterParamsNameC); }
}   // namespace f4m_142bfcdb0
