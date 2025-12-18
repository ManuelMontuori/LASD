
#ifndef HTCLSADR_HPP
#define HTCLSADR_HPP

/* ************************************************************************** */

#include "../hashtable.hpp"
#include "../../vector/vector.hpp"
#include "../../list/list.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class HashTableClsAdr :
  virtual public HashTable<Data>
{
private:

protected:

  using HashTable<Data>::size;
  using HashTable<Data>::ht_size;

  Vector<List<Data>> v {ht_size};

public:

  // Default constructor
  HashTableClsAdr() = default;

  // Specific constructors
  inline HashTableClsAdr(const unsigned long int);
  inline HashTableClsAdr(const TraversableContainer<Data>&);
  inline HashTableClsAdr(const unsigned long int, const TraversableContainer<Data>&);
  inline HashTableClsAdr(MappableContainer<Data>&&);
  inline HashTableClsAdr(const unsigned long int, MappableContainer<Data>&&);

  // Copy constructor
  inline HashTableClsAdr(const HashTableClsAdr&);

  // Move constructor
  inline HashTableClsAdr(HashTableClsAdr&&) noexcept;

  // Destructor
  virtual ~HashTableClsAdr() = default;

  // Copy assignment
  inline HashTableClsAdr& operator=(const HashTableClsAdr&);

  // Move assignment
  inline HashTableClsAdr& operator=(HashTableClsAdr&&) noexcept;

  // Comparison operators
  inline bool operator==(const HashTableClsAdr&) const noexcept;
  inline bool operator!=(const HashTableClsAdr&) const noexcept;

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
  using HashTable<Data>::NextPrime;

};

/* ************************************************************************** */

}

#include "htclsadr.cpp"

#endif
