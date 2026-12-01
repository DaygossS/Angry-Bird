#ifndef SIEGE_LAB_CAMERA_MANAGER_H_
#define SIEGE_LAB_CAMERA_MANAGER_H_

#include <array>

#include "raylib.h"

#include "i_camera_controller.h"
#include "input_snapshot.h"

namespace siege_lab
{

// Garde la liste des caméras et la caméra active (énoncé M1, CAM06).
// Le manager NE POSSÈDE PAS les caméras : elles sont créées ailleurs
// (GameController, ou un test) ; il garde juste leurs adresses.
//
// Au lieu d'un if (IsKeyPressed(...)) par caméra, on range les caméras
// dans un TABLEAU et une seule touche passe à la suivante.
class CameraManager
{
 public:
  static constexpr int kMaxCameras = 8;

  // Ajoute une caméra à la fin du tableau. La première ajoutée devient
  // active. Renvoie false si le tableau est plein.
  bool AddCamera(ICameraController* _controller);
  // Active la caméra suivante du tableau (après la dernière : la 1re).
  void NextCamera();
  // Active n'importe quelle caméra, même hors du tableau (test CAM06).
  void SetActive(ICameraController* _controller);

  // Si _input.next_camera_pressed : NextCamera(). Puis transmet les
  // entrées à la caméra active.
  void Update(const InputSnapshot& _input, float _dt);
  Camera3D GetCamera() const;
  bool HasActive() const;
  int GetCameraCount() const;

 private:
  std::array<ICameraController*, kMaxCameras> m_cameras{};
  int m_camera_count = 0;
  int m_active_index = 0;
  ICameraController* m_active = nullptr;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_CAMERA_MANAGER_H_
