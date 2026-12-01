#ifndef SIEGE_LAB_SCENE_OBJECTS_H_
#define SIEGE_LAB_SCENE_OBJECTS_H_

// =========================================================================
// INDICES — SceneObjects (énoncé : pool générique + M3, tests GO01, GO05,
// GO06)
// =========================================================================
//
// RÔLE : c'est le PROPRIÉTAIRE de toutes les entités du jeu. Il les range
// dans ton ObjectPool (object_pool.h) et les retrouve par leur EntityId.
//
// CE QU'IL FAUT DÉCLARER :
//   - Un membre ObjectPool<..., capacité> m_pool;
//   - CreateEntity<T>() : une fonction TEMPLATE qui crée un T (par ex.
//     StandardProjectile) dans le pool et renvoie son EntityId.
//     C++20 : elle doit REFUSER les types qui n'héritent pas de
//     GameEntity (test GO06 : CreateEntity<int>() ne doit pas compiler).
//     Cherche « requires » et std::derived_from (en-tête <concepts>).
//   - Get(EntityId) : renvoie un GameEntity* (nullptr si l'id est périmé
//     -> ton pool le gère déjà !).
//   - RequestRemove(EntityId) + FlushRemovals() : on ne détruit JAMAIS
//     un objet pendant que la physique tourne ; on note la demande, et on
//     détruit tout entre deux pas (énoncé : « deferred removal »).
//   - ForEach(...) pour dessiner toutes les entités : chacune appelle SA
//     version de Draw() grâce au polymorphisme (pas de if sur le type,
//     pas de dynamic_cast — c'est interdit par l'énoncé).
//
// ⚠️ PAS DE std::unique_ptr (confirmé par le prof). Deux façons de faire :
//   a) UN POOL PAR TYPE CONCRET : ObjectPool<StandardProjectile, N>,
//      ObjectPool<PillarBlock, N>... Les objets sont rangés directement
//      dans le pool, sans pointeur. Simple et sûr, mais un pool par type.
//   b) UN SEUL POOL DE POINTEURS BRUTS : ObjectPool<GameEntity*, N>.
//      CreateEntity<T> fait « new T », et la destruction fait « delete ».
//      C'est là que le destructeur VIRTUEL de GameEntity est vital :
//      sans lui, delete sur un GameEntity* oublie la partie fille.
//   Le (a) est plus facile pour débuter.
//
// 💡 Fais SceneObjects EN DERNIER : d'abord un projectile et des blocs
// qui marchent en variables simples dans le main, ensuite on les range.
// =========================================================================

#endif  // SIEGE_LAB_SCENE_OBJECTS_H_
