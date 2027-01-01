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
