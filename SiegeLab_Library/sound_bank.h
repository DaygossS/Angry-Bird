#ifndef SIEGE_LAB_SOUND_BANK_H_
#define SIEGE_LAB_SOUND_BANK_H_

#include <array>

#include "raylib.h"

namespace siege_lab
{

// Les sons du jeu (énoncé M11 : tir, impact, cage cassée, victoire,
// défaite). kCount en dernier = le nombre de sons.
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

// =========================================================================
// IAudioSink — « là où partent les ordres de son »
// =========================================================================
// Les tests tournent SANS carte son (énoncé : « audio commands, no audio
// device »). Grâce à cette interface, le jeu branche la vraie SoundBank,
// et les tests une fausse qui se contente de COMPTER les ordres reçus.
// Même idée que FakeCameraController dans les tests des caméras.
class IAudioSink
{
 public:
  virtual ~IAudioSink() = default;
  virtual void Play(SoundId _id) = 0;
};

// =========================================================================
// SoundBank — les vrais sons, joués avec raylib
// =========================================================================
// Les sons sont FABRIQUÉS par calcul au chargement (une onde qui glisse
// d'une fréquence à une autre + un peu de bruit), au lieu d'être lus
// depuis des fichiers .wav : rien à télécharger, pas de droits d'auteur,
// et aucun fichier qui pourrait manquer. Pour mettre de « vrais » sons
// plus tard, il suffira de remplacer le contenu de Load() par des
// LoadSound("sounds/shot.wav")...
//
// ⚠️ ORDRE OBLIGATOIRE (énoncé M11) :
//   InitAudioDevice()  -> AVANT Load()
//   Unload()           -> AVANT CloseAudioDevice()
class SoundBank : public IAudioSink
{
 public:
  SoundBank() = default;
  ~SoundBank() override;
  SoundBank(const SoundBank&) = delete;
  SoundBank& operator=(const SoundBank&) = delete;

  void Load();
  void Unload();
  // Ne fait rien si les sons ne sont pas chargés (pas de carte son).
  void Play(SoundId _id) override;
  bool IsLoaded() const;

 private:
  std::array<Sound, kSoundCount> m_sounds{};
  bool m_is_loaded = false;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_SOUND_BANK_H_
