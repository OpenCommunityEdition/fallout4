#pragma once
#include "bscore/bssimplelist.h"
#include "bssystem/bsfixedstring.h"

class Setting;
template <class T> class SettingT;
union SETTING_VALUE;

union SETTING_VALUE {
    union {
        const char * str;  // 0x0
        int i;  // 0x0
        unsigned int u;  // 0x0
        float f;  // 0x0
        bool b;  // 0x0
        char c;  // 0x0
        unsigned char h;  // 0x0
    };
};

class Setting {
public:
    enum SETTING_TYPE {
        ST_BINARY,
        ST_CHAR,
        ST_UCHAR,
        ST_INT,
        ST_UINT,
        ST_FLOAT,
        ST_STRING,
        ST_RGB,
        ST_RGBA,
        ST_NONE,
    };
    virtual ~Setting();
    virtual bool IsPrefSetting();
    Setting(const char * apID, unsigned char acValue);
    Setting(const char * apID, char acValue);
    Setting(const char * apID, bool acValue);
    Setting(const char * apID, float acValue);
    Setting(const char * apID, unsigned int acValue);
    Setting(const char * apID, int acValue);
    Setting(const char * apID, const char * acValue);
    Setting(const char * apID, SETTING_VALUE acValue);
    const char * String() const;
    int Int() const;
    int & IntR();
    unsigned int UInt() const;
    unsigned int & UIntR();
    float Float() const;
    float & FloatR();
    bool Bool() const;
    bool & BoolR();
    char Char() const;
    char & CharR();
    unsigned char UChar() const;
    unsigned char & UCharR();
    const char * Key() const;
    const Setting & operator=(const unsigned char aiValue);
    const Setting & operator=(const char aiValue);
    const Setting & operator=(const bool aiValue);
    const Setting & operator=(const float aiValue);
    const Setting & operator=(const unsigned int aiValue);
    const Setting & operator=(const int aiValue);
    Setting & operator=(const char * aiValue);
    Setting & operator=(const SETTING_VALUE aiValue);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    int operator==(const char * aiRef) const;
    bool operator==(unsigned char aiRef) const;
    bool operator==(char aiRef) const;
    bool operator==(float aiRef) const;
    bool operator==(unsigned int aiRef) const;
    bool operator==(int aiRef) const;
    bool operator==(bool aiRef) const;
    bool operator==(const Setting & aiRef) const;
    bool operator!=(unsigned char) const;
    bool operator!=(char) const;
    bool operator!=(float) const;
    bool operator!=(unsigned int) const;
    bool operator!=(int) const;
    bool operator!=(bool) const;
    bool operator!=(const Setting &) const;
    unsigned int AND(unsigned int) const;
    bool operator!() const;
    unsigned int DataSize();
    Setting::SETTING_TYPE DataType();
    static Setting::SETTING_TYPE DataType(const char * apKey);
    static const SETTING_VALUE & QDefaultSetting();
protected:
    static SETTING_VALUE stdef;
public:
    SETTING_VALUE uValue;  // 0x8
    const char * pKey;  // 0x10
};

template <class T>
class SettingCollection {
    // TODO ~SettingCollection: DEPENDENT ~SettingCollection()
    // TODO Add: DEPENDENT Add(T *)
    // TODO Remove: DEPENDENT Remove(T *)
    // TODO WriteSetting: DEPENDENT WriteSetting(T &)
    // TODO ReadSetting: DEPENDENT ReadSetting(T &)
    // TODO Open: DEPENDENT Open(DEPENDENT)
    // TODO Close: DEPENDENT Close()
    // TODO ReadSettingsFromProfile: DEPENDENT ReadSettingsFromProfile()
    // TODO WriteSettings: DEPENDENT WriteSettings()
    // TODO ReadSettings: DEPENDENT ReadSettings()
    // TODO SettingCollection: DEPENDENT SettingCollection()
    // TODO WriteSettingsToFile: DEPENDENT WriteSettingsToFile(const DEPENDENT *)
    // TODO WriteSettingsToFile: DEPENDENT WriteSettingsToFile()
    // TODO ReadSettingsFromFile: DEPENDENT ReadSettingsFromFile(const DEPENDENT *)
    // TODO WriteSettingsToHandle: DEPENDENT WriteSettingsToHandle(DEPENDENT *)
    // TODO ReadSettingsFromHandle: DEPENDENT ReadSettingsFromHandle(DEPENDENT *)
    // TODO SettingFile: const DEPENDENT * SettingFile()
    // TODO QOk: DEPENDENT QOk()
    // TODO Open: DEPENDENT Open(const DEPENDENT *, DEPENDENT)
    // TODO SetFileHandle: DEPENDENT SetFileHandle(DEPENDENT *)
    // TODO SetFileName: DEPENDENT SetFileName(const DEPENDENT *)
    // TODO pSettingFile: its type differs between instantiations, such as ?
    // TODO pHandle: its type differs between instantiations, such as ?
};

template <class T>
class SettingCollectionMap : public SettingCollection<T> {
public:
    struct Entry {
        // TODO Entry: DEPENDENT Entry(const SettingCollectionMap<Setting>::Entry &)
        // TODO Entry: DEPENDENT Entry(const BSFixedString &, T *)
        // TODO Entry: DEPENDENT Entry()
        const SettingCollectionMap<Setting>::Entry & operator=(const SettingCollectionMap<Setting>::Entry & arRhs);
        // TODO Set: DEPENDENT Set(const BSFixedString &, T *)
        // TODO SetKey: DEPENDENT SetKey(const BSFixedString &)
        // TODO SetValue: DEPENDENT SetValue(T *)
        const BSFixedString & QKey() const;
        T * QValue() const;
    private:
        BSFixedString K;
        T * pV;
    };
    // TODO SettingCollectionMap: DEPENDENT SettingCollectionMap(DEPENDENT)
    // TODO ~SettingCollectionMap: DEPENDENT ~SettingCollectionMap()
    // TODO Add: DEPENDENT Add(T *)
    // TODO Remove: DEPENDENT Remove(T *)
    T & Get(const BSFixedString &);
    // TODO Get: DEPENDENT Get(const BSFixedString &, T *&)
    // TODO Get: T & Get(const DEPENDENT *)
    // TODO Get: DEPENDENT Get(const DEPENDENT *, T *&)
    T * GetPtr(const BSFixedString & apID);
    // TODO GetPtr: T * GetPtr(const DEPENDENT *)
    // TODO Clear: DEPENDENT Clear()
    // TODO WriteSettings: DEPENDENT WriteSettings()
    // TODO ReadSettings: DEPENDENT ReadSettings()
    // TODO Settings: its type differs between instantiations, such as ?
};

template <class T>
class SettingCollectionList : public SettingCollection<T> {
    // TODO SettingCollectionList: DEPENDENT SettingCollectionList()
    // TODO ~SettingCollectionList: DEPENDENT ~SettingCollectionList()
    // TODO Get: DEPENDENT Get(const DEPENDENT *, T *&)
    // TODO GetPtr: T * GetPtr(const DEPENDENT *)
    // TODO Add: DEPENDENT Add(T *)
    // TODO Remove: DEPENDENT Remove(T *)
public:
    BSSimpleList<T *> * Head();
    BSSimpleList<T *> * Next(BSSimpleList<T *> * apList);
    // TODO WriteSettings: DEPENDENT WriteSettings()
    // TODO ReadSettings: DEPENDENT ReadSettings()
protected:
    BSSimpleList<T *> SettingsA;
};

template <class T>
class SettingT : public Setting {
public:
    SettingT(const char * apID, unsigned char aiValue);
    SettingT(const char * apID, char aiValue);
    SettingT(const char * apID, bool aiValue);
    SettingT(const char * apID, float aiValue);
    SettingT(const char * apID, unsigned int aiValue);
    SettingT(const char * apID, int aiValue);
    SettingT(const char * apID, const char * aiValue);
    SettingT(const char * apID, SETTING_VALUE aiValue);
    virtual ~SettingT();
    const SettingT<T> & operator=(const unsigned char aiValue);
    const SettingT<T> & operator=(const char aiValue);
    const SettingT<T> & operator=(const bool aiValue);
    const SettingT<T> & operator=(const float aiValue);
    const SettingT<T> & operator=(const unsigned int aiValue);
    const SettingT<T> & operator=(const int aiValue);
    const SettingT<T> & operator=(const char * aiValue);
    const SettingT<T> & operator=(const SETTING_VALUE aiValue);
    int operator==(const char * aiRef) const;
    bool operator==(unsigned char aiRef) const;
    bool operator==(char aiRef) const;
    bool operator==(float aiRef) const;
    bool operator==(unsigned int aiRef) const;
    bool operator==(int aiRef) const;
    bool operator==(bool aiRef) const;
    bool operator==(SettingT<T> & aiRef) const;
    bool operator!=(unsigned char) const;
    bool operator!=(char) const;
    bool operator!=(float) const;
    bool operator!=(unsigned int) const;
    bool operator!=(int) const;
    bool operator!=(bool) const;
    bool operator!=(SettingT<T> &) const;
    unsigned int operator&(unsigned int) const;
    bool operator!() const;
    static T & QCollection();
protected:
    static void InitCollection();
    static T * pCollection;
};
