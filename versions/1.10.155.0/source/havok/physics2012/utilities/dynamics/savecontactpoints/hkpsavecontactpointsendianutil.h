#pragma once

class hkBool;
class hkVector4f;
class hkpBoxBoxManifold;
class hkpContactPointProperties;
class hkpGskCache;
struct hkpAgent1nMachinePaddedEntry;
struct hkpAgent1nMachineTimEntry;
struct hkpAgentEntry;
struct hkpAgentNnMachinePaddedEntry;
struct hkpAgentNnMachineTimEntry;
struct hkpCapsuleTriangleCache3;
struct hkpGskManifold;
struct hkpProcessCollisionInput;
struct hkpSerializedAgentNnEntry;
struct hkpSerializedTrack1nInfo;

class hkpSaveContactPointsEndianUtil {
public:
    static void swapEndianTypeInCollisionEntry(const hkpProcessCollisionInput *, hkpSerializedAgentNnEntry &);
    static void swapEndianTypeInEntry(const hkpProcessCollisionInput *, hkpAgentEntry *, hkpSerializedTrack1nInfo &, hkBool, int &, bool &);
    static void swapEndianTypeIn1nTrack(const hkpProcessCollisionInput *, hkpSerializedTrack1nInfo &);
    static void reverseBytes(void *, int);
    static void swapEndianType(hkpContactPointProperties *);
    static void swapEndianType(hkpGskManifold *);
    static void swapEndianType(hkpGskCache *);
    static void swapEndianType(hkpCapsuleTriangleCache3 *);
    static void swapEndianType(hkpBoxBoxManifold *);
    static void swapEndianType(hkpAgent1nMachinePaddedEntry *);
    static void swapEndianType(hkpAgent1nMachineTimEntry *);
    static void swapEndianType(hkpAgentNnMachinePaddedEntry *);
    static void swapEndianType(hkpAgentNnMachineTimEntry *);
    static void swapEndianType(hkVector4f &);
    static void swapEndianType(float &);
    static void swapEndianType(unsigned int &);
    static void swapEndianType(unsigned short &);
};
