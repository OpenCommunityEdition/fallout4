#pragma once
#include "bsresource/bsresourceutil.h"


namespace LipSynchAnimDB {

namespace {

class NameContext : public BSResource::NameContext {
    NameContext(const NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    NameContext & operator=(const NameContext &);
};

}  // namespace

}  // namespace LipSynchAnimDB
