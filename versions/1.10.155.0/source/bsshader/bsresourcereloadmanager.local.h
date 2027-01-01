#pragma once
#include "bsresource/bsresourceutil.h"

namespace {

class MaterialNameContext : public BSResource::NameContext {
public:
    MaterialNameContext(const char *);
    ~MaterialNameContext();
};

}  // namespace
