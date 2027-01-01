#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkptrandint.h"

class hkBool;
struct hkSignal;
struct hkSlot;

struct hkSlot {
    typedef hkPtrAndInt<hkSlot, unsigned int, 3> SlotList;
    virtual ~hkSlot();
    virtual unsigned int matchMethod(const void *, int) const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSlot);
    hkSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &slots, void *object, const char *name);
    void unsubscribe();
    unsigned int hasNoSubscription() const;
    hkSlot *getNext() const;
    const char *getName() const;
    hkPtrAndInt<hkSlot, unsigned int, 3> m_next;
    void *m_object;
};

struct hkSignal {
    typedef hkPtrAndInt<hkSlot, unsigned int, 3> SlotList;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSignal);
private:
    hkSignal(const hkSignal &);
public:
    hkSignal(const char *);
    ~hkSignal();
    const char *getName() const;
    hkSlot *getSlots() const;
    bool hasSubscriptions();
    int getNumSubscriptions() const;
    void unsubscribeAll(void *);
    hkBool unsubscribeInternal(void *, const void *, int);
    hkSlot *find(void *, const void *, int);
    void printReport() const;
    void destroy();
    void reset();
    static void beginTrack(hkSignal *);
    static void endTrack(hkSignal *);
private:
    void operator==(const hkSignal &);
public:
    hkPtrAndInt<hkSlot, unsigned int, 3> m_slots;
};
