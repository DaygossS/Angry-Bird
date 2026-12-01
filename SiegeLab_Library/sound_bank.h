#ifndef SIEGE_LAB_SOUND_BANK_H_
#define SIEGE_LAB_SOUND_BANK_H_

// =========================================================================
// INDICES — SoundBank + IAudioSink (énoncé M11, tests AU01 à AU03)
// =========================================================================
//
// LE PROBLÈME : les tests GoogleTest tournent SANS carte son (énoncé :
// « audio commands, no audio device »). On ne peut donc pas tester
// directement PlaySound() de raylib.
//
// LA SOLUTION (même idée que FakeCameraController) : une INTERFACE.
//
// 1. Une enum class SoundId : kShot, kImpact, kCageBreak, kWin, kLose,
//    puis kCount en dernier (comme InputAction dans game_controller.h).
//
// 2. Une interface IAudioSink (« là où vont les sons ») :
//      virtual ~IAudioSink() = default;
//      virtual void Play(SoundId _id) = 0;
//
// 3. SoundBank : public IAudioSink — la VRAIE, utilisée dans le jeu :
//      - Load() : charge les fichiers avec LoadSound("shot.wav")...
//        (dossier resources/, déjà trouvé par SearchAndSetResourceDir) ;
//      - Play(id) override : PlaySound(m_sounds[index de id]) ;
//      - Unload() : UnloadSound sur chaque son ;
//      - membre : std::array<Sound, nombre de sons> m_sounds{};
//
// 4. Dans les tests : une FakeAudioSink : public IAudioSink qui ne joue
//    rien, mais COMPTE les Play() reçus par SoundId. Le test vérifie
//    alors « 1 seul kShot », « 1 seul kCageBreak »...
//
// ⚠️ ORDRE OBLIGATOIRE (énoncé M11, étape 3) :
//    InitAudioDevice()  -> AVANT tout LoadSound()
//    UnloadSound()      -> AVANT CloseAudioDevice()
//    Dans le main : InitAudioDevice() juste après InitWindow(), et
//    CloseAudioDevice() juste avant CloseWindow(). Le GameController
//    (qui possède la SoundBank) est créé et détruit entre les deux.
//
// 💡 Où trouver des sons gratuits et courts ? Cherche « sfxr » ou
// « jsfxr » : un site qui génère des petits bruitages de jeu en .wav.
// =========================================================================

#endif  // SIEGE_LAB_SOUND_BANK_H_
