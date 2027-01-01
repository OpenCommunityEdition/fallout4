#include "f4_common.h"


// @f4 0x140612670
// TESResponse::GetSpeakerIdle   tesresponse.cpp:324
namespace f4m_140612680 {
// src: RTTI (class key)
class TESIdleForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the speaker-idle hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpeakerIdleEntry {
    const TESResponse* key;
    TESIdleForm* value;
    SpeakerIdleEntry* next;
};

// A hash table from response to speaker idle.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpeakerIdleMap {
    SpeakerIdleEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpeakerIdleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SpeakerIdleEntry* sentinel;
    uint64_t pad20;
    SpeakerIdleEntry* entries;
};

// The speaker idle of each response.  src: reasoned (read by GetSpeakerIdle)
extern SpeakerIdleMap DAT_143716308;
// The lock of the speaker idle table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db440;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    TESIdleForm* GetSpeakerIdle() const;
};

// The idle the speaker plays for this response, or none.  src: modding community (Buffout 4 PDB)
TESIdleForm* TESResponse::GetSpeakerIdle() const
{
    BSAutoReadLock locker(DAT_1459db440);
    TESIdleForm* result = 0;
    SpeakerIdleEntry* entry = DAT_143716308.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140612680

// @f4 0x140612890
// TESResponse::GetListenerIdle   tesresponse.cpp:347
namespace f4m_1406128a0 {
// src: RTTI (class key)
class TESIdleForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the listener-idle hash table.  src: reasoned (key, value, next: 24 bytes)
struct ListenerIdleEntry {
    const TESResponse* key;
    TESIdleForm* value;
    ListenerIdleEntry* next;
};

// A hash table from response to listener idle.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ListenerIdleMap {
    ListenerIdleEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ListenerIdleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ListenerIdleEntry* sentinel;
    uint64_t pad20;
    ListenerIdleEntry* entries;
};

// The listener idle of each response.  src: reasoned (read by GetListenerIdle)
extern ListenerIdleMap DAT_143716338;
// The lock of the listener idle table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db448;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    TESIdleForm* GetListenerIdle() const;
};

// The idle the listener plays for this response, or none.  src: modding community (Buffout 4 PDB)
TESIdleForm* TESResponse::GetListenerIdle() const
{
    BSAutoReadLock locker(DAT_1459db448);
    TESIdleForm* result = 0;
    ListenerIdleEntry* entry = DAT_143716338.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1406128a0

// @f4 0x140612ab0
// TESResponse::GetVoiceSound   tesresponse.cpp:370
namespace f4m_140612ac0 {
// src: RTTI (class key)
class BGSSoundDescriptorForm;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the voice-sound hash table.  src: reasoned (key, value, next: 24 bytes)
struct VoiceSoundEntry {
    const TESResponse* key;
    BGSSoundDescriptorForm* value;
    VoiceSoundEntry* next;
};

// A hash table from response to voice sound.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct VoiceSoundMap {
    VoiceSoundEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        VoiceSoundEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    VoiceSoundEntry* sentinel;
    uint64_t pad20;
    VoiceSoundEntry* entries;
};

// The voice sound of each response.  src: reasoned (read by GetVoiceSound)
extern VoiceSoundMap DAT_143716368;
// The lock of the voice sound table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db450;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    BGSSoundDescriptorForm* GetVoiceSound() const;
};

// The sound played as this response's voice, or none.  src: modding community (Buffout 4 PDB)
BGSSoundDescriptorForm* TESResponse::GetVoiceSound() const
{
    BSAutoReadLock locker(DAT_1459db450);
    BGSSoundDescriptorForm* result = 0;
    VoiceSoundEntry* entry = DAT_143716368.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140612ac0

// @f4 0x140612d30
// TESResponse::GetCameraPath   tesresponse.cpp:217
namespace f4m_140612d40 {
// src: RTTI (class key)
class BGSCameraPath;
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-path hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraPathEntry {
    const TESResponse* key;
    BGSCameraPath* value;
    CameraPathEntry* next;
};

// A hash table from response to camera path.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraPathMap {
    CameraPathEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraPathEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraPathEntry* sentinel;
    uint64_t pad20;
    CameraPathEntry* entries;
};

// The camera path of each response.  src: reasoned (read by GetCameraPath)
extern CameraPathMap DAT_143716248;
// The lock of the camera path table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db420;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    BGSCameraPath* GetCameraPath() const;
};

// The camera path used for this response, or none.  src: modding community (Buffout 4 PDB)
BGSCameraPath* TESResponse::GetCameraPath() const
{
    BSAutoReadLock locker(DAT_1459db420);
    BGSCameraPath* result = 0;
    CameraPathEntry* entry = DAT_143716248.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140612d40

// @f4 0x140612f50
// TESResponse::GetCameraTargetAlias   tesresponse.cpp:264
namespace f4m_140612f60 {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-target-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraTargetAliasEntry {
    const TESResponse* key;
    uint32_t value;
    CameraTargetAliasEntry* next;
};

// A hash table from response to camera target alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraTargetAliasMap {
    CameraTargetAliasEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraTargetAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraTargetAliasEntry* sentinel;
    uint64_t pad20;
    CameraTargetAliasEntry* entries;
};

// The camera target alias of each response.  src: reasoned (read by GetCameraTargetAlias)
extern CameraTargetAliasMap DAT_1437162a8;
// The lock of the camera target alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db430;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    uint32_t GetCameraTargetAlias() const;
};

// The camera target alias of this response, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESResponse::GetCameraTargetAlias() const
{
    BSAutoReadLock locker(DAT_1459db430);
    uint32_t result = 0xFFFFFFFF;
    CameraTargetAliasEntry* entry = DAT_1437162a8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140612f60

// @f4 0x140613170
// TESResponse::GetCameraLocationAlias   tesresponse.cpp:287
namespace f4m_140613180 {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the camera-location-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraLocationAliasEntry {
    const TESResponse* key;
    uint32_t value;
    CameraLocationAliasEntry* next;
};

// A hash table from response to camera location alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraLocationAliasMap {
    CameraLocationAliasEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraLocationAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CameraLocationAliasEntry* sentinel;
    uint64_t pad20;
    CameraLocationAliasEntry* entries;
};

// The camera location alias of each response.  src: reasoned (read by GetCameraLocationAlias)
extern CameraLocationAliasMap DAT_1437162d8;
// The lock of the camera location alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db438;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    uint32_t GetCameraLocationAlias() const;
};

// The camera location alias of this response, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESResponse::GetCameraLocationAlias() const
{
    BSAutoReadLock locker(DAT_1459db438);
    uint32_t result = 0xFFFFFFFF;
    CameraLocationAliasEntry* entry = DAT_1437162d8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140613180

// @f4 0x140613390
// TESResponse::GetStopOnSceneEnd   tesresponse.cpp:241
namespace f4m_1406133a0 {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the stop-on-scene-end hash table.  src: reasoned (key, value, next: 24 bytes)
struct StopOnSceneEndEntry {
    const TESResponse* key;
    bool value;
    StopOnSceneEndEntry* next;
};

// A hash table from response to stop on scene end.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct StopOnSceneEndMap {
    StopOnSceneEndEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        StopOnSceneEndEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    StopOnSceneEndEntry* sentinel;
    uint64_t pad20;
    StopOnSceneEndEntry* entries;
};

// The stop on scene end of each response.  src: reasoned (read by GetStopOnSceneEnd)
extern StopOnSceneEndMap DAT_143716278;
// The lock of the stop on scene end table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db428;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    bool GetStopOnSceneEnd() const;
};

// The stop on scene end of this response.  src: modding community (Buffout 4 PDB)
bool TESResponse::GetStopOnSceneEnd() const
{
    BSAutoReadLock locker(DAT_1459db428);
    bool result = false;
    StopOnSceneEndEntry* entry = DAT_143716278.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1406133a0
