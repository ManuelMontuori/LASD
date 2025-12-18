
#ifndef STACKLST_HPP
#define STACKLST_HPP

/* ************************************************************************** */

#include "../stack.hpp"
#include "../../list/list.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class StackLst : virtual public Stack<Data>, 
	virtual public List<Data> {
  // Must extend Stack<Data>,
  //             List<Data>

private:

  // ...

protected:

  // using List<Data>::???;

  // ...

public:

  // Default constructor
  // StackLst() specifier;
	inline StackLst() = default;

  /* ************************************************************************ */

  // Specific constructor
  // StackLst(argument) specifiers; // A stack obtained from a TraversableContainer
  // StackLst(argument) specifiers; // A stack obtained from a MappableContainer
	StackLst(const TraversableContainer<Data>& con) : List<Data>(con) {};
	StackLst(MappableContainer<Data>&& con) : List<Data>(std::move(con)) {};

  /* *************************************** ********************************* */

  // Copy constructor
  // StackLst(argument);
	inline StackLst(const StackLst& stk) : List<Data>(stk) {};

  // Move constructor
  // StackLst(argument);
	inline StackLst(StackLst&& stk) noexcept : List<Data>(std::move(stk)) {};

  /* ************************************************************************ */

  // Destructor
  // ~StackLst() specifier;
	virtual ~StackLst() = default;

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument);
	inline StackLst& operator=(const StackLst&);

  // Move assignment
  // type operator=(argument);
	inline StackLst& operator=(StackLst&&) noexcept;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers;
  // type operator!=(argument) specifiers;
	inline bool operator ==(const StackLst&) const noexcept;
	inline bool operator !=(const StackLst&) const noexcept;

  /* ************************************************************************ */

  // Specific member functions (inherited from Stack)

  // type Top() specifiers; // Override Stack member (non-mutable version; must throw std::length_error when empty)
  // type Top() specifiers; // Override Stack member (non-mutable version; must throw std::length_error when empty)
  // type Pop() specifiers; // Override Stack member (must throw std::length_error when empty)
  // type TopNPop() specifiers; // Override Stack member (must throw std::length_error when empty)
  // type Push(argument) specifiers; // Override Stack member (copy of the value)
  // type Push(argument) specifiers; // Override Stack member (move of the value)
	inline const Data& Top() const override;
	inline Data& Top() override;
	inline void Pop() override;
	inline Data TopNPop() override;
	inline void Push(const Data&) override;
	inline void Push(Data&&) override;

  /* ************************************************************************ */

  // Specific member function (inherited from ClearableContainer)

  // using List<Data>::Clear;
	using List<Data>::Clear;

protected:

  // Auxiliary functions, if necessary!

};

/* ************************************************************************** */

}

#include "stacklst.cpp"

#endif
