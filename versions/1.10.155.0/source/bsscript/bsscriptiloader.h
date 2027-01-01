#pragma once

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IStore; struct ILoader; }
namespace BSScript { namespace UnlinkedTypes { struct Object; }}

namespace BSScript {

struct ILoader {
    virtual ~ILoader() {}
    virtual ILoader *Clone() const = 0;
    virtual void SetScriptStore(const BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetClass(const char *, UnlinkedTypes::Object &) = 0;
};

}  // namespace BSScript
