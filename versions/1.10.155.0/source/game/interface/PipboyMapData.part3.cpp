#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <functional>
#include <math.h>

// @f4 0x140c25930
// PipboyMapData::UpdatePlayerMarkerRotation   pipboymapdata.cpp:401
namespace f4m_140c25940 {
// src: PC_PDB_2019 0x140c25940

extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
float fmodf(float value, float base);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void OnChanged() {}
    char reserved[0x10];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& key);
};

class TESObjectCELL {
public:
    float GetNorthRotation();
};

struct PlayerCamera {
    char reserved[0x194];
    float yaw;
};

struct MapDataSingleton {
    char reserved[0xb8];
    TESObjectCELL* cell;
};

extern PlayerCamera* DAT_1458ceb28;
extern const float RAD_TO_DEG;
extern const float DAT_142c66a6c;
extern BSFixedString PipboyMapData_MarkerRotationKeySC;
extern MapDataSingleton* pPlayer;

class PipboyMapData {
    char reserved0[0x60];
    char criticalSection[0x28];
    char reserved1[0x170];
    PipboyObject* pLocalPlayerMarker;
    PipboyObject* pWorldPlayerMarker;

    void UpdatePlayerMarkerRotation();
};

void PipboyMapData::UpdatePlayerMarkerRotation()
{
    TESObjectCELL* cell = pPlayer->cell;
    if (!cell)
        return;

    float rotation = DAT_1458ceb28->yaw;
    rotation += cell->GetNorthRotation();
    rotation *= RAD_TO_DEG;

    const float fullCircle = DAT_142c66a6c;
    if (rotation > fullCircle)
        rotation = fmodf(rotation, fullCircle);
    else if (!(rotation >= 0.0f))
        rotation = fmodf(rotation, fullCircle) + fullCircle;

    void* lock = &criticalSection;
    EnterCriticalSection(lock);

    PipboyPrimitiveValue<float>* localMarker =
        pLocalPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerRotationKeySC);
    if (rotation != localMarker->value) {
        localMarker->value = rotation;
        localMarker->OnChanged();
    }

    PipboyPrimitiveValue<float>* worldMarker =
        pWorldPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_MarkerRotationKeySC);
    if (rotation != worldMarker->value) {
        worldMarker->value = rotation;
        worldMarker->OnChanged();
    }

    if (lock)
        LeaveCriticalSection(lock);
}
}   // namespace f4m_140c25940

// @f4 0x140c27730
// PipboyMapData::UpdateMarkerPosition   pipboymapdata.cpp:774
namespace f4m_140c27740 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSBinarySerializer;
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirty();
    virtual void Serialize(BSBinarySerializer& serializer) = 0;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual uint8_t GetType() const = 0;
    virtual void OnValueChanged();

private:
    uint32_t id;
    bool dirty;
    bool newValue;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue) {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

private:
    T value;
};

class BSTHashMap {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    __forceinline Entry* Find(const BSFixedString& key) const {
        Entry* found = nullptr;
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        Entry* bucket = entries ? &entries[(capacity - 1) & hash] : nullptr;
        if (bucket && bucket->next) {
            do {
                if (bucket->key.pData == key.pData) {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket && bucket != end);
        }
        return found;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& key, T*& value) const {
        Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = static_cast<T*>(entry->value);
        return true;
    }

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* end;
    uint64_t allocatorStorage;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) {
        PipboyPrimitiveValue<T>* value = nullptr;
        members.GetAt(key, value);
        return value;
    }

private:
    uint64_t memberState;
    BSTHashMap members;
};

template <>
PipboyPrimitiveValue<uint8_t>* PipboyObject::GetPrimitiveMember<uint8_t>(const BSFixedString& key);

extern BSFixedString PipboyMapData_MarkerPositionXKeySC; // X
extern BSFixedString PipboyMapData_MarkerPositionYKeySC; // Y
extern BSFixedString PipboyMapData_MarkerHeightStateKeySC; // Relative elevation
extern const float DAT_142c48d68; // No reference elevation
extern const float DAT_143730478; // Elevation tolerance

class PipboyMapData {
    static void UpdateMarkerPosition(PipboyObject& marker, const NiPoint3& position, float referenceHeight);
};

// src: PC_PDB_2019 0x140c27740
void PipboyMapData::UpdateMarkerPosition(PipboyObject& marker, const NiPoint3& position, float referenceHeight) {
    marker.GetPrimitiveMember<float>(PipboyMapData_MarkerPositionXKeySC)->SetValue(position.x);
    marker.GetPrimitiveMember<float>(PipboyMapData_MarkerPositionYKeySC)->SetValue(position.y);

    if (referenceHeight != DAT_142c48d68) {
        enum Elevation { Level = 1, Above = 2, Below = 3 };
        const float difference = position.z - referenceHeight;
        const float tolerance = DAT_143730478;
        uint8_t elevation;
        if (difference > tolerance) {
            elevation = Above;
        } else {
            elevation = difference < -tolerance ? Below : Level;
        }
        marker.GetPrimitiveMember<uint8_t>(PipboyMapData_MarkerHeightStateKeySC)->SetValue(elevation);
    }
}
}   // namespace f4m_140c27740

// @f4 0x140c27dd0
// PipboyMapData::UpdateMapExtents   pipboymapdata.cpp:823
namespace f4m_140c27de0 {
struct CRITICAL_SECTION {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

struct PipboyFloat {
    virtual ~PipboyFloat();
    virtual void CleanDirtyToGame();
    virtual void Serialize(void*);
    virtual void SerializeChanges(void*, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    void* parent;
    float value;

    void set(const float& next) {
        if (next != value) {
            value = next;
            ValueChanged();
        }
    }
};
struct PropertyEntry {
    const char* key;
    PipboyFloat* value;
    PropertyEntry* next;
};
extern void BSCRC32_GenerateCRC(unsigned* hash, const char* key, unsigned seed);
struct PipboyMembers {
    void* methods;
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    void* parent;
    void* mapState;
    unsigned mapFlags, capacity, freeCount, lastFree;
    PropertyEntry* sentinel;
    void* allocator;
    PropertyEntry* entries;

    PropertyEntry* find(const char* const& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        if (entries) {
            PropertyEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) break;
                    entry = entry->next;
                    if (entry && entry == sentinel) return 0;
                } while (entry);
                return entry;
            }
        }
        return 0;
    }
    void update(const char* const& key, const float& value) const throw() {
        PipboyFloat* field = 0;
        PropertyEntry* entry = find(key);
        if (entry) field = entry->value;
        field->set(value);
    }
};
struct PipboyDataGroup {
    void* groupState[12];
    CRITICAL_SECTION lock;
};
struct BSCriticalSectionGuard {
    CRITICAL_SECTION* section;
    explicit BSCriticalSectionGuard(CRITICAL_SECTION& s) : section(&s) { EnterCriticalSection(section); }
    ~BSCriticalSectionGuard() { if (section) LeaveCriticalSection(section); }
};
struct MapPoint {
    float x, y;
};
extern const char *PipboyMapData_MapExtentsNorthWestXKeySC, *PipboyMapData_MapExtentsNorthWestYKeySC, *PipboyMapData_MapExtentsNorthEastXKeySC,
                  *PipboyMapData_MapExtentsNorthEastYKeySC, *PipboyMapData_MapExtentsSouthWestXKeySC, *PipboyMapData_MapExtentsSouthWestYKeySC;

// src: reasoned from the NWX, NWY, NEX, NEY, SWX and SWY property names
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* members,
                   const MapPoint& northwest, const MapPoint& northeast,
                   const MapPoint& southwest) {
    BSCriticalSectionGuard scope(group->lock);
    members->update(PipboyMapData_MapExtentsNorthWestXKeySC, northwest.x);
    members->update(PipboyMapData_MapExtentsNorthWestYKeySC, northwest.y);
    members->update(PipboyMapData_MapExtentsNorthEastXKeySC, northeast.x);
    members->update(PipboyMapData_MapExtentsNorthEastYKeySC, northeast.y);
    members->update(PipboyMapData_MapExtentsSouthWestXKeySC, southwest.x);
    members->update(PipboyMapData_MapExtentsSouthWestYKeySC, southwest.y);
}
}   // namespace f4m_140c27de0

// @f4 0x140c2bfd0
// PipboyPrimitiveThrottledValue<unsigned char>::PipboyPrimitiveThrottledValue<unsigned char>   pipboyprimitivethrottledvalue.h:89
namespace f4m_140c2bfe0 {
// src: PC_PDB_2019 0x140c2bfe0
// Game/Interface/PipboyMapData.cpp

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<unsigned char>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, unsigned char aValue, PipboyValue* apParent, const PipboyThrottleSettings<unsigned char>& arSettings) throw() :
	PipboyPrimitiveValue<unsigned char>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != DAT_142c4b1f0)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace f4m_140c2bfe0

// @f4 0x140c2c0c0
// PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue<float>   pipboyprimitivethrottledvalue.h:89
namespace f4m_140c2c0d0 {
// src: PC_PDB_2019 0x140c2c0d0
// Game/Interface/PipboyMapData.cpp

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, float aValue, PipboyValue* apParent, const PipboyThrottleSettings<float>& arSettings) throw() :
	PipboyPrimitiveValue<float>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != DAT_142c4b1f0)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace f4m_140c2c0d0

// @f4 0x140c2c1a0
// PipboyPrimitiveThrottledValue<bool>::PipboyPrimitiveThrottledValue<bool>   pipboyprimitivethrottledvalue.h:89
namespace f4m_140c2c1b0 {
// src: PC_PDB_2019 0x140c2c1b0
// Game/Interface/PipboyMapData.cpp

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<bool>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, bool aValue, PipboyValue* apParent, const PipboyThrottleSettings<bool>& arSettings) throw() :
	PipboyPrimitiveValue<bool>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != DAT_142c4b1f0)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * BSPrecisionTimer_fFrequencyMS);
	}
}
}   // namespace f4m_140c2c1b0

// @f4 0x140c30330
// PipboyPrimitiveThrottledValue<unsigned char>::Update   pipboyprimitivethrottledvalue.h:108
namespace f4m_140c30340 {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

// BSPrecisionTimer::GetTimer
extern __int64 BSPrecisionTimer_GetTimer();

class BSPrecisionTimer_140c304d0
{
public:
    __int64 iStart;
    __int64 iDelay;
};

class PipboyThrottleManager_140c304d0;

class PipboyValue_140c304d0
{
public:
    virtual ~PipboyValue_140c304d0();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void PipboyValue_SetDirtyToCompanion(PipboyValue_140c304d0* pValue);

class PipboyPrimitiveValueBool_140c304d0 : public PipboyValue_140c304d0
{
public:
    bool Value;
};

class IPipboyThrottledValue_140c304d0
{
public:
    virtual void PipboyPrimitiveThrottledValue_Update() = 0;
};

class BoolPredicateImpl_140c304d0
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate_140c304d0
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl_140c304d0* pImpl;
};

class PipboyPrimitiveThrottledValueBool_140c304d0 : public PipboyPrimitiveValueBool_140c304d0, public IPipboyThrottledValue_140c304d0
{
public:
    virtual void PipboyPrimitiveThrottledValue_Update();

    PipboyThrottleManager_140c304d0* rManager;
    bool LastCleanValue;
    BSPrecisionTimer_140c304d0 LastUpdateTimer;
    float DelayMs;
    BoolPredicate_140c304d0 Predicate;
};

class TimerHelper_140c304d0
{
public:
    static void Start(BSPrecisionTimer_140c304d0& t, float fDelay)
    {
        t.iStart = BSPrecisionTimer_GetTimer();
        t.iDelay = (__int64)(BSPrecisionTimer_fFrequencyMS * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool_140c304d0::PipboyPrimitiveThrottledValue_Update()
{
    bool bValue;
    if (DelayMs != DAT_142c4b1f0
        && BSPrecisionTimer_GetTimer() - LastUpdateTimer.iStart > LastUpdateTimer.iDelay
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper_140c304d0::Start(LastUpdateTimer, DelayMs);
        PipboyValue_SetDirtyToCompanion(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != DAT_142c4b1f0) {
            LastCleanValue = bValue;
            TimerHelper_140c304d0::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        PipboyValue_SetDirtyToCompanion(this);
    }
}
}   // namespace f4m_140c30340

// @f4 0x140c303f0
// PipboyPrimitiveThrottledValue<float>::Update   pipboyprimitivethrottledvalue.h:108
namespace f4m_140c30400 {
extern const float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

uint64_t BSPrecisionTimer_GetTimer();
void PipboyValue_SetDirtyToCompanion(void* owner);

struct Inner {
    uint8_t gap0[0x10];
    union {
        float currentValue;
        uint32_t currentBits;
    };
    uint64_t position;
    uint64_t duration;
    float rate;
    uint8_t gap1[4];
    std::function<bool(float, float)> predicate;
};

// PipboyPrimitiveThrottledValue<float>::Update  // src: PC_PDB_2019 0x140c30400
void PipboyPrimitiveThrottledValue_Update_2(Inner* self)
{
    float delay;

    if (self->rate != DAT_142c4b1f0 &&
        (int64_t)(BSPrecisionTimer_GetTimer() - self->position) > (int64_t)self->duration)
    {
        float target = *(float*)((char*)self - 8);
        if (target != self->currentValue)
        {
            delay = self->rate;
            self->currentValue = target;
            goto updateTimer;
        }
    }

    if (self->predicate)
    {
        if (self->predicate(self->currentValue, *(float*)((char*)self - 8)))
        {
            uint32_t bits = *(uint32_t*)((char*)self - 8);
            delay = self->rate;
            if (delay == DAT_142c4b1f0)
            {
                self->currentBits = bits;
                goto markDirty;
            }
            self->currentBits = bits;
            goto updateTimer;
        }
    }
    goto done;

updateTimer:
    self->position = BSPrecisionTimer_GetTimer();
    self->duration = (int64_t)(float)(BSPrecisionTimer_fFrequencyMS * delay);

markDirty:
    PipboyValue_SetDirtyToCompanion((char*)self - 0x20);

done:
    ;
}
}   // namespace f4m_140c30400

// @f4 0x140c304c0
// PipboyPrimitiveThrottledValue<bool>::Update   pipboyprimitivethrottledvalue.h:108
namespace f4m_140c304d0 {
// addr: 0x140c304d0
// src: public symbol PC_PDB_2019 0x140c304d0
// PipboyPrimitiveThrottledValue<bool>::Update()

extern float DAT_142c4b1f0;
extern float BSPrecisionTimer_fFrequencyMS;

// BSPrecisionTimer::GetTimer
extern __int64 BSPrecisionTimer_GetTimer();

class BSPrecisionTimer_140c304d0
{
public:
    __int64 iStart;
    __int64 iDelay;
};

class PipboyThrottleManager_140c304d0;

class PipboyValue_140c304d0
{
public:
    virtual ~PipboyValue_140c304d0();

    void* pParent;
    unsigned int uiID;
    bool bDirty;
};

void PipboyValue_SetDirtyToCompanion(PipboyValue_140c304d0* pValue);

class PipboyPrimitiveValueBool_140c304d0 : public PipboyValue_140c304d0
{
public:
    bool Value;
};

class IPipboyThrottledValue_140c304d0
{
public:
    virtual void PipboyPrimitiveThrottledValue_Update_3() = 0;
};

class BoolPredicateImpl_140c304d0
{
public:
    virtual void Copy();
    virtual void Move();
    virtual bool Call(bool& a, bool& b);
};

class BoolPredicate_140c304d0
{
public:
    bool operator()(bool a, bool b) const
    {
        if (!pImpl)
            std::_Xbad_function_call();
        return pImpl->Call(a, b);
    }
    bool IsSet() const { return pImpl != 0; }

    void* aSpace[3];
    BoolPredicateImpl_140c304d0* pImpl;
};

class PipboyPrimitiveThrottledValueBool_140c304d0 : public PipboyPrimitiveValueBool_140c304d0, public IPipboyThrottledValue_140c304d0
{
public:
    virtual void PipboyPrimitiveThrottledValue_Update_3();

    PipboyThrottleManager_140c304d0* rManager;
    bool LastCleanValue;
    BSPrecisionTimer_140c304d0 LastUpdateTimer;
    float DelayMs;
    BoolPredicate_140c304d0 Predicate;
};

class TimerHelper_140c304d0
{
public:
    static void Start(BSPrecisionTimer_140c304d0& t, float fDelay)
    {
        t.iStart = BSPrecisionTimer_GetTimer();
        t.iDelay = (__int64)(BSPrecisionTimer_fFrequencyMS * fDelay);
    }
};

void PipboyPrimitiveThrottledValueBool_140c304d0::PipboyPrimitiveThrottledValue_Update_3()
{
    bool bValue;
    if (DelayMs != DAT_142c4b1f0
        && BSPrecisionTimer_GetTimer() - LastUpdateTimer.iStart > LastUpdateTimer.iDelay
        && LastCleanValue != Value) {
        LastCleanValue = Value;
        TimerHelper_140c304d0::Start(LastUpdateTimer, DelayMs);
        PipboyValue_SetDirtyToCompanion(this);
    } else if (Predicate.IsSet() && Predicate(LastCleanValue, Value)) {
        bValue = Value;
        float fDelay = DelayMs;
        if (fDelay != DAT_142c4b1f0) {
            LastCleanValue = bValue;
            TimerHelper_140c304d0::Start(LastUpdateTimer, fDelay);
        } else {
            LastCleanValue = bValue;
        }
        PipboyValue_SetDirtyToCompanion(this);
    }
}
}   // namespace f4m_140c304d0

// @f4 0x140c30960
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30970 {
extern float DAT_142c4b1b8;

bool std_Func_impl_Do_call(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142c4b1b8;
}
}   // namespace f4m_140c30970

// @f4 0x140c30980
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30990 {
// std_Func_impl_Do_call_2: std::function call operator of a captured-threshold lambda: true when the two
// values differ by more than the threshold.

struct ThresholdLambda
{
    bool std_Func_impl_Do_call_2(const float& a_first, const float& a_second) const;

    void* vtable;
    float threshold;
};

bool ThresholdLambda::std_Func_impl_Do_call_2(const float& a_first, const float& a_second) const
{
    return fabsf(a_second - a_first) > threshold;
}
}   // namespace f4m_140c30990

// @f4 0x140c309a0
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c309b0 {
extern float DAT_142c494e8;

bool std_Func_impl_Do_call_3(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142c494e8;
}
}   // namespace f4m_140c309b0

// @f4 0x140c309c0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c309d0 {
extern float DAT_142d2bb88;

bool std_Func_impl_Do_call_4(void* object, const float& firstValue, const float& secondValue)
{
    return fabsf(secondValue - firstValue) > DAT_142d2bb88;
}
}   // namespace f4m_140c309d0
