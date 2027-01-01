#pragma once
#include <string.h>
#include "bscore/bssimplelist.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorycontexttracker.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsmain\\Setting.h"

class Setting;

// Functions that are called when a setting gets another value.
namespace SettingHandlerMap {
void InstallSettingHandler(Setting *apSetting, void (*apHandler)(const Setting &));
void UninstallSettingHandler(Setting *apSetting, void (*apHandler)(const Setting &));
void SettingUpdated(const Setting &arSetting);
}

union SETTING_VALUE {
    union {
        const char *str;
        int i;
        unsigned int u;
        float f;
        bool b;
        char c;
        unsigned char h;
    };
};

// A value with a name. The first letter of the name is its type: bUseThreads, fGravity, iSize, uCount, sLanguage.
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
        ST_NONE
    };

    virtual ~Setting();
    virtual bool IsPrefSetting();
#ifdef BETAVERSION
    void GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA);
#endif

    Setting(const char *apID, SETTING_VALUE acValue) : uValue(acValue), pKey(apID) {}
    Setting(const char *apID, const char *acValue) : pKey(apID) { uValue.str = acValue; }
    Setting(const char *apID, int acValue) : pKey(apID) { uValue.i = acValue; }
    Setting(const char *apID, unsigned int acValue) : pKey(apID) { uValue.u = acValue; }
    Setting(const char *apID, float acValue) : pKey(apID) { uValue.f = acValue; }
    Setting(const char *apID, bool acValue) : pKey(apID) {
        uValue.i = 0;
        uValue.b = acValue;
    }
    Setting(const char *apID, char acValue) : pKey(apID) {
        uValue.i = 0;
        uValue.c = acValue;
    }
    Setting(const char *apID, unsigned char acValue) : pKey(apID) {
        uValue.i = 0;
        uValue.h = acValue;
    }

    const char *String() const { return uValue.str; }
    int Int() const { return uValue.i; }
    int &IntR() { return uValue.i; }
    unsigned int UInt() const { return uValue.u; }
    unsigned int &UIntR() { return uValue.u; }
    float Float() const { return uValue.f; }
    float &FloatR() { return uValue.f; }
    bool Bool() const { return uValue.b; }
    bool &BoolR() { return uValue.b; }
    char Char() const { return uValue.c; }
    char &CharR() { return uValue.c; }
    unsigned char UChar() const { return uValue.h; }
    unsigned char &UCharR() { return uValue.h; }
    const char *Key() const { return pKey; }

    Setting &operator=(const SETTING_VALUE aiValue) {
        uValue = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    Setting &operator=(const char *aiValue);
    const Setting &operator=(const int aiValue) {
        uValue.i = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    const Setting &operator=(const unsigned int aiValue) {
        uValue.u = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    const Setting &operator=(const float aiValue) {
        uValue.f = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    const Setting &operator=(const bool aiValue) {
        uValue.b = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    const Setting &operator=(const char aiValue) {
        uValue.c = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }
    const Setting &operator=(const unsigned char aiValue) {
        uValue.h = aiValue;
        SettingHandlerMap::SettingUpdated(*this);
        return *this;
    }

    operator unsigned char() const { return uValue.h; }
    operator char() const { return uValue.c; }
    operator bool() const { return uValue.b; }
    operator float() const { return uValue.f; }
    operator unsigned int() const { return uValue.u; }
    operator int() const { return uValue.i; }
    operator const char *() const { return uValue.str; }

    bool operator==(const Setting &aiRef) const { return uValue.i == aiRef.uValue.i; }
    bool operator==(int aiRef) const { return uValue.i == aiRef; }
    bool operator==(unsigned int aiRef) const { return uValue.u == aiRef; }
    bool operator==(float aiRef) const { return uValue.f == aiRef; }
    bool operator==(bool aiRef) const { return uValue.b == aiRef; }
    bool operator==(char aiRef) const { return uValue.c == aiRef; }
    bool operator==(unsigned char aiRef) const { return uValue.h == aiRef; }
    int operator==(const char *aiRef) const { return strcmp(uValue.str, aiRef) == 0; }

    bool operator!=(const Setting &aiRef) const { return uValue.i != aiRef.uValue.i; }
    bool operator!=(int aiRef) const { return uValue.i != aiRef; }
    bool operator!=(unsigned int aiRef) const { return uValue.u != aiRef; }
    bool operator!=(float aiRef) const { return uValue.f != aiRef; }
    bool operator!=(bool aiRef) const { return uValue.b != aiRef; }
    bool operator!=(char aiRef) const { return uValue.c != aiRef; }
    bool operator!=(unsigned char aiRef) const { return uValue.h != aiRef; }

    unsigned int AND(unsigned int auiMask) const { return uValue.u & auiMask; }
    bool operator!() const { return !uValue.b; }

    unsigned int DataSize();
    SETTING_TYPE DataType() { return DataType(pKey); }
    static SETTING_TYPE DataType(const char *apKey);
    static const SETTING_VALUE &QDefaultSetting() { return stdef; }

protected:
    static SETTING_VALUE stdef;

public:
    SETTING_VALUE uValue;
    const char *pKey;
};

// Settings that are kept together, in a file or elsewhere.
template <class SettingType>
class SettingCollection {
public:
    SettingCollection() : pHandle(0) { *pSettingFile = 0; }
    virtual ~SettingCollection() {}

    virtual void Add(SettingType *apSetting) = 0;
    virtual void Remove(SettingType *apSetting) = 0;
#ifdef BETAVERSION
    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA) = 0;
#endif
    virtual bool WriteSetting(SettingType &arSetting) = 0;
    virtual bool ReadSetting(SettingType &arSetting) = 0;

    const char *SettingFile() { return pSettingFile; }
    bool QOk() { return pHandle != 0; }

    virtual bool Open(bool abWrite) { return false; }
    virtual bool Close() { return true; }

    void SetFileHandle(void *apHandle) {
        *pSettingFile = 0;
        pHandle = apHandle;
    }

    bool Open(const char *apFileName, bool abWrite) {
        SetFileName(apFileName);
        return Open(abWrite);
    }

    virtual bool ReadSettingsFromProfile() { return false; }

protected:
    void SetFileName(const char *apFileName) {
        if (apFileName) {
            if (apFileName != pSettingFile)
                strcpy_s(pSettingFile, sizeof(pSettingFile), apFileName);
        } else {
            *pSettingFile = 0;
        }
    }

public:
    bool WriteSettingsToFile() {
        bool bReturn = SettingFile() && Open(true);
        if (bReturn) {
            bReturn = WriteSettings();
            Close();
        }
        return bReturn;
    }

    bool WriteSettingsToFile(const char *apFileName) {
        SetFileName(apFileName);
        bool bReturn = Open(true);
        if (bReturn) {
            bReturn = WriteSettings();
            Close();
        }
        return bReturn;
    }

    bool ReadSettingsFromFile(const char *apFileName) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 467);
        SetFileName(apFileName);
        bool bReturn = Open(false);
        if (bReturn) {
            ReadSettings();
            Close();
        }
        return bReturn;
    }

    bool WriteSettingsToHandle(void *apHandle) {
        SetFileHandle(apHandle);
        return WriteSettings();
    }
    bool ReadSettingsFromHandle(void *apHandle) {
        SetFileHandle(apHandle);
        return ReadSettings();
    }

protected:
    virtual bool WriteSettings() { return QOk(); }
    virtual bool ReadSettings() { return QOk(); }

    char pSettingFile[260];
    void *pHandle;
};

// A collection in which settings are found by their names.
template <class SettingType>
class SettingCollectionMap : public SettingCollection<SettingType> {
public:
    SettingCollectionMap(unsigned int auiBaseSize) : Settings(auiBaseSize) {}
    virtual ~SettingCollectionMap() {}

    SettingType *GetPtr(const char *apID) {
        SettingType *pSetting = 0;
        Settings.GetAt(apID, pSetting);
        return pSetting;
    }
    SettingType *GetPtr(const BSFixedString &apID) {
        SettingType *pSetting = 0;
        Settings.GetAt(apID, pSetting);
        return pSetting;
    }

    bool Get(const BSFixedString &arID, SettingType *&arpSetting) { return Settings.GetAt(arID, arpSetting); }
    bool Get(const char *apID, SettingType *&arpSetting) { return Settings.GetAt(apID, arpSetting); }
    SettingType &Get(const BSFixedString &arID) { return *GetPtr(arID); }
    SettingType &Get(const char *apID) { return *GetPtr(apID); }

    void Clear() { Settings.Clear(false); }

    // The name as a fixed string with its setting.
    struct Entry {
    public:
        Entry() : pV(0) {}
        Entry(const BSFixedString &arKey, SettingType *apValue) : K(arKey), pV(apValue) {}
        Entry(const Entry &arRhs) : K(arRhs.K), pV(arRhs.pV) {}

        const Entry &operator=(const Entry &arRhs) {
            K = arRhs.K;
            pV = arRhs.pV;
            return *this;
        }

        void Set(const BSFixedString &arKey, SettingType *apValue) {
            K = arKey;
            pV = apValue;
        }
        void SetKey(const BSFixedString &arKey) { K = arKey; }
        void SetValue(SettingType *apValue) { pV = apValue; }
        const BSFixedString &QKey() const { return K; }
        SettingType *QValue() const { return pV; }

    private:
        BSFixedString K;
        SettingType *pV;
    };

    virtual void Add(SettingType *apSetting) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 645);
        if (apSetting && apSetting->Key())
            Settings.SetAtIfNotPresent(apSetting->Key(), apSetting);
    }

    virtual void Remove(SettingType *apSetting) {
        if (apSetting && apSetting->Key())
            Settings.Remove(apSetting->Key());
    }
#ifdef BETAVERSION

    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 677);
        unsigned int uiCount = 0;
        Settings.ForEach([&](const BSFixedString &arKey, SettingType *apSetting) -> BSContainer::ForEachResult {
            if (apSetting) {
                apSetting->GetViewerStrings(arStringA);
                ++uiCount;
            }
            return BSContainer::Continue;
        });
        return uiCount;
    }
#endif

protected:
    virtual bool WriteSettings() {
        bool bReturn = SettingCollection<SettingType>::WriteSettings();
        if (bReturn) {
            Settings.ForEach([&](const BSFixedString &arKey, SettingType *apSetting) -> BSContainer::ForEachResult {
                if (apSetting)
                    bReturn &= this->WriteSetting(*apSetting);
                return BSContainer::Continue;
            });
        }
        return bReturn;
    }

    virtual bool ReadSettings() {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 720);
        bool bReturn = SettingCollection<SettingType>::ReadSettings();
        if (bReturn) {
            Settings.ForEach([&](const BSFixedString &arKey, SettingType *apSetting) -> BSContainer::ForEachResult {
                if (apSetting)
                    bReturn &= this->ReadSetting(*apSetting);
                return BSContainer::Continue;
            });
        }
        return bReturn;
    }

private:
    BSTBTree<BSFixedString, SettingType *, Entry, BSTObjectArenaHeapAlloc, 128, 0> Settings;
};

// A collection that is small, or whose settings are only used one after the other.
template <class SettingType>
class SettingCollectionList : public SettingCollection<SettingType> {
public:
    SettingCollectionList() {}
    virtual ~SettingCollectionList() { SettingsA.RemoveAll(0, 0); }

    BSSimpleList<SettingType *> *Head() { return &SettingsA; }
    BSSimpleList<SettingType *> *Next(BSSimpleList<SettingType *> *apList) { return apList->GetNext(); }

    bool Get(const char *apID, SettingType *&arpSetting) {
        bool bReturn = false;
        if (apID) {
            for (BSSimpleList<SettingType *> *pList = Head(); pList && !pList->IsEmpty(); pList = Next(pList)) {
                if (_stricmp(pList->GetItem()->Key(), apID) == 0) {
                    arpSetting = pList->GetItem();
                    bReturn = true;
                    break;
                }
            }
        }
        return bReturn;
    }

    SettingType *GetPtr(const char *apID) {
        if (apID) {
            for (BSSimpleList<SettingType *> *pList = Head(); pList && !pList->IsEmpty(); pList = Next(pList)) {
                if (_stricmp(pList->GetItem()->Key(), apID) == 0)
                    return pList->GetItem();
            }
        }
        return 0;
    }

    virtual void Add(SettingType *apSetting) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 843);
        if (!SettingsA.IsEmpty()) {
            for (BSSimpleList<SettingType *> *pList = Head(); pList; pList = Next(pList)) {
                if (_stricmp(pList->GetItem()->Key(), apSetting->Key()) == 0)
                    return;
            }
        }
        if (apSetting)
            SettingsA.AddHead(apSetting, 0, 0);
    }

    virtual void Remove(SettingType *apSetting) { SettingsA.Remove(apSetting, 0, 0); }
#ifdef BETAVERSION

    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 885);
        unsigned int uiCount = 0;
        for (BSSimpleList<SettingType *> *pList = Head(); pList; pList = Next(pList)) {
            pList->GetItem()->GetViewerStrings(arStringA);
            ++uiCount;
        }
        return uiCount;
    }
#endif

protected:
    virtual bool WriteSettings() {
        bool bReturn = SettingCollection<SettingType>::WriteSettings();
        if (bReturn) {
            for (BSSimpleList<SettingType *> *pList = Head(); pList; pList = Next(pList))
                bReturn &= this->WriteSetting(*pList->GetItem());
        }
        return bReturn;
    }

    virtual bool ReadSettings() {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 935);
        bool bReturn = SettingCollection<SettingType>::ReadSettings();
        if (bReturn) {
            for (BSSimpleList<SettingType *> *pList = Head(); pList; pList = Next(pList)) {
                if (pList->GetItem())
                    bReturn &= this->ReadSetting(*pList->GetItem());
            }
        }
        return bReturn;
    }

    BSSimpleList<SettingType *> SettingsA;
};

// A setting of a collection: SettingT<INISettingCollection> bUseThreads("bUseThreads:General", true);
template <class CollectionType>
class SettingT : public Setting {
public:
    SettingT(const char *apID, const char *aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 993);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, int aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 999);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, unsigned int aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 1005);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, float aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 1011);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, bool aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 1017);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, char aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 1023);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, unsigned char aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 1029);
        InitCollection();
        pCollection->Add(this);
    }
    SettingT(const char *apID, SETTING_VALUE aiValue) : Setting(apID, aiValue) {
        AutoMemContext memContext(MC_GAME_SETTINGS, true, BS_FILE, 987);
        InitCollection();
        pCollection->Add(this);
    }
    virtual ~SettingT() {
        InitCollection();
        pCollection->Remove(this);
    }

    const SettingT<CollectionType> &operator=(const SETTING_VALUE aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const char *aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const int aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const unsigned int aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const float aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const bool aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const char aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }
    const SettingT<CollectionType> &operator=(const unsigned char aiValue) {
        Setting::operator=(aiValue);
        return *this;
    }

    bool operator==(SettingT<CollectionType> &aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(int aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(unsigned int aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(float aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(bool aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(char aiRef) const { return Setting::operator==(aiRef); }
    bool operator==(unsigned char aiRef) const { return Setting::operator==(aiRef); }
    int operator==(const char *aiRef) const { return Setting::operator==(aiRef); }

    bool operator!=(SettingT<CollectionType> &aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(int aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(unsigned int aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(float aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(bool aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(char aiRef) const { return Setting::operator!=(aiRef); }
    bool operator!=(unsigned char aiRef) const { return Setting::operator!=(aiRef); }

    unsigned int operator&(unsigned int auiMask) const { return AND(auiMask); }
    bool operator!() const { return Setting::operator!(); }

    static CollectionType &QCollection() {
        InitCollection();
        return *pCollection;
    }

protected:
    // Settings are made before main: the first one makes the collection.
    static void InitCollection() {
        if (!pCollection)
            pCollection = new CollectionType;
    }

    static CollectionType *pCollection;
};

inline unsigned int MakeRGBA(unsigned int auiRed, unsigned int auiGreen, unsigned int auiBlue, unsigned int auiAlpha) {
    return (((((auiRed << 8) | (auiGreen & 0xff)) << 8) | (auiBlue & 0xff)) << 8) | (auiAlpha & 0xff);
}

inline void GetRGBA(unsigned int auiRGBA, unsigned int &aruiRed, unsigned int &aruiGreen, unsigned int &aruiBlue, unsigned int &aruiAlpha) {
    aruiRed = auiRGBA >> 24;
    aruiGreen = (auiRGBA >> 16) & 0xff;
    aruiBlue = (auiRGBA >> 8) & 0xff;
    aruiAlpha = auiRGBA & 0xff;
}
