#pragma once
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/objects/bgsexplosion.h"

namespace Json { class Value; }

namespace {

class ExplosionSerializer : public JSONSerializerBase<ExplosionSerializer, BGSExplosion, (ENUM_FORM_ID)90> {
public:
    void DoApplyValues(BGSExplosion *, const Json::Value &);
    void DoCollectValues(const BGSExplosion *, Json::Value &);
};

}  // namespace
