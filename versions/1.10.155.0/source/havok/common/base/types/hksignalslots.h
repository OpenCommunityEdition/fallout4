#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkptrandint.h"

// Something that waits for a signal. The slots of a signal are a list; the number in the pointer to the next one says that a slot
// has been unsubscribed and goes when the signal is fired next.
struct hkSlot {
    typedef hkPtrAndInt<hkSlot, unsigned int, 3> SlotList;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSlot);
    virtual ~hkSlot() {}
    virtual unsigned int matchMethod(const void *methodData, int methodLength) const = 0;

    hkSlot(SlotList &slots, void *object, const char *) : m_next(slots.getPtr(), 0), m_object(object) { slots.setPtr(this); }
    void unsubscribe() { m_next.setInt(1); }
    unsigned int hasNoSubscription() const { return m_next.getInt(); }
    hkSlot *getNext() const { return m_next.getPtr(); }
    const char *getName() const { return "Unnamed"; }
    SlotList m_next;
    void *m_object;
};

struct hkSignal {
    typedef hkSlot::SlotList SlotList;

private:
    hkSignal(const hkSignal &);

public:
    hkSignal(const char *) {}
    ~hkSignal() { destroy(); }
    const char *getName() const { return "Unnamed"; }
    hkSlot *getSlots() const { return m_slots.getPtr(); }
    bool hasSubscriptions() { return getSlots() != 0; }
    int getNumSubscriptions() const;
    void unsubscribeAll(void *object);
    hkBool unsubscribeInternal(void *object, const void *methodData, int methodLength);
    hkSlot *find(void *object, const void *methodData, int methodLength);
    void printReport() const;
    void destroy();
    void reset();
    static void beginTrack(hkSignal *) {}
    static void endTrack(hkSignal *) {}

private:
    void operator==(const hkSignal &);

public:
    SlotList m_slots;
};

// hkSignal0 to hkSignal3: one text for every number of arguments.
#define HK_SIGNAL hkSignal0
#define HK_SIGNAL_TEMPLATE
#define HK_SIGNAL_TYPES 
#define HK_SIGNAL_PARAMETERS 
#define HK_SIGNAL_ARGUMENTS 
#include "havok/common/base/types/hksignalslots.hxx"

#define HK_SIGNAL hkSignal1
#define HK_SIGNAL_TEMPLATE template <class T1>
#define HK_SIGNAL_TYPES T1
#define HK_SIGNAL_PARAMETERS T1 p0
#define HK_SIGNAL_ARGUMENTS p0
#include "havok/common/base/types/hksignalslots.hxx"

#define HK_SIGNAL hkSignal2
#define HK_SIGNAL_TEMPLATE template <class T1, class T2>
#define HK_SIGNAL_TYPES T1, T2
#define HK_SIGNAL_PARAMETERS T1 p0, T2 p1
#define HK_SIGNAL_ARGUMENTS p0, p1
#include "havok/common/base/types/hksignalslots.hxx"

#define HK_SIGNAL hkSignal3
#define HK_SIGNAL_TEMPLATE template <class T1, class T2, class T3>
#define HK_SIGNAL_TYPES T1, T2, T3
#define HK_SIGNAL_PARAMETERS T1 p0, T2 p1, T3 p2
#define HK_SIGNAL_ARGUMENTS p0, p1, p2
#include "havok/common/base/types/hksignalslots.hxx"
