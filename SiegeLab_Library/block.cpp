#include "pch.h"
#include "block.h"

#include "rlgl.h"

#include "physics_world.h"

namespace siege_lab
{

namespace
{
constexpr float kPillarMass = 3.0f;
constexpr float kCubeMass = 1.5f;
}  // namespace

void Block::RegisterPhysics(PhysicsWorld& _world)
{
  _world.RegisterBox(m_id, &m_body, &m_box);
}

void Block::Draw() const
{
  // La boîte suit la position ET la rotation du corps Cyclone
  float transform[16];
  m_body.getGLTransform(transform);
  const ::Vector3 size = ToRaylib(m_box.halfSize * 2.0f);
  rlPushMatrix();
  rlMultMatrixf(transform);
  DrawCube({0.0f, 0.0f, 0.0f}, size.x, size.y, size.z, GetColor());
  DrawCubeWires({0.0f, 0.0f, 0.0f}, size.x, size.y, size.z, DARKGRAY);
  rlPopMatrix();
}

bool Block::GetGhostObstacle(GhostObstacle& _obstacle) const
{
  _obstacle.position = m_body.getPosition();
  _obstacle.orientation = m_body.getOrientation();
  _obstacle.half_size = m_box.halfSize;
  return true;
}

cyclone::Vector3 Block::GetHalfSize() const
{
  return m_box.halfSize;
}

float Block::GetMass() const
{
  return m_body.getInverseMass() > 0.0f
             ? static_cast<float>(m_body.getMass())
             : 0.0f;
}

void Block::ConfigureBox(const cyclone::Vector3& _position,
                         const cyclone::Vector3& _half_size, float _mass)
{
  cyclone::Matrix3 tensor;
  tensor.setBlockInertiaTensor(_half_size, _mass > 0.0f ? _mass : 1.0f);
  SetupBody(_position, _mass, tensor);
  m_box.body = &m_body;
  m_box.halfSize = _half_size;
  m_box.calculateInternals();
}

void PillarBlock::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureBox(_position, cyclone::Vector3(0.5f, 1.5f, 0.5f), kPillarMass);
}

Color PillarBlock::GetColor() const
{
  return DARKBLUE;
}

void CubeBlock::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureBox(_position, cyclone::Vector3(0.5f, 0.5f, 0.5f), kCubeMass);
}

Color CubeBlock::GetColor() const
{
  return SKYBLUE;
}

void CageBlock::ConfigurePhysics(const cyclone::Vector3& _position)
{
  ConfigureBox(_position, cyclone::Vector3(0.35f, 0.65f, 0.5f), 0.0f);
}

void CageBlock::Draw() const
{
  // Une seule boîte de collision, dessinée comme une cage à barreaux
  const ::Vector3 center = ToRaylib(m_body.getPosition());
  const ::Vector3 size = ToRaylib(m_box.halfSize * 2.0f);
  DrawCube(center, size.x, size.y, size.z, Fade(GetColor(), 0.25f));
  DrawCubeWires(center, size.x, size.y, size.z, GetColor());
  for (int bar = -1; bar <= 1; ++bar)
  {
    const float z = center.z + bar * size.z * 0.33f;
    DrawCube({center.x, center.y, z}, size.x * 1.02f, size.y, 0.04f,
             GetColor());
  }
}

Color CageBlock::GetColor() const
{
  return RED;
}

}  // namespace siege_lab
