#ifndef SIEGE_LAB_BLOCK_H_
#define SIEGE_LAB_BLOCK_H_

// =========================================================================
// INDICES — Block (énoncé M5, tests CO01 à CO03, GO04)
// =========================================================================
//
// RÔLE : classe ABSTRAITE pour toutes les boîtes. Même idée que
// Projectile, mais avec une boîte au lieu d'une sphère.
//
// CE QU'IL FAUT DÉCLARER :
//   - Hérite en public de GameEntity.
//   - Membre : cyclone::CollisionBox m_box;  (m_box.body -> &m_body,
//     m_box.halfSize = la MOITIÉ des dimensions : un pilier de 1×3×1 m a
//     un halfSize de (0.5, 1.5, 0.5)).
//   - Draw() const override : dessine la boîte TOURNÉE (voir block.cpp).
//
// L'INERTIE D'UNE BOÎTE : Cyclone a une fonction toute prête dans
// core.h : Matrix3::setBlockInertiaTensor(halfSizes, masse).
// =========================================================================

#endif  // SIEGE_LAB_BLOCK_H_
