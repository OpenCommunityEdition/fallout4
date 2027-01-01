#pragma once

namespace {

class TestObjectBase {
public:
    virtual ~TestObjectBase();
    TestObjectBase();
    void IncRef();
    unsigned int DecRef();
    void IncRefCount();
    unsigned int DecRefCount();
    unsigned int uiRefCount;
};

class TestObjectDerived : public TestObjectBase {
public:
    TestObjectDerived();
    unsigned int QTag() const;
private:
    unsigned int uiTag;
};

}  // namespace
