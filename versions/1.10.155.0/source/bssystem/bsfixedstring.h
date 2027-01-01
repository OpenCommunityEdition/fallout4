#pragma once

class BSFixedStringCS;
class BSFixedStringWCS;

// The strings of the game's BSFixedString are in one table, each string once.
namespace BSStringPool {
    class Entry;

    class IterationCallback {
    public:
        IterationCallback() {}
        virtual ~IterationCallback();

        virtual void operator()(unsigned short ausCRC, const char *apString) = 0;
        virtual void operator()(unsigned short ausCRC, const wchar_t *apString) = 0;

    private:
        IterationCallback(const IterationCallback &);
        IterationCallback &operator=(const IterationCallback &);
    };

    void InitSDM();
    void Clean();
    void KillSDM();
    void Iterate(IterationCallback &arCallback);
}

// A string that never changes, one pointer large. Two are equal when their pointers are. Case does not count.
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString(const char *aRhs);
    BSFixedString(const BSFixedString &aRhs);
    BSFixedString(const BSFixedStringCS &aRhs);
    BSFixedString(BSFixedString &&aRhs);

    BSFixedString &operator<<(const char *apString);

    BSFixedString &operator=(const BSFixedString &aRhs);
    BSFixedString &operator=(const BSFixedStringCS &aRhs);
    BSFixedString &operator=(BSFixedString &&aRhs);

    const char *QString() const;
    operator const char *() const { return QString(); }

    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const { return QLength() == 0; }

    static const BSFixedString &QEmptyString() {
        static BSFixedString empty("");
        return empty;
    }

    int Compare(const BSFixedString &aRhs) const;

    friend bool operator==(const BSFixedString &aLhs, const BSFixedString &aRhs) { return aLhs.pData == aRhs.pData; }
    friend bool operator!=(const BSFixedString &aLhs, const BSFixedString &aRhs) { return aLhs.pData != aRhs.pData; }

private:
    BSStringPool::Entry *pData;
};

bool operator==(const BSFixedString &aLhs, const char *apRhs);
bool operator!=(const BSFixedString &aLhs, const char *apRhs);
bool operator==(const char *apLhs, const BSFixedString &aRhs);
bool operator!=(const char *apLhs, const BSFixedString &aRhs);

class BSFixedStringW {
public:
    BSFixedStringW();
    ~BSFixedStringW();
    BSFixedStringW(const wchar_t *aRhs);
    BSFixedStringW(const BSFixedStringW &aRhs);
    BSFixedStringW(const BSFixedStringWCS &aRhs);
    BSFixedStringW(BSFixedStringW &&aRhs);

    BSFixedStringW &operator<<(const wchar_t *apString);

    BSFixedStringW &operator=(const BSFixedStringW &aRhs);
    BSFixedStringW &operator=(const BSFixedStringWCS &aRhs);
    BSFixedStringW &operator=(BSFixedStringW &&aRhs);

    const wchar_t *QString() const;
    operator const wchar_t *() const { return QString(); }

    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const { return QLength() == 0; }

    static const BSFixedStringW &QEmptyString() {
        static BSFixedStringW empty(L"");
        return empty;
    }

    friend bool operator==(const BSFixedStringW &aLhs, const BSFixedStringW &aRhs) { return aLhs.pData == aRhs.pData; }
    friend bool operator!=(const BSFixedStringW &aLhs, const BSFixedStringW &aRhs) { return aLhs.pData != aRhs.pData; }

private:
    BSStringPool::Entry *pData;
};

bool operator==(const BSFixedStringW &aLhs, const wchar_t *apRhs);
bool operator!=(const BSFixedStringW &aLhs, const wchar_t *apRhs);
bool operator==(const wchar_t *apLhs, const BSFixedStringW &aRhs);
bool operator!=(const wchar_t *apLhs, const BSFixedStringW &aRhs);

// The same, where case counts.
class BSFixedStringCS {
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS(const char *aRhs);
    BSFixedStringCS(const BSFixedStringCS &aRhs);
    BSFixedStringCS(BSFixedStringCS &&aRhs);

    BSFixedStringCS &operator<<(const char *apString);

    BSFixedStringCS &operator=(const BSFixedStringCS &aRhs);
    BSFixedStringCS &operator=(BSFixedStringCS &&aRhs);

    const char *QString() const;
    operator const char *() const { return QString(); }

    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const { return QLength() == 0; }

    static const BSFixedStringCS &QEmptyString() {
        static BSFixedStringCS empty("");
        return empty;
    }

    friend bool operator==(const BSFixedStringCS &aLhs, const BSFixedStringCS &aRhs) { return aLhs.pData == aRhs.pData; }
    friend bool operator!=(const BSFixedStringCS &aLhs, const BSFixedStringCS &aRhs) { return aLhs.pData != aRhs.pData; }

private:
    BSStringPool::Entry *pData;
};

bool operator==(const BSFixedStringCS &aLhs, const char *apRhs);
bool operator!=(const BSFixedStringCS &aLhs, const char *apRhs);
bool operator==(const char *apLhs, const BSFixedStringCS &aRhs);
bool operator!=(const char *apLhs, const BSFixedStringCS &aRhs);

class BSFixedStringWCS {
public:
    BSFixedStringWCS();
    ~BSFixedStringWCS();
    BSFixedStringWCS(const wchar_t *aRhs);
    BSFixedStringWCS(const BSFixedStringWCS &aRhs);
    BSFixedStringWCS(BSFixedStringWCS &&aRhs);

    BSFixedStringWCS &operator<<(const wchar_t *apString);

    BSFixedStringWCS &operator=(const BSFixedStringWCS &aRhs);
    BSFixedStringWCS &operator=(BSFixedStringWCS &&aRhs);

    const wchar_t *QString() const;
    operator const wchar_t *() const { return QString(); }

    bool operator!() const;
    unsigned int QLength() const;
    bool QEmpty() const { return QLength() == 0; }

    static const BSFixedStringWCS &QEmptyString() {
        static BSFixedStringWCS empty(L"");
        return empty;
    }

    friend bool operator==(const BSFixedStringWCS &aLhs, const BSFixedStringWCS &aRhs) { return aLhs.pData == aRhs.pData; }
    friend bool operator!=(const BSFixedStringWCS &aLhs, const BSFixedStringWCS &aRhs) { return aLhs.pData != aRhs.pData; }

private:
    BSStringPool::Entry *pData;
};

bool operator==(const BSFixedStringWCS &aLhs, const wchar_t *apRhs);
bool operator!=(const BSFixedStringWCS &aLhs, const wchar_t *apRhs);
bool operator==(const wchar_t *apLhs, const BSFixedStringWCS &aRhs);
bool operator!=(const wchar_t *apLhs, const BSFixedStringWCS &aRhs);
