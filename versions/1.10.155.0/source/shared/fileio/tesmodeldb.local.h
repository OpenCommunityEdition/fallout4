#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceutil.h"

class NiNode;
template <class T> class NiPointer;

namespace TESModelDB {

namespace {

class NameContext : public BSResource::NameContext {
    NameContext(const TESModelDB::NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    TESModelDB::NameContext &operator=(const TESModelDB::NameContext &);
};

class TESProcessor : public BSModelDB::BSModelProcessor {
protected:
    virtual void PostCreate(const BSModelDB::DBTraits::ArgsType &, const char *, NiPointer<NiNode> &, unsigned int &);
};

}

}  // namespace TESModelDB
