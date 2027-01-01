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

// @f4 0x1406145f0
// TESFile::GetChunkDataStructStream<RESPONSE_DATA_FILE>   tesfile.h:638
namespace f4m_140614600 {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer_140614600
{
    VersionedBuffer_140614600(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource_140614600
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData(SaveSource_140614600* a_source, void* a_data, uint32_t a_size);
void RESPONSE_DATA_FILE_LoadFrom(void* a_target, VersionedBuffer_140614600* a_buffer);

bool TESFile_GetChunkDataStructStream(SaveSource_140614600* a_source, void* a_target)
{
    VersionedBuffer_140614600 buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        RESPONSE_DATA_FILE_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace f4m_140614600
