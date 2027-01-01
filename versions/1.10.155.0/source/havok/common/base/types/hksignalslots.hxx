#ifndef HK_SIGNAL
#include "havok/common/base/types/hksignalslots.h"
#else

HK_SIGNAL_TEMPLATE
struct HK_SIGNAL : public hkSignal {
    struct Slot : public hkSlot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Slot);

        template <class C>
        Slot(hkSlot::SlotList &slots, C *object, const char *name) : hkSlot(slots, object, name) {}
        virtual void call(HK_SIGNAL_TYPES) = 0;
        virtual ~Slot() {}
    };

    // Calls a function.
    template <class M>
    struct GlobalSlot : public Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GlobalSlot);
        GlobalSlot(hkSlot::SlotList &slots, M method, const char *name) : Slot(slots, static_cast<void *>(0), name), m_method(method) {}
        virtual void call(HK_SIGNAL_PARAMETERS) { (*m_method)(HK_SIGNAL_ARGUMENTS); }

        virtual unsigned int matchMethod(const void *methodData, int methodLength) const {
            return methodLength == sizeof(M) && *static_cast<const M *>(methodData) == m_method;
        }

        M m_method;
    };

    // Calls a member function of an object.
    template <class C, class M>
    struct MemberSlot : public Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberSlot);
        MemberSlot(hkSlot::SlotList &slots, C *object, M method, const char *name)
            : Slot(slots, static_cast<void *>(object), name), m_method(method) {}
        virtual void call(HK_SIGNAL_PARAMETERS) { (static_cast<C *>(this->m_object)->*m_method)(HK_SIGNAL_ARGUMENTS); }

        virtual unsigned int matchMethod(const void *methodData, int methodLength) const {
            return methodLength == sizeof(M) && *static_cast<const M *>(methodData) == m_method;
        }

        M m_method;
    };

    HK_SIGNAL(const char *name) : hkSignal(name) {}

    template <class M>
    Slot *subscribe(M method, const char *name) {
        return new GlobalSlot<M>(m_slots, method, name);
    }

    template <class C, class M>
    bool hasSubscription(C *object, M method) {
        return find(object, &method, sizeof(M)) != 0;
    }

    template <class C, class M>
    Slot *subscribe(C *object, M method, const char *name) {
        return new MemberSlot<C, M>(m_slots, object, method, name);
    }

    template <class C, class M>
    hkBool unsubscribe(C *object, M method) {
        return unsubscribeInternal(object, &method, sizeof(M));
    }

    template <class M>
    hkBool unsubscribe(M method) {
        return unsubscribeInternal(0, &method, sizeof(M));
    }

    void fire(HK_SIGNAL_PARAMETERS) { _fire(HK_SIGNAL_ARGUMENTS); }

    __forceinline void _fire(HK_SIGNAL_PARAMETERS) {
        m_slots.setInt(1);
        hkSlot::SlotList *previous = &m_slots;
        hkSlot *slot = getSlots();
        while (slot) {
            hkSlot *next = slot->getNext();
            if (slot->hasNoSubscription()) {
                delete slot;
                previous->setPtr(next);
            } else {
                static_cast<Slot *>(slot)->call(HK_SIGNAL_ARGUMENTS);
                // the call may have ended the subscription
                if (slot->hasNoSubscription()) {
                    delete slot;
                    previous->setPtr(next);
                } else {
                    previous = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots.setInt(0);
    }
};

#undef HK_SIGNAL
#undef HK_SIGNAL_TEMPLATE
#undef HK_SIGNAL_TYPES
#undef HK_SIGNAL_PARAMETERS
#undef HK_SIGNAL_ARGUMENTS

#endif
