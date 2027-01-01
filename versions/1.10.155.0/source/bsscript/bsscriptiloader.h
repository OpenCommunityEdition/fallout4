#pragma once
#include "bssystem/bstsmartpointer.h"

namespace BSScript {
class IStore;
struct ILoader;
}

namespace BSScript {
namespace UnlinkedTypes {
struct Object;
}}

namespace BSScript {

struct ILoader {
    virtual ~ILoader() {}
    virtual ILoader *Clone() const = 0;
    virtual void SetScriptStore(const BSTSmartPointer<IStore> &) = 0;
    virtual bool GetClass(const char *, UnlinkedTypes::Object &) = 0;
};

}  // namespace BSScript
