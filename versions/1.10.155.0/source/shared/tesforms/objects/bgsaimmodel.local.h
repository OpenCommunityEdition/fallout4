#pragma once
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/objects/bgsaimmodel.h"

namespace Json { class Value; }

namespace {

class BGSAimModelSerializer : public JSONSerializerBase<BGSAimModelSerializer, BGSAimModel, (ENUM_FORM_ID)141> {
public:
    BGSAimModelSerializer();
    void DoApplyValues(BGSAimModel *, const Json::Value &);
    void DoCollectValues(const BGSAimModel *, Json::Value &);
    virtual void CollectMetaData(Json::Value &);
};

}  // namespace
