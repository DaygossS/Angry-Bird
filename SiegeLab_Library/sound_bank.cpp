#include "pch.h"
#include "sound_bank.h"

#include <cmath>
#include <vector>

namespace siege_lab
{
namespace
{
constexpr int kSampleRate = 44100;
constexpr float kTwoPi = 6.2831853f;

struct ToneShape
{
  float start_frequency;
  float end_frequency;
  float duration;
  float noise;
  float volume;
};

// Fréquence début, fréquence fin, durée, bruit, volume

constexpr ToneShape kShapes[kSoundCount] = {
    {900.0f, 200.0f, 0.18f, 0.15f, 0.45f},
    {160.0f, 60.0f, 0.15f, 0.60f, 0.70f},
    {500.0f, 80.0f, 0.45f, 0.90f, 0.70f},
    {440.0f, 880.0f, 0.60f, 0.00f, 0.45f},
    {440.0f, 110.0f, 0.80f, 0.00f, 0.45f},
};

std::vector<short> SynthesizeSamples(const ToneShape& _shape)
{
  const int sample_count = static_cast<int>(_shape.duration * kSampleRate);
  std::vector<short> samples(static_cast<std::size_t>(sample_count));
  float phase = 0.0f;
  for (int i = 0; i < sample_count; ++i)
  {
    const float progress = static_cast<float>(i) / sample_count;
    const float frequency = _shape.start_frequency
        + (_shape.end_frequency - _shape.start_frequency) * progress;
    phase += kTwoPi * frequency / kSampleRate;
    const float tone = std::sin(phase);
    const float noise = GetRandomValue(-1000, 1000) / 1000.0f;
    const float mix = tone * (1.0f - _shape.noise) + noise * _shape.noise;
    // Volume qui décroît pour éviter un clic à la fin du son
    const float envelope = 1.0f - progress;
    samples[static_cast<std::size_t>(i)] =
        static_cast<short>(mix * envelope * _shape.volume * 32767.0f);
  }
  return samples;
}

Sound MakeSound(const ToneShape& _shape)
{
  std::vector<short> samples = SynthesizeSamples(_shape);
  Wave wave = {};
  wave.frameCount = static_cast<unsigned int>(samples.size());
  wave.sampleRate = kSampleRate;
  wave.sampleSize = 16;
  wave.channels = 1;
  wave.data = samples.data();
  return LoadSoundFromWave(wave);
}

}  // namespace

SoundBank::~SoundBank()
{
  Unload();
}

void SoundBank::Load()
{
  if (m_is_loaded || !IsAudioDeviceReady())
  {
    return;
  }
  for (int i = 0; i < kSoundCount; ++i)
  {
    m_sounds[static_cast<std::size_t>(i)] = MakeSound(kShapes[i]);
  }
  m_is_loaded = true;
}

void SoundBank::Unload()
{
  if (!m_is_loaded)
  {
    return;
  }
  for (Sound& sound : m_sounds)
  {
    UnloadSound(sound);
  }
  m_is_loaded = false;
}

void SoundBank::Play(SoundId _id)
{
  if (m_is_loaded)
  {
    PlaySound(m_sounds[static_cast<std::size_t>(_id)]);
  }
}

bool SoundBank::IsLoaded() const
{
  return m_is_loaded;
}

}  // namespace siege_lab
