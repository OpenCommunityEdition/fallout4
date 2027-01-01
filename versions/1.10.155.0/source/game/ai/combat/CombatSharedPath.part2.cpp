#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1409b4040
// CombatSharedPath::SendMovementRequest   combatsharedpath.cpp:38
namespace f4m_1409b4050 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatSharedObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class CombatMovementRequest : public CombatSharedObject
{
public:
    int32_t Flags;              // 0x10

    uint32_t GetPriority() const { return (Flags >> 29) & 7; }
};

class CombatMovementRequestEvent
{
public:
    CombatMovementRequestEvent(CombatMovementRequest* apRequest) throw();
    ~CombatMovementRequestEvent() throw()
    {
        CombatMovementRequest* held = spRequest;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    CombatMovementRequest* spRequest;
};

struct CombatInfo_1409b4050 { char pad00[0x48]; uint32_t flags; };

class CombatController
{
public:
    char pad00[0x58];
    CombatInfo_1409b4050* pInfo;    // 0x58

    bool CombatEventSource_NotifyInternal(const CombatMovementRequestEvent& arEvent) throw();
};

class Actor
{
public:
    char pad00[0x328];
    CombatController* pCombatController;   // 0x328
};

extern uint32_t DAT_145a5c828;

namespace CombatSharedPath
{
    bool SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest);
}

// src: PC_PDB_2019 0x1409b4050
bool CombatSharedPath::SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest)
{
    CombatController* pController = arPartner.pCombatController;
    return !((DAT_145a5c828 & pController->pInfo->flags) > 0)
        && pController->CombatEventSource_NotifyInternal(CombatMovementRequestEvent(apMovementRequest))
        && apMovementRequest->GetPriority() != 3;
}
}   // namespace f4m_1409b4050

// @f4 0x1409b4240
// CombatSharedPath::CreatePartnerFollowPath   combatsharedpath.cpp:69
namespace f4m_1409b4250 {
class Actor;
class NiPoint3;
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3&, const BSPathingLocation&);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    char locationData[0x2b];
    unsigned char flags;
    int locationState;
};
struct PathRequest {
    char requestInfo[0x58];
    BSPathingLocation goal;
    char searchOptions[0xc8];
    float searchDistance;

    void SetGoal(const BSPathingLocation& location) {
        unsigned char savedFlags = goal.flags;
        goal = location;
        goal.flags = savedFlags;
    }
};
struct AvoidNode { float geometry[8];
    AvoidNode(const AvoidNode&); };
class CombatPath {
public:
    virtual void destroy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void finalize();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual PathRequest* request();
    void CombatPath_AddAvoidNode(const AvoidNode& node);
};
CombatPath* CombatPathUtilities_CreateFollowPath(Actor*, Actor*, float, int64_t);
AvoidNode CombatPathUtilities_CreateActorAvoidNode(const Actor&, float);
extern float DAT_1437218d8;
class CombatSharedPath {
public:
    static CombatPath* CreatePartnerFollowPath(Actor&, Actor&, const NiPoint3&, float);
};

// src: PC_PDB_2019 0x1409b4250
CombatPath* CombatSharedPath::CreatePartnerFollowPath(Actor& actor, Actor& partner,
    const NiPoint3& destination, float searchDistance) {
    CombatPath* path = CombatPathUtilities_CreateFollowPath(&partner, &actor, DAT_1437218d8, 0x16);
    path->CombatPath_AddAvoidNode(CombatPathUtilities_CreateActorAvoidNode(partner, FLT_MAX));
    path->request()->searchDistance = searchDistance;
    path->request()->SetGoal(BSPathingLocation(destination, path->request()->goal));
    path->finalize();
    return path;
}
}   // namespace f4m_1409b4250

// @f4 0x1409b49b0
// CombatEventSource::IsRegistered<CombatMovementRequestEvent const >   combatevent.inl:140
namespace f4m_1409b49c0 {
// CombatEventSource_IsRegistered: under the object's spin lock, looks up the entry for the key in CombatEventT_uiEventID and, when there is
// one, returns what IsInArray says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_uiEventID;

bool IsInArray(Value* value, Argument* argument);

struct LockedTable
{
    bool CombatEventSource_IsRegistered(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::CombatEventSource_IsRegistered(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray(value, argument);
    return result;
}
}   // namespace f4m_1409b49c0
