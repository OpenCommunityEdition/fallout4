#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceutil.h"

class NiNode;
template <class T> class NiPointer;

namespace TESModelDB {

namespace {

class NameContext : public BSResource::NameContext {
    NameContext(const NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    NameContext &operator=(const NameContext &);
};

class TESProcessor : public BSModelDB::BSModelProcessor {
protected:
    virtual void PostCreate(const BSModelDB::DBTraits::ArgsType &, const char *, NiPointer<NiNode> &, unsigned int &);
};

}

}  // namespace TESModelDB
