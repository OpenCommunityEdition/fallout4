#pragma once
#include "bsresource/bsresourceutil.h"


namespace LipSynchAnimDB {

namespace `anonymous-namespace' {

class NameContext : public BSResource::NameContext {
    NameContext(const LipSynchAnimDB::`anonymous-namespace'::NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    LipSynchAnimDB::`anonymous-namespace'::NameContext & operator=(const LipSynchAnimDB::`anonymous-namespace'::NameContext &);
};

}  // namespace `anonymous-namespace'

}  // namespace LipSynchAnimDB
