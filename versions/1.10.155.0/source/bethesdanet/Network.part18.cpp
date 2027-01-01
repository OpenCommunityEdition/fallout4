#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <thread>
#include <chrono>

// @f4 0x1425f4280
// ?GetConnectionProvider@Network@bnet@@QEBAAEBVIHttpConnectionProvider@2@K@Z
namespace f4m_1425f4290 {
// src: reasoned names from the identifier lookup and fallback.
struct EntryIdentifier
{
    std::aligned_storage<sizeof(uint32_t), 4>::type valueStorage;
    bool present;

    ~EntryIdentifier() { present = false; }

    bool operator==(uint32_t identifier) const
    {
        return present ? *reinterpret_cast<const uint32_t*>(&valueStorage) == identifier : false;
    }
};

struct EntryPayload;

struct LookupEntry
{
    std::aligned_storage<0x178, 8>::type metadata;
    std::aligned_storage<0xD418, 8>::type payload;

    EntryIdentifier bnet_NetworkLoop_GetThreadId() const;
};

struct EntryCatalog
{
    std::aligned_storage<0x1A5A0, 8>::type catalogState;
    size_t entryCount;
    LookupEntry* entries;

    EntryPayload* bnet_Network_GetConnectionProvider(uint32_t identifier);
};

void bnet_Logger_Log(int level, const char* message);

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_14304cca0[];

// src: reasoned identifier lookup with first-entry fallback.
EntryPayload* EntryCatalog::bnet_Network_GetConnectionProvider(uint32_t identifier)
{
    LookupEntry* entry = entries;
    LookupEntry* end = entry + entryCount;
    for (; entry != end; ++entry) {
        if (entry->bnet_NetworkLoop_GetThreadId() == identifier) {
            return entry ? reinterpret_cast<EntryPayload*>(&entry->payload) : nullptr;
        }
    }

    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log(5, DAT_14304cca0);

    LookupEntry* fallback = entries;
    return fallback ? reinterpret_cast<EntryPayload*>(&fallback->payload) : nullptr;
}
}   // namespace f4m_1425f4290
