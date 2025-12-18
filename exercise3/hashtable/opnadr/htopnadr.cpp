#define HTOC_EMPTY    0
#define HTOC_VALID    1
#define HTOC_DELETED  2

#define HTO_FULL_FCT    0.5
#define HTO_EMPTY_FCT   0.25
#define HTO_RESIZE_FCT  2

namespace lasd {

/* ************************************************************************** */
  // HashTableOpnAdr

  // Specific constructors
  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(const unsigned long int s)
  {
    v.Resize(ht_size = HashTable<Data>::NextPrime(s));
    f.Resize(ht_size);
  }

  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(const TraversableContainer<Data>& c) : HashTableOpnAdr<Data>::HashTableOpnAdr(c.Size() * HTO_RESIZE_FCT)
  {
    DictionaryContainer<Data>::InsertAll(c);
  }

  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(const unsigned long int s, const TraversableContainer<Data>& c) : HashTableOpnAdr<Data>::HashTableOpnAdr(s)
  {
    DictionaryContainer<Data>::InsertAll(c);
  }

  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(MappableContainer<Data>&& c) : HashTableOpnAdr<Data>::HashTableOpnAdr(c.Size() * HTO_RESIZE_FCT)
  {
    DictionaryContainer<Data>::InsertAll(std::move(c));
  }

  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(const unsigned long int s, MappableContainer<Data>&& c) : HashTableOpnAdr<Data>::HashTableOpnAdr(s)
  {
    DictionaryContainer<Data>::InsertAll(std::move(c));
  }

  // Copy constructor
  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(const HashTableOpnAdr<Data>& ht) : HashTable<Data>::HashTable(ht), v {ht.v}, f {ht.f} {}

  // Move constructor
  template <typename Data>
  inline HashTableOpnAdr<Data>::HashTableOpnAdr(HashTableOpnAdr<Data>&& ht) noexcept : HashTable<Data>::HashTable(std::move(ht))
  {
    std::swap(v, ht.v);
    std::swap(f, ht.f);
  }

  // Copy assignment
  template <typename Data>
  inline HashTableOpnAdr<Data>& HashTableOpnAdr<Data>::operator=(const HashTableOpnAdr<Data>& ht)
  {
    Clear();
    HashTableOpnAdr<Data> t {ht};
    std::swap(*this, t);
    return *this;
  }

  // Move assignment
  template <typename Data>
  inline HashTableOpnAdr<Data>& HashTableOpnAdr<Data>::operator=(HashTableOpnAdr<Data>&& ht) noexcept
  {
    HashTable<Data>::operator=(std::move(ht));
    std::swap(v, ht.v);
    std::swap(f, ht.f);
    return *this;
  }

  // Comparison operators
  template <typename Data>
  bool HashTableOpnAdr<Data>::operator==(const HashTableOpnAdr<Data>& ht) const noexcept
  {
    if (size != ht.size) return false;
    for (unsigned long int i {0}; i < ht_size; ++i) if (f[i] == HTOC_VALID && !(ht.Exists(v[i]))) return false;
    return true;
  }

  template <typename Data>
  inline bool HashTableOpnAdr<Data>::operator!=(const HashTableOpnAdr<Data>& ht) const noexcept
  {
    return !(*this == ht);
  }

  // Specific member functions (inherited from DictionaryContainer)
  template <typename Data>
  inline bool HashTableOpnAdr<Data>::Insert(const Data& d)
  {
    if (size > HTO_FULL_FCT * ht_size) Resize(size * HTO_RESIZE_FCT);
    unsigned long int j {FindFirst(d)};
    unsigned long int k {HashKey(d, j)}; 
    switch (f[k]) {
      case HTOC_EMPTY:
        v[k] = d;
        f[k] = HTOC_VALID;
        return ++size;
      case HTOC_DELETED:
        v[k] = d;
        f[k] = HTOC_VALID;
        ++size;
        return !Remove(d, j + 1);
      default:
        return false;
    }
  }
  
  template <typename Data>
  inline bool HashTableOpnAdr<Data>::Insert(Data&& d)
  {
    if (size > HTO_FULL_FCT * ht_size) Resize(size * HTO_RESIZE_FCT);
    unsigned long int j {FindFirst(d)};
    unsigned long int k {HashKey(d, j)}; 
    switch (f[k]) {
      case HTOC_EMPTY:
        std::swap(v[k], d);
        f[k] = HTOC_VALID;
        return ++size;
      case HTOC_DELETED:
        std::swap(v[k], d);
        f[k] = HTOC_VALID;
        ++size;
        return !Remove(d, j + 1);
      default:
        return false;
    }
  }

  template <typename Data>
  inline bool HashTableOpnAdr<Data>::Remove(const Data& d)
  {
    return Remove(d, 0);
  }

  // Specific member functions (inherited from TestableContainer)
  template <typename Data>
  inline bool HashTableOpnAdr<Data>::Exists(const Data& d) const noexcept
  {
    for (unsigned long int i {0}; i < ht_size; ++i) {
      unsigned long int k {HashKey(d, i)};
      switch (f[k]) {
        case HTOC_EMPTY:
          return false;
        case HTOC_DELETED:
          if (v[k] == d) return false;
          break;
        case HTOC_VALID:
          if (v[k] == d) return true;
          break;
      }
    }
    return false;
  }

  // Specific member functions (inherited from ResizableContainer)
  template <typename Data>
  inline void HashTableOpnAdr<Data>::Resize(unsigned long int s)
  {
    if (!s) return Clear();
    HashTableOpnAdr<Data> t (s);
    for (unsigned long int i {0}; i < ht_size; ++i) if (f[i] == HTOC_VALID) t.Insert(std::move(v[i]));
    std::swap(*this, t);
  }

  // Specific member functions (inherited from ClearableContainer)
  template <typename Data>
  inline void HashTableOpnAdr<Data>::Clear()
  {
    HashTableOpnAdr<Data> t {};
    std::swap(*this, t);
  }

  // Auxiliary member functions
  template <typename Data>
  unsigned long int HashTableOpnAdr<Data>::HashKey(const Data& d, unsigned long int i) const noexcept
  {
    return (HashTable<Data>::HashKey(d) + HashKeyInner(d) * i) % ht_size;
  }

  template <typename Data>
  unsigned long int HashTableOpnAdr<Data>::HashKeyInner(const Data& d) const noexcept
  {
    return 1 + (HashTable<Data>::h(d) % (ht_size - 1));
  }

  // Si basa sull'invariante che ci sia sempre una cella libera per l'inserimento
  // nell HashTable, pertanto e' stato deciso di non permettere il sollevamento di eccezioni
  template <typename Data>
  unsigned long int HashTableOpnAdr<Data>::FindFirst(const Data& d) const noexcept
  {
    for (unsigned long int i {0}, k {HashKey(d, i)}; i < ht_size; ++i, k = HashKey(d, i)) {
      if (f[k] != HTOC_VALID || v[k] == d) 
        return i;
    }
    return ht_size;
  }

  template <typename Data>
  bool HashTableOpnAdr<Data>::Remove(const Data& d, unsigned long int i)
  {
    for (; i < ht_size; ++i) {
      unsigned long int k {HashKey(d, i)};
      switch (f[k]) {
        case HTOC_EMPTY:
          return false;
        case HTOC_DELETED:
          if (v[k] == d) return false;
          break;
        case HTOC_VALID:
          if (v[k] == d) {
            f[k] = HTOC_DELETED;
            --size;
            if (size < ht_size * HTO_EMPTY_FCT) Resize(size * HTO_RESIZE_FCT);
            return true;
          }
      }
    }
    return false;
  }

/* ************************************************************************** */

}
