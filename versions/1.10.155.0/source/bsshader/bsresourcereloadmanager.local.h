#pragma once
#include "bsresource/bsresourceutil.h"

namespace `anonymous-namespace' {

class MaterialNameContext : public BSResource::NameContext {
public:
    MaterialNameContext(const char *);
    ~MaterialNameContext();
};

}  // namespace `anonymous-namespace'
