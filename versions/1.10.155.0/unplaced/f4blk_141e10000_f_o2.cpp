#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x141e1f788
namespace f4m_141e1f788 {
class hknpWorld;
struct hknpEventHandlerInput;
struct hknpEvent;

class hknpCharacterRigidBody
{
public:
    virtual ~hknpCharacterRigidBody();                                                     // 0x00
    virtual void Unk_08();                                                                 // 0x08
    virtual void Unk_10();                                                                 // 0x10
    virtual void Unk_18();                                                                 // 0x18
    virtual void Unk_20(const hknpEventHandlerInput& input, const hknpEvent& event);       // 0x20: handler of the event "manifold processed"
};

typedef void (hknpCharacterRigidBody::*EventHandler)(const hknpEventHandlerInput& input, const hknpEvent& event);

// hknpBSCharacterRigidBody::addWorldSubscriptions subscribes this handler to the event "manifold processed".
// A call through a pointer to a virtual member goes through a small function that the compiler makes for slot 4.
extern const EventHandler manifoldProcessedHandler = &hknpCharacterRigidBody::Unk_20;
}   // namespace f4m_141e1f788
