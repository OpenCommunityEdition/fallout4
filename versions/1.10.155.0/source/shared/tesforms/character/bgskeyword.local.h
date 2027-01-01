#pragma once
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/character/bgskeyword.h"

namespace Json { class Value; }

namespace {

class BGSKeywordSerializer : public JSONSerializerBase<BGSKeywordSerializer, BGSKeyword, (ENUM_FORM_ID)4> {
public:
    BGSKeywordSerializer();
    void DoApplyValues(BGSKeyword *, const Json::Value &);
    void DoCollectValues(const BGSKeyword *, Json::Value &);
    virtual void CollectMetaData(Json::Value &);
};

}  // namespace
