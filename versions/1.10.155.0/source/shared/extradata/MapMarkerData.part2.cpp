#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x1400de9f0
// MapMarkerData::SetLocationName   mapmarkerdata.cpp:233
namespace f4m_1400de9f0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BGSLocalizedString {
public:
    // BGSLocalizedString::SetString(char*)  // src: modding community (Buffout 4 PDB)
    void BGSLocalizedString_SetString(char* value);
};

// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetLocationName(char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetLocationName(char* value)
{
    MemoryContextScope context(98);
    bGSLocalizedString.BGSLocalizedString_SetString(value);
}
}   // namespace f4m_1400de9f0
