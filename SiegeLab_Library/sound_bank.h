#ifndef SIEGE_LAB_SOUND_BANK_H_
#define SIEGE_LAB_SOUND_BANK_H_

#include <array>

#include "raylib.h"

namespace siege_lab
{
enum class SoundId
{
  kShot,
  kImpact,
  kCageBreak,
  kWin,
  kLose,
  kCount
};
inline constexpr int kSoundCount = static_cast<int>(SoundId::kCount);

class IAudioSink
{
 public:
  virtual ~IAudioSink() = default;
  virtual void Play(SoundId _id) = 0;
};

class SoundBank : public IAudioSink
{
 public:
  SoundBank() = default;
  ~SoundBank() override;
  SoundBank(const SoundBank&) = delete;
  SoundBank& operator=(const SoundBank&) = delete;

  void Load();
  void Unload();
  void Play(SoundId _id) override;
  bool IsLoaded() const;

 private:
  std::array<Sound, kSoundCount> m_sounds{};
  bool m_is_loaded = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_SOUND_BANK_H_
