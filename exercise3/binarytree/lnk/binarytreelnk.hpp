
#ifndef BINARYTREELNK_HPP
#define BINARYTREELNK_HPP

/* ************************************************************************** */

#include "../binarytree.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class BinaryTreeLnk : virtual public MutableBinaryTree<Data> {
  // Must extend MutableBinaryTree<Data>

private:

  // ...

protected:

  // using BinaryTree<Data>::???;

  // ...
  using Container::size;
  using typename BinaryTree<Data>::Node;
  struct NodeLnk : virtual public MutableBinaryTree<Data>::MutableNode  { // Must extend MutableNode

  private:

    // ...

  protected:

    // ...
    
  public:
 
    // ...
    Data elem {};
    NodeLnk* left = nullptr;
    NodeLnk* right = nullptr;

    NodeLnk(const Data& data) : elem{data} { }
    NodeLnk(Data&& data) noexcept { std::swap(elem, data); }

    NodeLnk(const NodeLnk&);
    NodeLnk(NodeLnk&&) noexcept;

    inline virtual ~NodeLnk() { delete left; delete right; }

    NodeLnk& operator=(const NodeLnk&);
    NodeLnk& operator=(NodeLnk&&) noexcept;

    virtual const Data& Element() const noexcept override { return elem; }
    virtual Data& Element() noexcept override { return elem; }

    inline virtual bool IsLeaf() const noexcept override { return (!(HasLeftChild() || HasRightChild())); }

    virtual bool HasLeftChild() const noexcept override{ return left!=nullptr; }
    virtual bool HasRightChild() const noexcept override { return right!=nullptr; }

    virtual const NodeLnk& LeftChild() const override;
    virtual const NodeLnk& RightChild() const override;
    virtual NodeLnk& LeftChild() override;
    virtual NodeLnk& RightChild() override;


  };

  NodeLnk * root = nullptr;

public:

  // Default constructor
  // BinaryTreeLnk() specifiers;
  BinaryTreeLnk() = default;

  /* ************************************************************************ */

  // Specific constructors
  // BinaryTreeLnk(argument) specifiers; // A binary tree obtained from a TraversableContainer
  // BinaryTreeLnk(argument) specifiers; // A binary tree obtained from a MappableContainer
  BinaryTreeLnk(const TraversableContainer<Data>&);
  BinaryTreeLnk(MappableContainer<Data>&&) noexcept;

  /* ************************************************************************ */

  // Copy constructor
  // BinaryTreeLnk(argument) specifiers;
  BinaryTreeLnk(const BinaryTreeLnk&);

  // Move constructor
  // BinaryTreeLnk(argument) specifiers;
  BinaryTreeLnk(BinaryTreeLnk&&) noexcept;

  /* ************************************************************************ */

  // Destructor
  // ~BinaryTreeLnk() specifiers;
  virtual ~BinaryTreeLnk() { delete root; } 

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument) specifiers;
  BinaryTreeLnk& operator=(const BinaryTreeLnk&);

  // Move assignment
  // type operator=(argument) specifiers;
  BinaryTreeLnk& operator=(BinaryTreeLnk&&) noexcept;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers;
  // type operator!=(argument) specifiers;
  bool operator==(const BinaryTreeLnk& btl) const noexcept {return BinaryTree<Data>::operator==(btl); }
  inline bool operator!=(const BinaryTreeLnk& btl) const noexcept { return !(operator==(btl)); }

  /* ************************************************************************ */

  // Specific member functions (inherited from BinaryTree)

  // type Root() specifiers; // Override BinaryTree member (throw std::length_error when empty)
  virtual const NodeLnk& Root() const override;

  /* ************************************************************************ */

  // Specific member function (inherited from MutableBinaryTree)

  // type Root() specifiers; // Override MutableBinaryTree member (throw std::length_error when empty)
  virtual NodeLnk& Root() override;

  /* ************************************************************************ */

  // Specific member function (inherited from ClearableContainer)

  // type Clear() specifiers; // Override ClearableContainer member
  virtual void Clear() override;

};

/* ************************************************************************** */

}

#include "binarytreelnk.cpp"

#endif
