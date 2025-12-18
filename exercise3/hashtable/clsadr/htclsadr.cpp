
namespace lasd {

/* ************************************************************************** */
  // HashTableClsAdr

  // Specific constructors
  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(const unsigned long int s)
  {
    v.Resize(ht_size = HashTable<Data>::NextPrime(s));
  }

  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(const TraversableContainer<Data>& c)
  {
    DictionaryContainer<Data>::InsertAll(c);
  }

  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(const unsigned long int s, const TraversableContainer<Data>& c) : HashTableClsAdr<Data>::HashTableClsAdr(s)
  {
    DictionaryContainer<Data>::InsertAll(c);
  }

  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(MappableContainer<Data>&& c)
  {
    DictionaryContainer<Data>::InsertAll(std::move(c));
  }

  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(const unsigned long int s, MappableContainer<Data>&& c) : HashTableClsAdr<Data>::HashTableClsAdr(s)
  {
    DictionaryContainer<Data>::InsertAll(std::move(c));
  }

  // Copy constructor
  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(const HashTableClsAdr<Data>& ht) : HashTable<Data>::HashTable(ht), v {ht.v} {}

  // Move constructor
  template <typename Data>
  inline HashTableClsAdr<Data>::HashTableClsAdr(HashTableClsAdr<Data>&& ht) noexcept : HashTable<Data>::HashTable(std::move(ht))
  {
    std::swap(v, ht.v);
  }

  // Copy assignment
  template <typename Data>
  inline HashTableClsAdr<Data>& HashTableClsAdr<Data>::operator=(const HashTableClsAdr<Data>& ht)
  {
    Clear();
    HashTableClsAdr<Data> t {ht};
    std::swap(*this, t);
    return *this;
  }

  // Move assignment
  template <typename Data>
  inline HashTableClsAdr<Data>& HashTableClsAdr<Data>::operator=(HashTableClsAdr<Data>&& ht) noexcept
  {
    HashTable<Data>::operator=(std::move(ht));
    std::swap(v, ht.v);
    return *this;
  }

  // Comparison operators
  template <typename Data>
  bool HashTableClsAdr<Data>::operator==(const HashTableClsAdr<Data>& ht) const noexcept
  {
    if (size != ht.size) return false;
    bool b {true};
    for (unsigned long int i {0}; i < ht_size && b; ++i) v[i].Traverse([&](const Data& d) { b &= ht.Exists(d); });
    return b;
  }

  template <typename Data>
  inline bool HashTableClsAdr<Data>::operator!=(const HashTableClsAdr<Data>& ht) const noexcept
  {
    return !(*this == ht);
  }

  // Specific member functions (inherited from DictionaryContainer)
  template <typename Data>
  inline bool HashTableClsAdr<Data>::Insert(const Data& d)
  {
    return v[HashKey(d)].Insert(d) && ++size;
  }

  template <typename Data>
  inline bool HashTableClsAdr<Data>::Insert(Data&& d)
  {
    return v[HashKey(d)].Insert(std::move(d)) && ++size;
  }

  template <typename Data>
  inline bool HashTableClsAdr<Data>::Remove(const Data& d)
  {
    return v[HashKey(d)].Remove(std::move(d)) && size--;
  }

  // Specific member functions (inherited from TestableContainer)
  template <typename Data>
  inline bool HashTableClsAdr<Data>::Exists(const Data& d) const noexcept
  {
    return v[HashKey(d)].Exists(d);
  }

  // Specific member functions (inherited from ResizableContainer)
  template <typename Data>
  inline void HashTableClsAdr<Data>::Resize(unsigned long int s)
  {
    if (!s) return Clear();
    HashTableClsAdr<Data> t (s);
    for (unsigned long int i {0}; i < ht_size; t.InsertAll(std::move(v[i++])));
    std::swap(*this, t);
  }

  // Specific member functions (inherited from ClearableContainer)
  template <typename Data>
  inline void HashTableClsAdr<Data>::Clear()
  {
    HashTableClsAdr<Data> t {};
    std::swap(*this, t);
  }

/* ************************************************************************** */

}
