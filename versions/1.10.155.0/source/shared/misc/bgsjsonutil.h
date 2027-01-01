#pragma once
#include "bscore/bsassert.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

// Only the beta reads and writes forms as JSON.
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\world\\../../misc/BGSJSONUtil.h"

class IJSONSerializer {
public:
    IJSONSerializer(bool abSupportsMetaData) : bSupportsMetaData(abSupportsMetaData) {}
    IJSONSerializer();
    virtual ~IJSONSerializer();
    virtual void ApplyValues(TESForm *, const Json::Value &) = 0;
    virtual void CollectValues(const TESForm *, Json::Value &) = 0;
    virtual void CollectMetaData(Json::Value &arRoot);
    bool QSupportsMetaData() const { return bSupportsMetaData; }

protected:
    static void Register(ENUM_FORM_ID aFormType, IJSONSerializer *apFunc);
    static void UnRegisterForType(ENUM_FORM_ID aFormType);

    bool bSupportsMetaData;
};

// T has DoApplyValues and DoCollectValues for the forms of class FormT.
template <class T, class FormT, ENUM_FORM_ID FormType>
class JSONSerializerBase : public IJSONSerializer {
    JSONSerializerBase(const JSONSerializerBase<T, FormT, FormType> &);
    const JSONSerializerBase<T, FormT, FormType> &operator=(const JSONSerializerBase<T, FormT, FormType> &);

public:
    JSONSerializerBase(bool abSupportsMetaData) : IJSONSerializer(abSupportsMetaData) { Register(FormType, this); }
    virtual ~JSONSerializerBase() { UnRegisterForType(FormType); }
    virtual void ApplyValues(TESForm *apForm, const Json::Value &arRoot) {
        if (apForm)
            static_cast<T *>(this)->DoApplyValues(static_cast<FormT *>(apForm), arRoot);
    }
    virtual void CollectValues(const TESForm *apForm, Json::Value &arRoot) {
        if (apForm)
            static_cast<T *>(this)->DoCollectValues(static_cast<const FormT *>(apForm), arRoot);
    }
};

namespace BGSJSONUtil {

template <class T>
void ValueFromArray(Json::Value &arValue, const T *apIn, unsigned int auiSize) {
    arValue.resize(auiSize);
    for (unsigned int i = 0; i < auiSize; ++i)
        arValue[i] = Json::Value(apIn[i]);
}

template <class T>
struct Extractor;

template <>
struct Extractor<unsigned int> {
    unsigned int operator()(const Json::Value &arValue) { return arValue.asUInt(); }
};

template <>
struct Extractor<unsigned char> {
    unsigned char operator()(const Json::Value &arValue) { return arValue.asUInt(); }
};

template <>
struct Extractor<float> {
    float operator()(const Json::Value &arValue) { return arValue.asFloat(); }
};

template <class T>
void ArrayFromValue(const Json::Value &arValue, T *apOut, unsigned int auiSize) {
    BSASSERT(145, arValue.size() == auiSize, "Attempting to deserialize array of incorrect size.");
    if (arValue.size() == auiSize) {
        for (unsigned int i = 0; i < auiSize; ++i)
            apOut[i] = Extractor<T>()(arValue[i]);
    }
}

}  // namespace BGSJSONUtil

#ifdef BETAVERSION
namespace BGSJSONUtil {

struct Init {
    typedef void (*MessageHandler)(const char *);
    Init();
    void (*pMessageHandler)(const char *);
};

}  // namespace BGSJSONUtil
#endif
