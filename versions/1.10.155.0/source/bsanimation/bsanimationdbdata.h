#pragma once

class BSFixedString;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
private:
    virtual const BSFixedString & GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) = 0;
public:
    BSAnimationDBData() {}
    const BSFixedString & GetDBDataType() const { return GetDBDataTypeImpl(); }
    bool Load(const char * apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream) {
        return LoadImpl(apAssetName, arpStream);
    }
};
