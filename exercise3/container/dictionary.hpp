
#ifndef DICTIONARY_HPP
#define DICTIONARY_HPP

/* ************************************************************************** */

#include "mappable.hpp"
#include "testable.hpp"
#include "traversable.hpp" 

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class DictionaryContainer : virtual public TestableContainer<Data> {
  // DictionaryContainer eredita da TestableContainer<Data>

private:

  // ...

protected:

  // ...

public:

  // Destructor
  // ~DictionaryContainer() specifiers
	virtual ~DictionaryContainer() = default;

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument); // Copy assignment of abstract types is not possible.
	DictionaryContainer& operator = (const DictionaryContainer&) = delete;

  // Move assignment
  // type operator=(argument); // Move assignment of abstract types is not possible.
	DictionaryContainer& operator = (const DictionaryContainer&&) noexcept = delete;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers; // Comparison of abstract types is not possible.
  // type operator!=(argument) specifiers; // Comparison of abstract types is not possible.
	bool operator == (const DictionaryContainer&) const noexcept = delete;

	bool operator != (const DictionaryContainer&) const noexcept = delete;


  /* ************************************************************************ */

  // Specific member functions

  // type Insert(argument) specifiers; // Copy of the value
  // type Insert(argument) specifiers; // Move of the value
  // type Remove(argument) specifiers;

  // type InsertAll(argument) specifiers; // Copy of the value; From TraversableContainer; True if all are inserted
  // type InsertAll(argument) specifiers; // Move of the value; From MappableContainer; True if all are inserted
  // type RemoveAll(argument) specifiers; // From TraversableContainer; True if all are removed

  // type InsertSome(argument) specifiers; // Copy of the value; From TraversableContainer; True if some is inserted
  // type InsertSome(argument) specifiers; // Move of the value; From MappableContainer; True if some is inserted
  // type RemoveSome(argument) specifiers; // From TraversableContainer; True if some is removed

	// insert e remove unici virtuali puri, poiche non possiamo ancora procedere ad imoplementarli a questo
	// livello di astrazione
	bool virtual Insert(const Data&) = 0;
	bool virtual Insert(Data&&) = 0; // non const perche il dato viene spostato e modificicato 
	bool virtual Remove(const Data&) = 0; 
	
	// tutti questi sono implementabili utilizzando insert e remove, che verranno implementati nelle classi concrete
	bool inline virtual InsertAll(const TraversableContainer<Data> &);
	bool inline virtual InsertAll(MappableContainer<Data>&&);
	bool inline virtual RemoveAll(const TraversableContainer<Data>&);

	bool inline virtual InsertSome(const TraversableContainer<Data>&);
	bool inline virtual InsertSome(MappableContainer<Data>&&);
	bool inline virtual RemoveSome(const TraversableContainer<Data>&);
	
};

/* ************************************************************************** */

}

#include "dictionary.cpp"

#endif
