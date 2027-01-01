#pragma once
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

namespace Json { class Value; }

namespace {

class SoundCatSerializer : public JSONSerializerBase<SoundCatSerializer, BGSSoundCategory, (ENUM_FORM_ID)134> {
public:
    void DoApplyValues(BGSSoundCategory *, const Json::Value &);
    void DoCollectValues(const BGSSoundCategory *, Json::Value &);
};

}  // namespace
