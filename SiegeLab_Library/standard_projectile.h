#ifndef SIEGE_LAB_STANDARD_PROJECTILE_H_
#define SIEGE_LAB_STANDARD_PROJECTILE_H_

// =========================================================================
// INDICES — StandardProjectile (énoncé M3, test GO03)
// =========================================================================
//
// RÔLE : le projectile normal. Hérite en public de Projectile.
// Il ne fait QU'UNE chose : ConfigurePhysics() override, avec son profil.
//
// PROFIL DE L'ÉNONCÉ : masse 1 kg, rayon 0.28 m.
// Mets ces deux valeurs en constantes constexpr (kStandardMass...) dans
// le .cpp, comme kOrthographicHeight dans static_camera.cpp.
//
// ConfigurePhysics() :
//   - setMass(masse) sur le corps ;
//   - le rayon de la sphère ;
//   - L'INERTIE (résistance à la rotation) d'une sphère pleine :
//       I = 2/5 × masse × rayon²  (la même valeur sur les 3 axes)
//     Crée un cyclone::Matrix3, règle-la avec setInertiaTensorCoeffs
//     (regarde core.h), puis body.setInertiaTensor(matrice).
//   - la gravité : setAcceleration(0, -9.81, 0) ;
//   - l'amortissement : setDamping(linéaire, angulaire).
//
// 💡 Le calcul d'inertie est IDENTIQUE pour les deux projectiles (seuls
// masse et rayon changent) -> il a plutôt sa place dans Projectile,
// dans une fonction protégée appelée par les deux filles.
// =========================================================================

#endif  // SIEGE_LAB_STANDARD_PROJECTILE_H_
