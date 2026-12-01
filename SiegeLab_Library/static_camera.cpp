#include "pch.h"
#include "static_camera.h"

namespace siege_lab
{

namespace
{
constexpr float kOrthographicHeight = 20.0f;  // mètres visibles en haut
}  // namespace

StaticCamera::StaticCamera(
    Vector3 _position, Vector3 _target, StaticProjection _projection)
    : m_position(_position), m_target(_target)
{
  // Le choix de projection est fait une fois pour toutes ici ; c'est la
  // classe mère qui s'en sert ensuite dans GetCamera().
  if (_projection == StaticProjection::kOrthographic)
  {
    SetOrthographic(kOrthographicHeight);
  }
}

void StaticCamera::Update(const InputSnapshot& _input, float _dt)
{
  // Rien à faire : une caméra fixe ignore les entrées.
}

void StaticCamera::Reset()
{
  // Rien à faire : la caméra n'a jamais bougé.
}

Vector3 StaticCamera::GetPosition() const
{
  return m_position;
}

Vector3 StaticCamera::GetTarget() const
{
  return m_target;
}

}  // namespace siege_lab
