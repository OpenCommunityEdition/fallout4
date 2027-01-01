#pragma once

namespace Scaleform { class String; class WStringBuffer; }

namespace Scaleform {

class WStringBuffer {
public:
    struct ReserveHeader {
        ReserveHeader(const Scaleform::WStringBuffer::ReserveHeader &);
        ReserveHeader(wchar_t *, unsigned __int64);
        ReserveHeader();
        wchar_t * pBuffer;  // 0x0
        unsigned __int64 Size;  // 0x8
    };
    template <int T>
    struct Reserve : public Scaleform::WStringBuffer::ReserveHeader {
        // TODO Reserve: DEPENDENT Reserve()
        // TODO Buffer: its type differs between instantiations, such as ?
    };
    WStringBuffer(const Scaleform::WStringBuffer &);
    WStringBuffer(const Scaleform::WStringBuffer::ReserveHeader &);
    WStringBuffer();
    ~WStringBuffer();
    bool Resize(unsigned __int64);
    void Clear();
    const wchar_t * ToWStr() const;
    unsigned __int64 GetLength() const { return Length; }
    wchar_t * GetBuffer() const { return pText; }
    wchar_t &operator[](unsigned __int64 aiValue) { return pText[aiValue]; }
    wchar_t operator[](unsigned __int64) const;
    Scaleform::WStringBuffer & operator=(const char *);
    Scaleform::WStringBuffer & operator=(const wchar_t *);
    Scaleform::WStringBuffer & operator=(const Scaleform::String &);
    Scaleform::WStringBuffer & operator=(const Scaleform::WStringBuffer &);
    void ResizeInternal(unsigned __int64, bool);
    void SetString(const char *, unsigned __int64);
    void SetString(const wchar_t *, unsigned __int64);
    void StripTrailingNewLines();
private:
    wchar_t * pText;  // 0x0
    unsigned __int64 Length;  // 0x8
    Scaleform::WStringBuffer::ReserveHeader Reserved;  // 0x10
};

}  // namespace Scaleform
