#ifndef SIEGE_LAB_I_CAMERA_CONTROLLER_H_
#define SIEGE_LAB_I_CAMERA_CONTROLLER_H_

#include "raylib.h"

#include "input_snapshot.h"

namespace siege_lab
{

// Classe mère de toutes les caméras (énoncé M1).
// Chaque caméra fille ne fournit que SA position et SA cible ;
// GetCamera() est écrite UNE seule fois ici pour toutes les caméras
// (avant, chaque caméra avait la sienne + le fichier camera_utils).
class ICameraController
{
 public:
  virtual ~ICameraController() = default;

  // Appelée une fois par frame avec les entrées du joueur.
  virtual void Update(const InputSnapshot& _input, float _dt) = 0;
  // Remet la caméra dans son état de départ.
  virtual void Reset() = 0;
  // Où est la caméra, et quel point elle regarde.
  virtual Vector3 GetPosition() const = 0;
  virtual Vector3 GetTarget() const = 0;

  // Caméra raylib prête pour BeginMode3D(), construite à partir de
  // GetPosition() et GetTarget() de la caméra fille.
  Camera3D GetCamera() const;

 protected:
  // Passe en vue orthographique : _visible_height mètres visibles en haut.
  // Réservé aux caméras filles (ex. StaticCamera), d'où le « protected ».
  void SetOrthographic(float _visible_height);

 private:
  int m_projection = CAMERA_PERSPECTIVE;
  float m_fovy = 45.0f;  // angle en degrés (perspective)
                         // ou hauteur visible en mètres (orthographique)
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_I_CAMERA_CONTROLLER_H_
