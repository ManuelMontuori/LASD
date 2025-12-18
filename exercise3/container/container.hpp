
#ifndef CONTAINER_HPP
#define CONTAINER_HPP

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

class Container {

private:

  // ...

protected:

  // ...	

  /* ************************************************************************ */
	unsigned long size;

  // Default constructor
  // Container() specifiers;
	Container() : size{ 0 } { } // il costruttore inizializza esplicitamente size = 0. 
public:

  // Destructor
  // ~Container() specifiers
	

	virtual ~Container() = default; 


  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument); // Copy assignment of abstract types is not possible.

  // Move assignment
  // type operator=(argument); // Move assignment of abstract types is not possible.

	Container& operator = (const Container& ) = delete;

	Container& operator = (const Container&&) noexcept = delete; 


  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers; // Comparison of abstract types is not possible.
  // type operator!=(argument) specifiers; // Comparison of abstract types is not possible.

	bool operator == (const Container&) const noexcept = delete;  

	bool operator != (const Container&) const noexcept = delete;  

	
  /* ************************************************************************ */

  // Specific member functions

  // type Empty() specifiers; // (concrete function should not throw exceptions)

  // type Size() specifiers; // (concrete function should not throw exceptions)

	virtual inline bool Empty() const noexcept {
		return (size==0); // contrazione di return ((size == 0) ? true : false) 
	}

	virtual inline unsigned long Size() const noexcept {
		return size;
	}

	void virtual Clear() = 0;

};

/* ************************************************************************** */

class ClearableContainer : virtual public Container {
  // la classe ClearableContainer estende Container

private:

  // ...

protected:

  // ...

public:

  // Destructor
  // ~ClearableContainer() specifiers

	virtual ~ClearableContainer() = default ;

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument); // Copy assignment of abstract types is not possible.
	
	ClearableContainer& operator = (const ClearableContainer&) = delete; 

  // Move assignment
  // type operator=(argument); // Move assignment of abstract types is not possible.
	

	ClearableContainer& operator = (const ClearableContainer&&) noexcept = delete; 

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers; // Comparison of abstract types is not possible.
  // type operator!=(argument) specifiers; // Comparison of abstract types is not possible.
	
	bool operator == (const ClearableContainer&) const noexcept = delete; // delete perche la traccia dice che non � possibile istanziarlo 

	bool operator != (const ClearableContainer&) const noexcept = delete; // delete perche la traccia dice che non � possibile istanziarlo 


  /* ************************************************************************ */

  // Specific member functions

  // type Clear() specifiers;

	void virtual Clear() = 0;

};

/* ************************************************************************** */

class ResizableContainer : virtual public ClearableContainer {
  // ResizableContainer eredita da ClearableContainer

private:

  // ...

protected:

  // ...

public:

  // Destructor
  // ~ResizableContainer() specifiers

	virtual ~ResizableContainer() = default;

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument); // Copy assignment of abstract types is not possible.

	ResizableContainer& operator = (const ResizableContainer&) = delete;

  // Move assignment
  // type operator=(argument); // Move assignment of abstract types is not possible.

	ResizableContainer& operator = (const ResizableContainer&&) noexcept =  delete;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers; // Comparison of abstract types is not possible.
  // type operator!=(argument) specifiers; // Comparison of abstract types is not possible.

	bool operator == (const ResizableContainer&) const noexcept = delete; // delete perche la traccia dice che non � possibile istanziarlo 

	bool operator != (const ResizableContainer&) const noexcept = delete; // delete perche la traccia dice che non � possibile istanziarlo 


  /* ************************************************************************ */

  // Specific member functions

  // type Resize(argument) specifiers;
	void virtual Resize(const unsigned long ) = 0; 


  /* ************************************************************************ */

  // Specific member function (inherited from ClearableContainer)

  // type Clear() specifiers; // Override ClearableContainer member
	void virtual Clear() = 0;
};

/* ************************************************************************** */

}

#endif
