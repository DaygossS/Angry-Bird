#ifndef SIEGE_LAB_OBJECT_POOL_H_
#define SIEGE_LAB_OBJECT_POOL_H_

#include <array>
#include <cstddef>

#include "entity_id.h"

namespace siege_lab
{
template <typename T, int kCapacity>
class ObjectPool
{
  static_assert(kCapacity > 0, "ObjectPool capacity must be positive");

 public:
  ObjectPool() = default;
  ObjectPool(const ObjectPool&) = delete;
  ObjectPool& operator=(const ObjectPool&) = delete;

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

  T* Get(EntityId _id)
  {
    return IsLive(_id) ? &m_slots[ToIndex(_id.slot)].value : nullptr;
  }

  const T* Get(EntityId _id) const
  {
    return IsLive(_id) ? &m_slots[ToIndex(_id.slot)].value : nullptr;
  }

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

  template <typename Function>
  void ForEach(Function _function) const
  {
    for (const Slot& current : m_slots)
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

  // La génération change : un vieil EntityId sera refusé

  static void FreeSlot(Slot& _slot)
  {
    _slot.value = T{};
    _slot.is_alive = false;
    ++_slot.generation;
  }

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
