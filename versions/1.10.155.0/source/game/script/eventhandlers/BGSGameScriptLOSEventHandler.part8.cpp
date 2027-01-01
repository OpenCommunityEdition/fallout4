#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"

// @f4 0x141333650
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2dc86873b3fb0aee08a7dbf5e76b000a> >   bstarray.h:614
namespace f4m_141333660 {
struct EventString {
  const char *value;
  void BSFixedString_op_assign(const EventString &other);
};

struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  EventString firstName, secondName;
  void setNames(const EventString &first, const EventString &second) {
    firstName.BSFixedString_op_assign(first);
    secondName.BSFixedString_op_assign(second);
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  const EventString &firstName, &secondName;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 1) {
        entry->state = visible;
        entry->setNames(firstName, secondName);
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_2(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333660

// @f4 0x141333a60
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_c89ef14ccbdf47225fb7e236ce6d7dc8> >   bstarray.h:614
namespace f4m_141333a70 {
struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 0) {
        entry->state = visible;
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_3(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333a70
