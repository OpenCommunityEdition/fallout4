// @f4 0x141afc250
// BSXAudio2GameSound::SetupDefaultOutputMatrices   bsxaudio2gamesound.cpp:1633
#include <stddef.h>

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
void *MemoryManager_Allocate(HeapManager *, size_t, unsigned, bool);

enum SampleHeap { sampleHeap };
inline void *operator new[](size_t size, SampleHeap) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}
typedef float Sample;
struct SampleSource {
  char metadata[16];
  unsigned count;
};
struct SampleParameters;
extern SampleSource *BSXAudio2GameSound_pAudioImplementation;
extern Sample *DAT_145b0d710, *DAT_145b0d718;
extern const SampleParameters DefaultMonoOutputC, DefaultStereoOutputLeftC, DefaultStereoOutputRightC;
unsigned BSXAudio2Audio_QChannelMask(SampleSource *);
void MixToSpeakerConfig(const SampleParameters *, unsigned, Sample *);
struct ScratchSamples {
  Sample *data;
};
void MemoryManager_AutoScrapBuffer_ctor(ScratchSamples *, size_t, unsigned);
void MemoryManager_AutoScrapBuffer_dtor(ScratchSamples *);

void BSXAudio2GameSound_SetupDefaultOutputMatrices() {
  unsigned count = BSXAudio2GameSound_pAudioImplementation->count;
  DAT_145b0d710 = new (sampleHeap) Sample[count];
  DAT_145b0d718 = new (sampleHeap) Sample[count * 2];
  MixToSpeakerConfig(&DefaultMonoOutputC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), DAT_145b0d710);
  ScratchSamples scratch;
  MemoryManager_AutoScrapBuffer_ctor(&scratch, sizeof(Sample) * count, 8);
  Sample *values = scratch.data;
  MixToSpeakerConfig(&DefaultStereoOutputLeftC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), scratch.data);
  for (unsigned i = 0; i < count; ++i)
    DAT_145b0d718[2 * i] = values[i];
  MixToSpeakerConfig(&DefaultStereoOutputRightC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), values);
  for (unsigned i = 0; i < count; ++i)
    DAT_145b0d718[2 * i + 1] = values[i];
  MemoryManager_AutoScrapBuffer_dtor(&scratch);
}
