#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418e0c30
// hkbModifierUtils::handleEvent   hkbmodifierutils.cpp:120
namespace f4m_1418e0c40 {
class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkbNode;
class hkbBehaviorGraph
{
public:
    char pad[0x1ae];
    bool m_flag;
};

class hkbCharacter
{
public:
    char pad[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbEventBase
{
public:
    hkbEventBase() {}
    hkbEventBase(const hkbEventBase& o) : m_id(o.m_id), m_payload(o.m_payload) {}
    int m_id;
    void* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : hkbEventBase(o), m_sender(o.m_sender) {}
    hkbNode* m_sender;
};

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    bool m_enable;
};

class hkbModifierUtils
{
public:
    static void handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e);
private:
    static void enableModifier(const hkbContext& context, hkbModifier& modifier);
    static bool disableModifier(const hkbContext& context, hkbModifier& modifier);
};

// src: PC_PDB_2019 0x1418e0c40
void hkbModifierUtils::handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e)
{
    hkStringPtr errorString;
    hkbBehaviorGraph* root = context.m_rootBehavior;
    if (!root)
        root = context.m_character->m_behaviorGraph;
    if (!root->m_flag || modifier.isValid(context.m_character, errorString))
    {
        if (modifier.m_enable)
        {
            enableModifier(context, modifier);
            modifier.handleEvent(context, e);
        }
        else
        {
            disableModifier(context, modifier);
        }
    }
}
}   // namespace f4m_1418e0c40

// @f4 0x1418e0cf0
// hkbModifierUtils::update   hkbmodifierutils.cpp:142
namespace f4m_1418e0d00 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142dba830[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void beginList(const char *label, const char *first) {
    struct ListCommand : TimerCommand {
      const char *m_first;
    };
    if (m_end < m_capacityMinus16) {
      ListCommand *command = reinterpret_cast<ListCommand *>(m_end);
      command->m_command = label;
      command->m_first = first;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hkbSyncVariableSetup;
class hkbBehaviorGraph {
public:
  char m_graphState[430];
  bool m_checkNodeValidity;
};
class hkbCharacter {
public:
  char m_drivers[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
class hkbBindableCollector;
class hkbEvent;
class hkbNodeInfo;
class hkbModifier : public hkReferencedObject {
public:
  virtual void collectBindables(hkbBindableCollector &);
  virtual unsigned copyVariablesToMembers(hkbSyncVariableSetup &,
                                          hkbBehaviorGraph &, bool);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, hkbEvent);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  struct ChildrenInfo;
  virtual void getChildren(int, ChildrenInfo &);
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
  char m_nodeData[64];
  bool m_enable;
};
class hkbModifierUtils {
  static void enableModifier(const hkbContext &, hkbModifier &);
  static bool disableModifier(const hkbContext &, hkbModifier &);

public:
  static void update(const hkbContext &, hkbModifier &, float,
                     hkbSyncVariableSetup &);
};

// src: PC_PDB_2019 0x1418e0d00
void hkbModifierUtils::update(const hkbContext &context, hkbModifier &modifier,
                              float timestep,
                              hkbSyncVariableSetup &syncVariableSetup) {
  hkMonitorStream::getInstance().beginList("LthkbModifierUtils::update",
                                           "StcopyVariablesToMembers");
  unsigned bindings = modifier.copyVariablesToMembers(syncVariableSetup,
                                                      *context.root(), false);
  hkStringPtr errorString;
  if (!context.root()->m_checkNodeValidity ||
      modifier.isValid(context.m_character, errorString)) {
    if (modifier.m_enable) {
      hkMonitorStream::getInstance().timer("StactivateModifier");
      enableModifier(context, modifier);
      hkMonitorStream::getInstance().timer("Stmodifier.update");
      modifier.update(context, timestep);
    } else {
      hkMonitorStream::getInstance().timer("StdeactivateModifier");
      bindings = bindings && disableModifier(context, modifier);
    }
    if (bindings) {
      hkMonitorStream::getInstance().timer("StcopyVariablesToMembers OUTPUT");
      modifier.copyVariablesToMembers(syncVariableSetup, *context.root(), true);
    }
  }
  hkMonitorStream::getInstance().timer(DAT_142dba830);
}
}   // namespace f4m_1418e0d00

// @f4 0x1418e0f50
// hkbModifierUtils::enableModifier   hkbmodifierutils.cpp:189
namespace f4m_1418e0f60 {
class hkbNode;
class hkbBehaviorGraph {
public:
    hkbNode *getNodeTemplate(const hkbNode *nodeClone) const;
};
class hkbCharacter {
public:
    char m_pad[0x80];
    hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    hkbBehaviorGraph *getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
    __forceinline void *operator new(hk_size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    hkbNodeInfo(hkbNode *nodeClone) {
        m_nodeTemplate = 0;
        m_nodeClone = nodeClone;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = FLAG_NONE;
    }
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    enum Flags { FLAG_NONE = 0, FLAG_IS_MODIFIER_ENABLED = 1 << 6 };
    hkFlags<Flags, hkInt8> m_flags;
    bool isModifierEnabled() const { return m_flags.anyIsSet(FLAG_IS_MODIFIER_ENABLED); }
    void setIsModifierEnabled() { m_flags.orWith(FLAG_IS_MODIFIER_ENABLED); }
};

class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet *m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo *m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
    hkBool m_enable, m_padModifier[3];
};

class hkbModifierUtils {
public:
    static void enableModifier(const hkbContext &context, hkbModifier &modifier);
};

// src: PC_PDB_2019 0x1418e0f60
void hkbModifierUtils::enableModifier(const hkbContext &context, hkbModifier &modifier) {
    if (modifier.m_nodeInfo == 0) {
        modifier.m_nodeInfo = new hkbNodeInfo(&modifier);
    }
    hkbNodeInfo *nodeInfo = modifier.m_nodeInfo;
    nodeInfo->m_behavior = context.m_behavior;
    nodeInfo->m_nodeTemplate = context.getRootBehavior()->getNodeTemplate(&modifier);
    if (!nodeInfo->isModifierEnabled()) {
        nodeInfo->setIsModifierEnabled();
    }
}
}   // namespace f4m_1418e0f60
