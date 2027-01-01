#pragma once

class BSFixedString;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
struct SubgraphIdentifier;
namespace BSResource { struct ID; }

class IAnimationStreamRead {
public:
    virtual ~IAnimationStreamRead() {}
protected:
    virtual unsigned char DoGetVersion() const = 0;
    virtual bool ReadImpl(BSFixedString &) = 0;
    virtual bool ReadImpl(unsigned __int64 &) = 0;
    virtual bool ReadImpl(unsigned int &) = 0;
    virtual bool ReadImpl(int &) = 0;
    virtual bool ReadImpl(unsigned short &) = 0;
    virtual bool ReadImpl(short &) = 0;
    virtual bool ReadImpl(unsigned char &) = 0;
    virtual bool ReadImpl(bool &) = 0;
    virtual bool ReadImpl(float &) = 0;
    virtual bool ReadImpl(BSResource::ID &) = 0;
    virtual bool ReadImpl(hkVector4f &) = 0;
    virtual bool ReadImpl(hkQuaternionf &) = 0;
    virtual bool ReadImpl(hkQsTransformf &) = 0;
    virtual bool ReadImpl(SubgraphIdentifier &) = 0;
public:
    IAnimationStreamRead() {}
    unsigned char GetVersion() const { return DoGetVersion(); }

    template <class T>
    bool Read(T &arValue) { return ReadImpl(arValue); }
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite() {}
protected:
    virtual bool WriteImpl(const char * const &) = 0;
    virtual bool WriteImpl(const unsigned __int64 &) = 0;
    virtual bool WriteImpl(const unsigned int &) = 0;
    virtual bool WriteImpl(const int &) = 0;
    virtual bool WriteImpl(const unsigned short &) = 0;
    virtual bool WriteImpl(const short &) = 0;
    virtual bool WriteImpl(const unsigned char &) = 0;
    virtual bool WriteImpl(const bool &) = 0;
    virtual bool WriteImpl(const float &) = 0;
    virtual bool WriteImpl(const BSResource::ID &) = 0;
    virtual bool WriteImpl(const hkVector4f &) = 0;
    virtual bool WriteImpl(const hkQuaternionf &) = 0;
    virtual bool WriteImpl(const hkQsTransformf &) = 0;
    virtual bool WriteImpl(const SubgraphIdentifier &) = 0;
public:
    IAnimationStreamWrite() {}

    template <class T>
    bool Write(const T &arValue) { return WriteImpl(arValue); }
};
