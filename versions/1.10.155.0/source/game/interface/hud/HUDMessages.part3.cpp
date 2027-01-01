#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a41730
// BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a41740 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct NameInfo {
    NameInfo(const NameInfo& other) : name(other.name), alias(other.alias), first(other.first), second(other.second), third(other.third) {}

    BSFixedString name;
    BSFixedString alias;
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// An optional value.
template <class T>
struct Optional {
    Optional(const Optional& other) : hasValue(false) {
        if (other.hasValue) {
            new (storage) T(*reinterpret_cast<const T*>(other.storage));
            hasValue = true;
        }
    }

    union {
        char storage[sizeof(T)];
        void* align;
    };
    bool hasValue;
};

struct NameRecord {
    NameRecord(const NameRecord& other);

    Optional<NameInfo> info;
    bool flag;
};

NameRecord::NameRecord(const NameRecord& other) : info(other.info), flag(other.flag) {
}
}   // namespace f4m_140a41740
