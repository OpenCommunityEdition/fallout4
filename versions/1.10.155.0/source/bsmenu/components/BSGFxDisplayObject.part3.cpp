#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14210d3f0
// BSGFxDisplayObject::RemoveChild   bsgfxdisplayobject.cpp:131
namespace f4m_14210d400 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Value_ObjectInterface_Invoke(void*, Value*, const char*, const Value*, size_t, bool) throw();
        void Value_ObjectInterface_ObjectRelease(Value*, void*) throw();
    };

    Value() throw() : interface(0), type(0) {}

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->Value_ObjectInterface_ObjectRelease(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }

    void Invoke(const char* method, Value* result, const Value* args, size_t count) throw()
    {
        interface->Value_ObjectInterface_Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned type;
    union {
        void* object;
        int number;
    } data;
    void* extra;
};
}
}

struct Child_14210d400
{
    char pad0[8];
    char inner[1];
};

void GFx_Value_op_assign(Scaleform::GFx::Value* value, const void* source) throw();

struct Display_14210d400
{
    char pad0[8];
    Scaleform::GFx::Value root;

    void BSGFxDisplayObject_RemoveChild(Child_14210d400* child);
};

void Display_14210d400::BSGFxDisplayObject_RemoveChild(Child_14210d400* child)
{
    Scaleform::GFx::Value result;
    Scaleform::GFx::Value arg;
    GFx_Value_op_assign(&arg, child->inner);
    root.Invoke("removeChild", &result, &arg, 1);
}
}   // namespace f4m_14210d400

// @f4 0x14210d580
// BSGFxDisplayObject::~BSGFxDisplayObject   bsgfxdisplayobject.cpp:115
namespace f4m_14210d590 {
class GFxObjectInterface;
void Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, void* value, void* object) throw();
void BSGFxDisplayObject_RemoveChild(void* owner, void* child) throw();
void BSTArray_dtor(void* self) throw();

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw()
    {
        if (IsManaged())
        {
            Value_ObjectInterface_ObjectRelease(interface, this, object);
            interface = 0;
        }
        type = 0;
    }

private:
    bool IsManaged() const { return (type >> 6) & 1; }
    GFxObjectInterface* interface;
    uint32_t type;
    void* object;
};

struct Member_140a41b80
{
    ~Member_140a41b80() throw() { BSTArray_dtor(this); }
    char data[0x18];
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    GFxValue value;                 // 0x08
    char pad20[8];
    Member_140a41b80 member;        // 0x28
    void* owner;
};

BSGFxDisplayObject::~BSGFxDisplayObject()
{
    if (owner)
        BSGFxDisplayObject_RemoveChild(owner, this);
}
}   // namespace f4m_14210d590
