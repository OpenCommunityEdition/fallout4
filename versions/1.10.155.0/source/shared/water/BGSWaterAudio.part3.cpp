// @f4 0x1407d32f0
// BGSWaterAudio::UpdateExteriorAutoWaterAudio   bgswateraudio.cpp:208
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <float.h>
#include <new>

class BGSWaterAudio : public BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer> {
public:
    void UpdateExteriorAutoWaterAudio();
};

struct COORD_DATA {
    float fX, fY, fBlockX, fBlockY;
    int iBlockX, iBlockY, iBlockIndex;
    float fFracX, fFracY;
    int iCellX, iCellY, iCellBlockIndex;
    NiPoint3 kPoint;
    int iClosestVertex, aiVertex[3];
    bool bUpperTriangle, bSwapAxes;
};

class TESObjectLAND {
public:
    bool GetCoordData(COORD_DATA*, const NiPoint3&, unsigned int) const;
    bool GetLandHeight(int, int, float&);
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};
class BGSSoundDescriptorForm {
public:
    char form[0x20];
    BSISoundDescriptor descriptor;
    float GetMaxAudibleDistance() const;
};
class TESWaterForm {
public:
    char waterProperties[0xa8];
    BGSSoundDescriptorForm* pWaterSound;
    BGSSoundDescriptorForm* GetWaterSound() const { return pWaterSound; }
    bool GetSoundDirectional() const;
};

class TESObjectCELL {
public:
    char cellData[0x40];
    unsigned short sCellFlags;
    bool TestFlag(unsigned bit) const { return ((sCellFlags >> bit) & 1) != 0; }
    TESWaterForm* GetWaterType() const;
    bool IsPointInCellExterior(const NiPoint3&);
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3&) const;
};
class TES {
public:
    char worldData[0x58];
    TESObjectCELL* pInteriorCell;
    TESWorldSpace* GetWorldSpace() const;
};

class BSSoundHandle {
public:
    bool SetStaticAttenuation(unsigned short);
    bool SetPosition(const NiPoint3&);
    bool SetVolume(float);
    bool IsPlaying() const;
    bool FadeInPlay(unsigned short);
};

class BSAudio;
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3&) const;
    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned,
                        BSISoundDescriptor::ExtraResolutionData*);
};
class BSAudio : public BSAudioManager {};
extern BSAudio& BSAudioManager_QInstance(); // BSAudioManager::QPlatformInstance
extern const NiPoint3& BSAudioManager_GetListenerPosition(const BSAudioManager*); // GetListenerFront
extern unsigned int BSSoundHandle_IsValid(const BSSoundHandle*); // GetSoundType
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }

template<> class BSTSmallArrayHeapAllocator<108> {
public:
    unsigned capacity;
    union {
        NiPoint3* heap;
        unsigned char local[108];
    };
    NiPoint3* QBuffer() {
        return capacity & 0x80000000 ? reinterpret_cast<NiPoint3*>(local) : heap;
    }
};
typedef BSTSmallArrayHeapAllocator<108> WaterAllocator;
struct WaterSamples : BSTArray<NiPoint3, WaterAllocator> {
    __forceinline void Add(const NiPoint3& point) {
        BSTArrayAllocatorFunctor<WaterAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity & 0x7fffffff, sizeof(NiPoint3));
        if (index != UINT32_MAX)
            new (QBuffer() + index) NiPoint3(point);
    }
};

struct SampleFilter {
    const NiPoint3& listener;
    float& maxDistance;
    NiPoint3*& farthest;
    NiPoint3& location;
    float& radiusSquared;
};
struct FarthestFilter { NiPoint3*& farthest; };
// ConditionalRemove receives each set of captures by address.
extern void BSTArray_ConditionalRemove(WaterSamples*, const SampleFilter&, bool);
extern void BSTArray_ConditionalRemove_2(WaterSamples*, const FarthestFilter&, bool);
extern void EndSoundsIfPlaying_f(); // EndSoundsIfPlaying

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern TES* tes_f;
extern bool DAT_145a579f0;
extern unsigned DAT_143749fa0, DAT_145a579e8, DAT_145a579ec, DAT_143749f88;
extern WaterSamples DAT_143749fe0;
extern BGSSoundDescriptorForm* DAT_145a579e0;
extern NiPoint3 DAT_145a57a00;
extern BSSoundHandle DAT_143749fc8, DAT_143749fd0;
extern unsigned short DAT_143749fb8;
extern float DAT_143749f58;

// src: PC_PDB_2019 0x1407d3300
void BGSWaterAudio::UpdateExteriorAutoWaterAudio()
{
    MemoryContext context(0x2f);
    TESWorldSpace* world = tes_f->GetWorldSpace();
    if (!DAT_145a579f0 || tes_f->pInteriorCell || !world) {
        EndSoundsIfPlaying_f();
        return;
    }

    const NiPoint3& listener = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
    TESObjectCELL* cell = world->GetCellFromWorldCoord(listener);
    TESWaterForm* water = cell ? cell->GetWaterType() : nullptr;
    BGSSoundDescriptorForm* sound = water ? water->GetWaterSound() : nullptr;
    if (!sound)
        return;

    float radius = sound->GetMaxAudibleDistance();
    float diameter = radius * 2.0f;
    float step = diameter / (DAT_143749fa0 - 1);
    bool directional = water->GetSoundDirectional();
    float offset = -1.0f * radius;
    NiPoint3 waterLocation;
    // Keep the sample alive through filtering before advancing the grid cursor.
    {
        NiPoint3 samplePoint;
        samplePoint.x = listener.x + (offset + DAT_145a579e8 * step);
        samplePoint.y = listener.y + (offset + DAT_145a579ec * step);
        samplePoint.z = FLT_MAX;
        waterLocation = NiPoint3::ZERO;
        if (!cell->IsPointInCellExterior(samplePoint))
            cell = world->GetCellFromWorldCoord(samplePoint);

        if (cell && cell->TestFlag(1)) {
            TESObjectLAND* land = cell->GetLand();
            COORD_DATA coord;
            if (land && land->GetCoordData(&coord, samplePoint, 0) &&
                land->GetLandHeight(coord.iBlockIndex, coord.iClosestVertex, samplePoint.z) &&
                samplePoint.z <= cell->GetExteriorWaterHeight())
                DAT_143749fe0.Add(samplePoint);

            if (DAT_145a579e0 != sound) {
                EndSoundsIfPlaying_f();
                DAT_145a579e0 = sound;
            }
        }

        if (DAT_143749fe0.size) {
            float count = float(DAT_143749fe0.size);
            NiPoint3* pmaxPnt = nullptr;
            float fmaxSqrDist = FLT_MIN;
            float fsqWaterRadius = radius * radius;
            SampleFilter filter = { listener, fmaxSqrDist, pmaxPnt, waterLocation, fsqWaterRadius };
            BSTArray_ConditionalRemove(&DAT_143749fe0, filter, true);
            if (pmaxPnt && DAT_143749fe0.size > DAT_143749f88) {
                FarthestFilter remove = { pmaxPnt };
                BSTArray_ConditionalRemove_2(&DAT_143749fe0, remove, false);
            }
            waterLocation *= 1.0f / count;

            BSSoundHandle& direct = DAT_143749fc8;
            BSSoundHandle& ambient = DAT_143749fd0;
            if (!static_cast<uint8_t>(BSSoundHandle_IsValid(&direct)) && directional) {
                float distance = BSAudioManager_QInstance().GetListenerDistance(waterLocation);
                BSAudioManager_QInstance().GetSoundHandle(direct, sound->descriptor, distance, 1, nullptr);
            } else {
                waterLocation += DAT_145a57a00;
                waterLocation *= 0.5f;
            }

            if (!static_cast<uint8_t>(BSSoundHandle_IsValid(&ambient))) {
                float distance = BSAudioManager_QInstance().GetListenerDistance(waterLocation);
                BSAudioManager_QInstance().GetSoundHandle(ambient, sound->descriptor, distance, 6, nullptr);
                if (directional)
                    ambient.SetStaticAttenuation(DAT_143749fb8);
            }

            direct.SetPosition(waterLocation);
            ambient.SetPosition(waterLocation);
            DAT_145a57a00 = waterLocation;
            float volume = float(DAT_143749fe0.size) / (2 * DAT_143749fa0);
            ambient.SetVolume(volume);
            direct.SetVolume(1.0f - volume);
            if (!direct.IsPlaying())
                direct.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(DAT_143749f58));
            if (!ambient.IsPlaying())
                ambient.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(DAT_143749f58));
        } else {
            EndSoundsIfPlaying_f();
        }
    }

    DAT_145a579e8 = (DAT_145a579e8 + 1) % DAT_143749fa0;
    if (!DAT_145a579e8)
        DAT_145a579ec = (DAT_145a579ec + 1) % DAT_143749fa0;
}
