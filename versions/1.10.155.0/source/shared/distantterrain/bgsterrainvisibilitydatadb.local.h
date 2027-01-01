#pragma once
#include "bsresource/bsresourceutil.h"


namespace BGSTerrainVisibilityDataDB {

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

}  // namespace BGSTerrainVisibilityDataDB
