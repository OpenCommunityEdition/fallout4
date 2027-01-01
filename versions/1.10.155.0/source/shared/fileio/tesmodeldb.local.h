#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceutil.h"

class NiNode;
template <class T> class NiPointer;

namespace TESModelDB {

namespace `anonymous-namespace' {

class NameContext : public BSResource::NameContext {
    NameContext(const TESModelDB::`anonymous-namespace'::NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    TESModelDB::`anonymous-namespace'::NameContext & operator=(const TESModelDB::`anonymous-namespace'::NameContext &);
};

class TESProcessor : public BSModelDB::BSModelProcessor {
protected:
    virtual void PostCreate(const BSModelDB::DBTraits::ArgsType &, const char *, NiPointer<NiNode> &, unsigned int &);
};

}  // namespace `anonymous-namespace'

}  // namespace TESModelDB
