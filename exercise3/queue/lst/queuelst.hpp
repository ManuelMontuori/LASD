
#ifndef QUEUELST_HPP
#define QUEUELST_HPP

/* ************************************************************************** */

#include "../queue.hpp"
#include "../../list/list.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class QueueLst : virtual public Queue<Data>, virtual public List<Data> {
  // Must extend Queue<Data>,
  //             List<Data>

private:

  // ...

protected:

  // using List<Data>::???;
	
  // ...

public:

  // Default constructor
  // QueueLst() specifier;
	inline QueueLst() = default;

  /* ************************************************************************ */

  // Specific constructor
  // QueueLst(argument) specifiers; // A stack obtained from a TraversableContainer
  // QueueLst(argument) specifiers; // A stack obtained from a MappableContainer
	QueueLst(const TraversableContainer<Data>& con) : List<Data>(con) {};
	QueueLst(MappableContainer<Data>&& con) : List<Data>(std::move(con)) {};

  /* ************************************************************************ */

  // Copy constructor
  // QueueLst(argument);
	inline QueueLst(const QueueLst& que) : List<Data>(que) {};

  // Move constructor
  // QueueLst(argument);
	inline QueueLst(QueueLst&& que) noexcept : List<Data>(std::move(que)) {};

  /* ************************************************************************ */

  // Destructor
  // ~QueueLst() specifier;
	virtual ~QueueLst() = default;

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument);
	inline QueueLst& operator=(const QueueLst&);

  // Move assignment
  // type operator=(argument);
	inline QueueLst& operator=(QueueLst&&) noexcept;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers;
  // type operator!=(argument) specifiers;
	inline bool operator==(const QueueLst&) const noexcept;
	inline bool operator!=(const QueueLst&) const noexcept;

  /* ************************************************************************ */

  // Specific member functions (inherited from Queue)

  // type Head() specifiers; // Override Queue member (non-mutable version; must throw std::length_error when empty)
  // type Head() specifiers; // Override Queue member (mutable version; must throw std::length_error when empty)
  // type Dequeue() specifiers; // Override Queue member (must throw std::length_error when empty)
  // type HeadNDequeue() specifiers; // Override Queue member (must throw std::length_error when empty)
  // type Enqueue(argument) specifiers; // Override Queue member (copy of the value)
  // type Enqueue(argument) specifiers; // Override Queue member (move of the value)
	inline const Data& Head() const override;
	inline Data& Head() override;
	inline void Dequeue() override;
	inline Data HeadNDequeue() override;
	inline void Enqueue(const Data&) override;
	inline void Enqueue(Data&&) override;

  /* ************************************************************************ */

  // Specific member function (inherited from ClearableContainer)

  // using List<Data>::Clear;
	using List<Data>::Clear;

protected:

  // Auxiliary functions, if necessary!

};

/* ************************************************************************** */

}

#include "queuelst.cpp"

#endif
