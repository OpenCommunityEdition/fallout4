#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da4a0
// BSPlatform::BSCoreServicesManager::GetMOTDCached   bscoreservicesmanager.cpp:222
namespace f4m_1425da4b0 {
extern "C" void BSStringT_Set(void* logger, const char* text, int32_t level);
extern "C" const char DAT_142c4bb83[];

// A record whose enabled flag decides whether a name is reported.  src: reasoned name.
struct ReportRecord {
    uint32_t identity;   // +0x00
    uint32_t flags;      // +0x04
    uint16_t slot;       // +0x08
    uint8_t enabled;     // +0x0a
};

// The source of a report: the record to inspect and an optional name.  src: reasoned name.
struct ReportSource {
    ReportRecord* record;   // +0x00
    uint64_t reserved;      // +0x08
    const char* name;       // +0x10
};

// Reports the source name through the logger, or a dot when no name is given.  src: reasoned name.
extern "C" int32_t BSPlatform_BSCoreServicesManager_GetMOTDCached(ReportSource* source, void* logger)
{
    const char* label = DAT_142c4bb83;
    BSStringT_Set(logger, label, 0);

    ReportRecord* record = source->record;
    if (record == nullptr || record->enabled == 0)
        return 6;

    if (source->name != nullptr)
        label = source->name;
    BSStringT_Set(logger, label, 0);
    return 0;
}
}   // namespace f4m_1425da4b0
