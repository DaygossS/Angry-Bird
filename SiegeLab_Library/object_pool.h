#ifndef SIEGE_LAB_OBJECT_POOL_H_
#define SIEGE_LAB_OBJECT_POOL_H_

#include <array>
#include <cstddef>

#include "entity_id.h"

namespace siege_lab
{

// « Parking » à capacité fixe (énoncé : generic pool, tests P01 à P05).
// - Chaque case (Slot) garde une valeur, un drapeau « occupée » et une
//   génération.
// - Une valeur ne bouge jamais en mémoire : son adresse reste stable.
// - Détruire une valeur incrémente la génération de sa case : un vieil
//   EntityId est alors refusé par Get() au lieu de rendre le nouvel objet.
// - Pour les entités du jeu (pas de unique_ptr, consigne du prof) :
//   ObjectPool<GameEntity*, N>, la case contient un pointeur.
// T doit pouvoir être construit sans paramètre et copié (int, pointeur...).
template <typename T, int kCapacity>
class ObjectPool
{
  static_assert(kCapacity > 0, "ObjectPool capacity must be positive");

 public:
  ObjectPool() = default;
  // Copier le pool copierait toutes les cases : interdit.
  ObjectPool(const ObjectPool&) = delete;
  ObjectPool& operator=(const ObjectPool&) = delete;

  // Occupe la 1re case libre avec une valeur par défaut (0, nullptr...).
  // On la remplit ensuite avec Get() : *pool.Get(id) = 42;
  // Renvoie un EntityId invalide si le pool est plein.
  EntityId Create()
  {
    for (int slot = 0; slot < kCapacity; ++slot)
    {
      Slot& current = m_slots[ToIndex(slot)];
      if (!current.is_alive)
      {
        current.value = T{};
        current.is_alive = true;
        ++m_live_count;
        return EntityId{slot, current.generation};
      }
    }
    return EntityId{};
  }

  // nullptr si l'id est invalide, détruit ou périmé.
  T* Get(EntityId _id)
  {
    return IsLive(_id) ? &m_slots[ToIndex(_id.slot)].value : nullptr;
  }

  const T* Get(EntityId _id) const
  {
    return IsLive(_id) ? &m_slots[ToIndex(_id.slot)].value : nullptr;
  }

  // Libère la case. false si l'id ne correspond à aucun objet vivant.
  // ⚠️ Avec ObjectPool<GameEntity*, N>, fais « delete » sur le pointeur
  // AVANT Destroy(), sinon l'objet est perdu en mémoire (fuite).
  bool Destroy(EntityId _id)
  {
    if (!IsLive(_id))
    {
      return false;
    }
    FreeSlot(m_slots[ToIndex(_id.slot)]);
    --m_live_count;
    return true;
  }

  // Libère toutes les cases : tous les anciens id deviennent périmés.
  void Clear()
  {
    for (Slot& current : m_slots)
    {
      if (current.is_alive)
      {
        FreeSlot(current);
      }
    }
    m_live_count = 0;
  }

  // Appelle _function(valeur) sur chaque case occupée.
  template <typename Function>
  void ForEach(Function _function)
  {
    for (Slot& current : m_slots)
    {
      if (current.is_alive)
      {
        _function(current.value);
      }
    }
  }

  int GetLiveCount() const { return m_live_count; }
  static constexpr int GetCapacity() { return kCapacity; }

 private:
  struct Slot
  {
    T value{};
    bool is_alive = false;
    int generation = 0;
  };

  static std::size_t ToIndex(int _slot)
  {
    return static_cast<std::size_t>(_slot);
  }

  static void FreeSlot(Slot& _slot)
  {
    _slot.value = T{};
    _slot.is_alive = false;
    ++_slot.generation;
  }

  // Vrai si la case existe, est occupée ET a la même génération que l'id.
  bool IsLive(EntityId _id) const
  {
    if (_id.slot < 0 || _id.slot >= kCapacity)
    {
      return false;
    }
    const Slot& current = m_slots[ToIndex(_id.slot)];
    return current.is_alive && current.generation == _id.generation;
  }

  std::array<Slot, static_cast<std::size_t>(kCapacity)> m_slots{};
  int m_live_count = 0;
};

}  // namespace siege_lab

#endif  // SIEGE_LAB_OBJECT_POOL_H_
