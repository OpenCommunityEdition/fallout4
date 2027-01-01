#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140a2c760
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a2c770 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDEnemyHealthDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDEnemyHealthDisplayEvent: a string, two 32-bit values and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, two dwords and three bytes)
struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    uint32_t pad08;
    uint32_t pad0C;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDEnemyHealthDisplayEvent> {
    typedef HUDEnemyHealthDisplayData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTEventValueData(BSTEventValueData& other);

        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();


    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Copies the value (when there is one) and the received flag.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTEventValueData& other)
    : optionalValue(other.optionalValue), eventReceived(other.eventReceived)
{
}
}   // namespace f4m_140a2c770
