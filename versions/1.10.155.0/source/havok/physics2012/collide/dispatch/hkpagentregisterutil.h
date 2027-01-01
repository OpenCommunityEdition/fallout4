#pragma once

class hkpCollisionDispatcher;

class hkpAgentRegisterUtil {
public:
    static void registerAllAgents(hkpCollisionDispatcher *);
    static void _registerBvTreeAgents(hkpCollisionDispatcher *);
    static void _registerTerminalAgents(hkpCollisionDispatcher *);
    static void _registerListAgents(hkpCollisionDispatcher *);
};
