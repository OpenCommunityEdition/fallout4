#pragma once

class hkbGenerator;
class hkbGeneratorSyncInfo;
template <class T> class hkLocalArray;
template <class T> class hkLocalBuffer;

class hkbSyncUtils {
public:
    static int computeCommonSyncPoints(hkbGeneratorSyncInfo **, int, int *);
    static void computePlaybackSpeeds(hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo *);
    static void computePlaybackSpeedsVelocityBased(hkbGenerator **, hkbGeneratorSyncInfo **, float *, int, hkbGenerator **, hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo *);
protected:
    static hkbGeneratorSyncInfo * findAndInitializeSyncData(hkbGeneratorSyncInfo *, int, hkLocalArray<float> &, hkLocalArray<hkbGeneratorSyncInfo *> &, hkLocalBuffer<float> &, hkLocalArray<int> &, float &);
    static void updatePlaybackSpeeds(hkLocalArray<hkbGeneratorSyncInfo *> &, hkbGeneratorSyncInfo *, hkbGeneratorSyncInfo *, hkLocalBuffer<float> &, float, const hkLocalArray<int> &);
};
