#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"


// 1.10.163: 0x140a23090
namespace f4m_140a23090 {
// src: RTTI, primary display object and color update sink
struct ApplyColorUpdateEvent;

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    // src: reasoned from display object creation and child removal
    Scaleform::GFx::Value displayObject;
    Scaleform::GFx::Value parentObject;
    BSGFxDisplayObject* parent;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~BSGFxShaderFXTarget();
};

// src: PC_PDB_2019 0x140a23090
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual ~HUDComponentBase();
};

// The virtual destructor also supplies the secondary color update sink entry.
HUDComponentBase::~HUDComponentBase()
{
}
}   // namespace f4m_140a23090
