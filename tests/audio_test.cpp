// =========================================================================
// INDICES — Tests audio (énoncé GP-T11 : AU01 à AU03)
// =========================================================================
// Aucun vrai son ici : on remplace la SoundBank par une FakeAudioSink qui
// COMPTE les ordres reçus (voir sound_bank.h). Modèle : SpyCameraController
// dans tests/camera_manager_test.cpp.
//
// AU01 · TEST(Audio, ShotSoundIsTriggeredOnce)
//   Un tir accepté, Espace maintenu 10 pas.
//   Attendu : 1 seul ordre kShot, pas 10.
//
// AU02 · TEST(Audio, CageBreakSoundIsUnique)
//   Une cage d'id 7, seuil de casse 3 m/s, deux événements Enter de 4 puis
//   5 m/s sur la même cage.
//   Attendu : 1 seul ordre kCageBreak, 1 seule demande de suppression.
//
// AU03 · TEST(Audio, GameOverSoundOnEntryOnly)
//   Playing -> GameOver(Win), puis 120 pas dans GameOver.
//   Attendu : 1 seul ordre kWin, aucune répétition.
//   Tu peux réutiliser GameFixture de game_state_test_helpers.h.
//
// Vérification MANUELLE en plus (énoncé) : lancer le jeu et écouter.
// =========================================================================
