#pragma once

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
    virtual const char * GetPropertyName(unsigned int) const = 0;
    virtual const char * GetPropertyDisplayName(unsigned int) const = 0;
    virtual const SettingT<GameSettingCollection> * GetPropertyDisplayNameGS(unsigned int) const = 0;
    virtual float GetPropertyDisplayScale(unsigned int) const = 0;
    virtual bool GetPropertyHigherIsBad(unsigned int) const = 0;
    virtual const char * GetViewablePropertyName(unsigned int) const = 0;
    virtual void ApplyMods(void *, const BGSObjectInstanceExtra &, const TESBoundObject *) const = 0;
    virtual void ApplyMods(void *, const BGSMod::Property::Mod *, const TESBoundObject *, unsigned int) const = 0;
    virtual bool GetPropertyValue(unsigned int, const TBO_InstanceData &, BGSMod::Filter::Value &) const = 0;
    bool Compare(unsigned int auiProperty, const TBO_InstanceData * apInstanceMin, const BGSMod::Filter::Value * apItemA) const;
};

template <class T>
class Bridge : public BGSMod::Property::BridgeI {
public:
    class Entry {
    public:
        typedef void (*PropSetFunc)(T &, const BGSMod::Property::Mod &, const TESBoundObject *, unsigned char);
        typedef bool (*PropGetFunc)(const T &, BGSMod::Filter::Value &);
        Entry(const char * apName, SettingT<GameSettingCollection> * apDisplayName, SettingT<GameSettingCollection> * apDisplayScale, void (*apSetFunc)(T &, const BGSMod::Property::Mod &, const TESBoundObject *, unsigned char), bool (*apGetFunc)(const T &, BGSMod::Filter::Value &), bool abHigherIsBad);
        const char * QName() const;
        const char * QDisplayName() const;
        const SettingT<GameSettingCollection> * QDisplayNameGS() const;
        float QDisplayScale() const;
        bool QHigherIsBad() const;
        bool operator()(const T & arData, BGSMod::Filter::Value & arDest) const;
        void operator()(T & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank) const;
        bool operator==(const char * apName) const;
    private:
        void (*pSetFunc)(T &, const BGSMod::Property::Mod &, const TESBoundObject *, unsigned char);
        bool (*pGetFunc)(const T &, BGSMod::Filter::Value &);
        const char * pName;
        SettingT<GameSettingCollection> * pDisplayName;
        SettingT<GameSettingCollection> * pDisplayScale;
        bool bHigherIsBad;
    };
    virtual void ApplyMods(void * apData, const BGSMod::Property::Mod * aModA, const TESBoundObject * apObj, unsigned int auiCount) const;
    virtual void ApplyMods(void * apData, const BGSObjectInstanceExtra & arExtra, const TESBoundObject * apObj) const;
    virtual unsigned int GetPropertyCount() const;
    virtual unsigned int GetPropertyIndex(const char * apProperty) const;
    virtual const char * GetPropertyName(unsigned int auiIndex) const;
    virtual const char * GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual const SettingT<GameSettingCollection> * GetPropertyDisplayNameGS(unsigned int auiIndex) const;
    virtual float GetPropertyDisplayScale(unsigned int auiIndex) const;
    virtual bool GetPropertyHigherIsBad(unsigned int auiIndex) const;
    virtual const char * GetViewablePropertyName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData & arData, BGSMod::Filter::Value & arDest) const;
private:
    static void DoApplyMod(void * apData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
    static const typename BGSMod::Property::Bridge<T>::Entry PropertyA[0];
    static const unsigned int uiProperties;
    static const unsigned int uiTargetType;
};

}  // namespace Property

}  // namespace BGSMod
