
#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

/* ************************************************************************** */

#include <random>

/* ************************************************************************** */

#include "../container/dictionary.hpp"

/* ************************************************************************** */

#define HT_SIZES 25

#define OF_PRIME 1610612747

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class Hashable {

public:

  unsigned long int operator()(const Data&) const noexcept = 0;

};

template <typename Data>
class HashTable :
  virtual public ResizableContainer,
  virtual public DictionaryContainer<Data>
{
private:

protected:

  static const unsigned long int constexpr pv[HT_SIZES] = {
    97, 193, 389, 769, 1543, 3079, 6151, 12289,
    24593, 49157, 98317, 196613, 393241, 786433,
    1572869, 3145739, 6291469, 12582917, 25165843,
    50331653, 100663319, 201326611, 402653189,
    805306457, 1610612741
  };

  unsigned long int a {1};
  unsigned long int b {0};

  std::default_random_engine g {std::default_random_engine(std::random_device {}())};
  std::uniform_int_distribution<unsigned long int> da {std::uniform_int_distribution<unsigned long int>(1, OF_PRIME - 1)};
  std::uniform_int_distribution<unsigned long int> db {std::uniform_int_distribution<unsigned long int>(0, OF_PRIME -1)};

  static const Hashable<Data> h;

  using DictionaryContainer<Data>::size;
  unsigned long int ht_size {pv[0]};

public:

  // Destructor
  virtual ~HashTable() = default;

  // Comparison operators
  bool operator==(const HashTable&) const noexcept = delete;
  bool operator!=(const HashTable&) const noexcept = delete;

protected:

  // default constructor
  HashTable();

  // copy constructor
  inline HashTable(const HashTable&);
  
  // move constructor
  inline HashTable(HashTable&&) noexcept;

  // copy constructor
  inline HashTable& operator=(const HashTable&);
  
  // move constructor
  inline HashTable& operator=(HashTable&&) noexcept;

  // Auxiliary functions
  virtual inline unsigned long int HashKey(const Data&) const noexcept;
  inline unsigned long int NextPrime(unsigned long int) const;

};

/* ************************************************************************** */

}

#include "hashtable.cpp"

#endif
