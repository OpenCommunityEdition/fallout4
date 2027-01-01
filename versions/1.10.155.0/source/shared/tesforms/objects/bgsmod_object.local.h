#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/objects/bgsmod_object.h"

class BGSKeyword;
class TESForm;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace Json { class Value; }

namespace {

class BGSMod_ObjectSerializer : public JSONSerializerBase<BGSMod_ObjectSerializer, BGSMod::Attachment::Mod, (ENUM_FORM_ID)144> {
public:
    BGSMod_ObjectSerializer();
    void DoApplyValues(BGSMod::Attachment::Mod *, const Json::Value &);
    void DoCollectValues(const BGSMod::Attachment::Mod *, Json::Value &);
    virtual void CollectMetaData(Json::Value &);
};

struct ModWhichIsAParentAtCollector {
    ModWhichIsAParentAtCollector(int (*)(const char *, ...), TESForm *);
    BSContainer::ForEachResult operator()(const TESForm *);
    int (*hPrintf)(const char *, ...);
    BGSKeyword *pParentKeyword;
    bool bFirst;
};

struct GetFormsWithAttachParentsFunctor {
    GetFormsWithAttachParentsFunctor(const GetFormsWithAttachParentsFunctor &);
    GetFormsWithAttachParentsFunctor(BSScrapArray<const TESForm *> &);
    BSContainer::ForEachResult operator()(const TESForm *);
    GetFormsWithAttachParentsFunctor &operator=(const GetFormsWithAttachParentsFunctor &);
    BSScrapArray<const TESForm *> &rArrayToFillA;
};

}  // namespace
