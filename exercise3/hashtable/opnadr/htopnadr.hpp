
#ifndef HTOPNADR_HPP
#define HTOPNADR_HPP

/* ************************************************************************** */

#include "../hashtable.hpp"
#include "../../vector/vector.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class HashTableOpnAdr :
  virtual public HashTable<Data>
{
private:

protected:

  using HashTable<Data>::h;
  using HashTable<Data>::size;
  using HashTable<Data>::ht_size;

  Vector<Data> v {ht_size};
  Vector<char> f {ht_size};

public:

  // Default constructor
  HashTableOpnAdr() = default;

  // Specific constructors
  inline HashTableOpnAdr(const unsigned long int);
  inline HashTableOpnAdr(const TraversableContainer<Data>&);
  inline HashTableOpnAdr(const unsigned long int, const TraversableContainer<Data>&);
  inline HashTableOpnAdr(MappableContainer<Data>&&);
  inline HashTableOpnAdr(const unsigned long int, MappableContainer<Data>&&);

  // Copy constructor
  inline HashTableOpnAdr(const HashTableOpnAdr&);

  // Move constructor
  inline HashTableOpnAdr(HashTableOpnAdr&&) noexcept;

  // Destructor
  virtual ~HashTableOpnAdr() = default;

  // Copy assignment
  inline HashTableOpnAdr& operator=(const HashTableOpnAdr&);

  // Move assignment
  inline HashTableOpnAdr& operator=(HashTableOpnAdr&&) noexcept;

  // Comparison operators
  inline bool operator==(const HashTableOpnAdr&) const noexcept;
  inline bool operator!=(const HashTableOpnAdr&) const noexcept;

  // Specific member functions (inherited from DictionaryContainer)
  inline bool Insert(const Data&) override;
  inline bool Insert(Data&&) override;
  inline bool Remove(const Data&) override;

  // Specific member functions (inherited from TestableContainer)
  inline bool Exists(const Data&) const noexcept override;

  // Specific member functions (inherited from ResizableContainer)
  inline void Resize(unsigned long int) override;

  // Specific member functions (inherited from ClearableContainer)
  inline void Clear() override;

protected:

  // Specific member functions (inherited from HashTable)
  using HashTable<Data>::HashKey;

  // Auxiliary member functions
  unsigned long int HashKey(const Data&, unsigned long int) const noexcept;
  unsigned long int HashKeyInner(const Data&) const noexcept;
  unsigned long int FindFirst(const Data&) const noexcept;
  bool Remove(const Data&, unsigned long int);

};

/* ************************************************************************** */

}

#include "htopnadr.cpp"

#endif
