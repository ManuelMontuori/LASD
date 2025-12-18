
#ifndef BINARYTREEVEC_HPP
#define BINARYTREEVEC_HPP

/* ************************************************************************** */

#include "../binarytree.hpp"
#include "../../vector/vector.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class BinaryTreeVec : virtual public MutableBinaryTree<Data>, virtual public Vector<Data> {
  // Must extend MutableBinaryTree<Data>

private:

  // ...

protected:

  // ...

  struct NodeVec : virtual public MutableBinaryTree<Data>::MutableNode { // Must extend MutableNode

  friend class BinaryTreeVec<Data>;

  private:

    // ...
    BinaryTreeVec<Data>* tree4node = nullptr;
    ulong i;
    
  protected:

  public:

    // ...

      NodeVec(const Data&, ulong, BinaryTreeVec<Data>*);
      NodeVec(Data&&, ulong, BinaryTreeVec<Data>*) noexcept;
      inline virtual ~NodeVec() = default;
      NodeVec& operator=(const NodeVec&);
      NodeVec& operator=(NodeVec&&) noexcept;

      inline virtual Data& Element() noexcept override { return tree4node->Elements[i]; } // Ereditato da MutableNode
      inline virtual const Data& Element() const noexcept override{ return tree4node->Elements[i]; } // Ereditato da Node

      virtual bool HasLeftChild() const noexcept override;
      virtual bool HasRightChild() const noexcept override;

      virtual const NodeVec& LeftChild() const override;  // Ereditato da Node
      virtual const NodeVec& RightChild() const override; // Ereditato da Node

      virtual NodeVec& LeftChild() override;  // Ereditato da MutableNode
      virtual NodeVec& RightChild() override; // Ereditato da MutableNode   

  };

  using Container::size;
  using Vector<Data>::Elements;
  Vector<NodeVec*> NodeArray = Vector<NodeVec*>(0);

public:

  // Default constructor
  // BinaryTreeVec() specifiers;
  BinaryTreeVec() = default;

  /* ************************************************************************ */

  // Specific constructors
  // BinaryTreeVec(argument) specifiers; // A binary tree obtained from a TraversableContainer
  BinaryTreeVec(const TraversableContainer<Data>&);

  // BinaryTreeVec(argument) specifiers; // A binary tree obtained from a MappableContainer
  BinaryTreeVec(MappableContainer<Data>&&) noexcept;
  /* ************************************************************************ */

  // Copy constructor
  // BinaryTreeVec(argument) specifiers;
  BinaryTreeVec(const BinaryTreeVec&);
  
  // Move constructor
  // BinaryTreeVec(argument) specifiers;
  BinaryTreeVec(BinaryTreeVec&&) noexcept;

  /* ************************************************************************ */

  // Destructor
  // ~BinaryTreeVec() specifiers;
  virtual ~BinaryTreeVec();

  /* ************************************************************************ */

  // Copy assignment
  // type operator=(argument) specifiers;
  BinaryTreeVec& operator=(const BinaryTreeVec&);

  // Move assignment
  // type operator=(argument) specifiers;
  BinaryTreeVec& operator=(BinaryTreeVec&&) noexcept;

  /* ************************************************************************ */

  // Comparison operators
  // type operator==(argument) specifiers;
  // type operator!=(argument) specifiers;
  bool operator==(const BinaryTreeVec& btv) const noexcept { return Vector<Data>::operator==(btv); }
  inline bool operator!=(const BinaryTreeVec& btv) const noexcept { return !(operator==(btv)); }

  /* ************************************************************************ */

  // Specific member functions (inherited from BinaryTree)

  // type Root() specifiers; // Override BinaryTree member (throw std::length_error when empty)
  virtual const NodeVec& Root() const override;

  /* ************************************************************************ */

  // Specific member function (inherited from MutableBinaryTree)

  // type Root() specifiers; // Override MutableBinaryTree member (throw std::length_error when empty)
  virtual NodeVec& Root() override;

  /* ************************************************************************ */

  // Specific member function (inherited from ClearableContainer)

  // type Clear() specifiers; // Override ClearableContainer member
  virtual void Clear() override;

  /* ************************************************************************ */

  // Specific member function (inherited from BreadthTraversableContainer)

  // type BreadthTraverse(arguments) specifiers; // Override BreadthTraversableContainer member
  using typename TraversableContainer<Data>::TraverseFun;
  void BreadthTraverse(const TraverseFun fun) const override { BinaryTree<Data>::BreadthTraverse(fun); };

  /* ************************************************************************ */

  // Specific member function (inherited from BreadthMappableContainer)

  // type BreadthMap(arguments) specifiers; // Override BreadthMappableContainer member
  using typename MappableContainer<Data>::MapFun;
  void BreadthMap(const MapFun fun) override { MutableBinaryTree<Data>::BreadthMap(fun); };

  inline void Traverse(const TraverseFun fun) const override { BinaryTree<Data>::Traverse(fun); };
  inline void PreOrderTraverse(TraverseFun fun) const override { BinaryTree<Data>::PreOrderTraverse(fun); };
  inline void PostOrderTraverse(TraverseFun fun) const override { BinaryTree<Data>::PostOrderTraverse(fun); };
  inline void InOrderTraverse(TraverseFun fun) const override { BinaryTree<Data>::InOrderTraverse(fun); };

  inline void PreOrderMap(MapFun fun) override { MutableBinaryTree<Data>::PreOrderMap(fun); };
  inline void PostOrderMap(MapFun fun) override { MutableBinaryTree<Data>::PostOrderMap(fun); };
  inline void Map(MapFun fun) override { MutableBinaryTree<Data>::Map(fun); };

protected:

  // Auxiliary functions, if necessary!

};

/* ************************************************************************** */

}

#include "binarytreevec.cpp"

#endif
