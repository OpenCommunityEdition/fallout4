#pragma once
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "shared/tesforms/objects/bgsmod_property.h"

#undef BS_FILE
#ifdef BS_ALT_BGSMOD_BRIDGE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\character\\../Objects/BGSMod_Bridge.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\objects\\BGSMod_Bridge.h"
#endif

class BGSObjectInstanceExtra;
class GameSettingCollection;
class TBO_InstanceData;
class TESBoundObject;
template <class T> class SettingT;
namespace BGSMod { namespace Filter { class Value; }}
namespace BGSMod { namespace Property { class Mod; }}

namespace BGSMod {

namespace Property {

class BridgeI {
public:
    virtual unsigned int GetPropertyCount() const = 0;
    virtual unsigned int GetPropertyIndex(const char *) const = 0;
    virtual const char *GetPropertyName(unsigned int) const = 0;
    virtual const char *GetPropertyDisplayName(unsigned int) const = 0;
    virtual const SettingT<GameSettingCollection> *GetPropertyDisplayNameGS(unsigned int) const = 0;
    virtual float GetPropertyDisplayScale(unsigned int) const = 0;
    virtual bool GetPropertyHigherIsBad(unsigned int) const = 0;
    virtual const char *GetViewablePropertyName(unsigned int) const = 0;
    virtual void ApplyMods(void *, const BGSObjectInstanceExtra &, const TESBoundObject *) const = 0;
    virtual void ApplyMods(void *, const BGSMod::Property::Mod *, const TESBoundObject *, unsigned int) const = 0;
    virtual bool GetPropertyValue(unsigned int, const TBO_InstanceData &, BGSMod::Filter::Value &) const = 0;
    bool Compare(unsigned int auiProperty, const TBO_InstanceData *apInstanceMin, const BGSMod::Filter::Value *apItemA) const;
};

template <class T>
class Bridge : public BGSMod::Property::BridgeI {
public:
    class Entry {
    public:
        typedef void (*PropSetFunc)(T &, const BGSMod::Property::Mod &, const TESBoundObject *, unsigned char);
        typedef bool (*PropGetFunc)(const T &, BGSMod::Filter::Value &);
        Entry(const char *apName, SettingT<GameSettingCollection> *apDisplayName, SettingT<GameSettingCollection> *apDisplayScale,
              PropSetFunc apSetFunc, PropGetFunc apGetFunc, bool abHigherIsBad)
            : pSetFunc(apSetFunc), pGetFunc(apGetFunc), pName(apName), pDisplayName(apDisplayName), pDisplayScale(apDisplayScale),
              bHigherIsBad(abHigherIsBad) {}
        const char *QName() const { return pName; }
        const char *QDisplayName() const { return pDisplayName ? pDisplayName->String() : 0; }
        const SettingT<GameSettingCollection> *QDisplayNameGS() const { return pDisplayName; }
        float QDisplayScale() const { return pDisplayScale ? pDisplayScale->Float() : 1.0f; }
        bool QHigherIsBad() const { return bHigherIsBad; }
        bool operator()(const T &arData, BGSMod::Filter::Value &arDest) const {
            bool bres = pGetFunc != 0;
            if (bres)
                bres = pGetFunc(arData, arDest);
            return bres;
        }
        void operator()(T &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) const {
#ifdef BETAVERSION
            if (!arMod.TestType(pName))
                return;
#endif
            if (pSetFunc)
                pSetFunc(arData, arMod, apObj, acRank);
        }
        bool operator==(const char *apName) const { return pName && apName ? _stricmp(pName, apName) == 0 : false; }
    private:
        void (*pSetFunc)(T &, const BGSMod::Property::Mod &, const TESBoundObject *, unsigned char);
        bool (*pGetFunc)(const T &, BGSMod::Filter::Value &);
        const char *pName;
        SettingT<GameSettingCollection> *pDisplayName;
        SettingT<GameSettingCollection> *pDisplayScale;
        bool bHigherIsBad;
    };
    virtual void ApplyMods(void *apData, const BGSMod::Property::Mod *aModA, const TESBoundObject *apObj, unsigned int auiCount) const {
        for (unsigned int i = 0; i < auiCount; ++i)
            DoApplyMod(apData, aModA[i], apObj, 1);
        if (apData)
            static_cast<T *>(apData)->PostApplyMods(apObj);
    }
    virtual void ApplyMods(void *apData, const BGSObjectInstanceExtra &arExtra, const TESBoundObject *apObj) const {
        arExtra.ForEachObjectModPropertyModAndRank(
            [&](const BGSMod::Attachment::Mod *apMod, const BGSMod::Property::Mod &arProp,
                unsigned char acRank) -> BSContainer::ForEachResult {
                if (!apMod || apMod->QTarget() == NO_FORM || apMod->QTarget() == uiTargetType)
                    DoApplyMod(apData, arProp, apObj, acRank);
                return BSContainer::Continue;
            },
            apObj, true);
        if (apData)
            static_cast<T *>(apData)->PostApplyMods(apObj);
    }
    virtual unsigned int GetPropertyCount() const { return uiProperties; }
    virtual unsigned int GetPropertyIndex(const char *apProperty) const {
        for (unsigned int I = 0; I < uiProperties; ++I) {
            if (PropertyA[I] == apProperty)
                return I;
        }
        return 0xFFFFFFFF;
    }
    virtual const char *GetPropertyName(unsigned int auiIndex) const {
        BSASSERT(168, auiIndex < uiProperties, "Index out of range.");
        return PropertyA[auiIndex].QName();
    }
    virtual const char *GetPropertyDisplayName(unsigned int auiIndex) const {
        BSASSERT(179, auiIndex < uiProperties, "Index out of range.");
        const char *pdisplayname = PropertyA[auiIndex].QDisplayName();
        if (pdisplayname && !*pdisplayname)
            pdisplayname = 0;
        return pdisplayname;
    }
    virtual const SettingT<GameSettingCollection> *GetPropertyDisplayNameGS(unsigned int auiIndex) const {
        BSASSERT(195, auiIndex < uiProperties, "Index out of range.");
        return PropertyA[auiIndex].QDisplayNameGS();
    }
    virtual float GetPropertyDisplayScale(unsigned int auiIndex) const {
        BSASSERT(207, auiIndex < uiProperties, "Index out of range.");
        return PropertyA[auiIndex].QDisplayScale();
    }
    virtual bool GetPropertyHigherIsBad(unsigned int auiIndex) const {
        BSASSERT(219, auiIndex < uiProperties, "Index out of range.");
        return PropertyA[auiIndex].QHigherIsBad();
    }
    // Without the letter that says what the property is.
    virtual const char *GetViewablePropertyName(unsigned int auiIndex) const {
        const char *pname = GetPropertyName(auiIndex);
        switch (*pname) {
        case 'e':
        case 'p':
        case 'v':
            pname += 2;
            break;
        default:
            ++pname;
            break;
        }
        return pname;
    }
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData &arData, BGSMod::Filter::Value &arDest) const {
        return PropertyA[auiIndex](static_cast<const T &>(arData), arDest);
    }
private:
    static void DoApplyMod(void *apData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
        unsigned int uitarget = arMod.QTarget();
        BSASSERT(354, apData, "Null apData");
        BSASSERT(355, uitarget < uiProperties, "Property target index out of range.");
        if (uitarget < uiProperties)
            PropertyA[uitarget](*static_cast<T *>(apData), arMod, apObj, acRank);
    }
    static const typename BGSMod::Property::Bridge<T>::Entry PropertyA[];
    static const unsigned int uiProperties;
    static const unsigned int uiTargetType;
};

}  // namespace Property

}  // namespace BGSMod
