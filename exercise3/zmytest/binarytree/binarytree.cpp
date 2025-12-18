#include <iostream>

/* ************************************************************************** */

#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/dictionary.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/mappable.hpp"


#include "../../zlasdtest/binarytree/binarytree.hpp"

/* ************************************************************************** */

#include "../../vector/vector.hpp"

#include "../../iterator/iterator.hpp"
#include "../../binarytree/binarytree.hpp"
#include "../../binarytree/lnk/binarytreelnk.hpp"
#include "../../binarytree/vec/binarytreevec.hpp"

/* ************************************************************************** */

using namespace std;

/* ************************************************************************** */

template <typename BT>
void binarytreetestint(unsigned int &testnum, unsigned int &testerr) {
    unsigned int loctesterr{0};
    unsigned int loctestnum{0};


    try {
        
        lasd::Vector<int> vec{5};
        for(int i = 0; i < 5; i++)
            vec[i] = i;

        BT tree{vec};
        TraverseBreadth(loctestnum, loctesterr, tree, true, TraversePrint<int>);
        TraversePreOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);
        TraversePostOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);
        TraverseInOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);

        vec[0] = 1;
        vec[1] = 0;
        BT tree2{vec};

        NonEqualBT(loctestnum, loctesterr, tree, tree2);

        tree2.Root().Element() = 0;
        tree2.Root().LeftChild().Element() = 1;
        
        EqualBT(loctestnum, loctesterr, tree, tree2);
        
        tree2.Root().Element() = 500;
        NonEqualBT(loctestnum, loctesterr, tree, tree2);

 
        // test alberi vuoti
        BT tree3;
        tree.Clear();
        tree2.Clear();
        Empty(loctestnum, loctesterr, tree, true);
        EqualBT(loctestnum, loctesterr, tree, tree2);
        EqualBT(loctestnum, loctesterr, tree, tree3);

        tree = tree2;
        tree3 = move(tree2);
        EqualBT(loctestnum, loctesterr, tree, tree3);
        Root(loctestnum, loctesterr, tree, false, 0);

        BT tree4{vec};
        tree = tree4;
        tree2 = move(tree4);
        Empty(loctestnum, loctesterr, tree4, true);
        EqualBT(loctestnum, loctesterr, tree, tree2);

        TraverseBreadth(loctestnum, loctesterr, tree2, true, TraversePrint<int>);
        TraversePreOrder(loctestnum, loctesterr, tree2, true, TraversePrint<int>);
        TraversePostOrder(loctestnum, loctesterr, tree2, true, TraversePrint<int>);
        TraverseInOrder(loctestnum, loctesterr, tree2, true, TraversePrint<int>);

        tree3 = move(tree2);
        Empty(loctestnum, loctesterr, tree3, false);
        Empty(loctestnum, loctesterr, tree2, true);

        lasd::Vector<int> vec2(100);
        for(int i = 0; i < 100; ++i)
            vec2[i] = i+1;
        
        BT tree6{vec2};
        FoldBreadth(loctestnum, loctesterr, tree6, true, FoldAdd<int>, 0, 5050);
        FoldPreOrder(loctestnum, loctesterr, tree6, true, FoldAdd<int>, 0, 5050);
        FoldPostOrder(loctestnum, loctesterr, tree6, true, FoldAdd<int>, 0, 5050);
        FoldInOrder(loctestnum, loctesterr, tree6, true, FoldAdd<int>, 0, 5050);

        Map(loctestnum, loctesterr, tree6, true, MapDouble<int>);
        MapBreadth(loctestnum, loctesterr, tree6, true, MapDouble<int>);
        MapPreOrder(loctestnum, loctesterr, tree6, true, MapDouble<int>);
		MapPostOrder(loctestnum, loctesterr, tree6, true, MapDouble<int>);
        MapInOrder(loctestnum, loctesterr, tree6, true, MapDouble<int>);
        
        Traverse(loctestnum, loctesterr, tree6, true, TraversePrint<int>);


        lasd::Vector<int> v{6};
        v[0] = 4;
        v[1] = 2;
        v[2] = 6;
        v[3] = 1;
        v[4] = 3;
        v[5] = 5;

        BT tree5(v);
        IsLeaf<int>(loctestnum, loctesterr, tree5.Root(), false);
            IsLeaf<int>(loctestnum, loctesterr, tree5.Root().LeftChild(), false);
            IsLeaf<int>(loctestnum, loctesterr, tree5.Root().RightChild(), false);
            IsLeaf<int>(loctestnum, loctesterr, tree5.Root().LeftChild().LeftChild(), true);
            IsLeaf<int>(loctestnum, loctesterr, tree5.Root().LeftChild().RightChild(), true);
            IsLeaf<int>(loctestnum, loctesterr, tree5.Root().RightChild().LeftChild(), true);

            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root(), true);
            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild(), true);
            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root().RightChild(), true);
            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild().LeftChild(), false);
            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild().RightChild(), false);
            HasLeftChild<int>(loctestnum, loctesterr, tree5.Root().RightChild().LeftChild(), false);

            HasRightChild<int>(loctestnum, loctesterr, tree5.Root(), true);
            HasRightChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild(), true);
            HasRightChild<int>(loctestnum, loctesterr, tree5.Root().RightChild(), false);
            HasRightChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild().LeftChild(), false);
            HasRightChild<int>(loctestnum, loctesterr, tree5.Root().LeftChild().RightChild(), false);
            HasRightChild<int>(loctestnum, loctesterr, tree5.Root().RightChild().LeftChild(), false);

            GetElement<int>(loctestnum, loctesterr, tree5.Root(), true, 4);
            GetElement<int>(loctestnum, loctesterr, tree5.Root().LeftChild(), true, 2);
            GetElement<int>(loctestnum, loctesterr, tree5.Root().RightChild(), true, 6);
            GetElement<int>(loctestnum, loctesterr, tree5.Root().LeftChild().LeftChild(), true, 1);
            GetElement<int>(loctestnum, loctesterr, tree5.Root().LeftChild().RightChild(), true, 3);
            GetElement<int>(loctestnum, loctesterr, tree5.Root().RightChild().LeftChild(), true, 5);
            
        
    }
    catch (exception &exc) {
        loctestnum++;
        loctesterr++;
        cout << endl << "Unmanaged error! " << exc.what() << endl;
    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "Unmanaged error! " << endl;
    }
    
    cout << "End of My BinaryTree<int> Test! (Errors/Tests: " << loctesterr << "/" << loctestnum << ")" << endl;
    testnum += loctestnum;
    testerr += loctesterr;
}

/* ************************************************************************** */

void my_binarytree_int(unsigned int &testnum, unsigned int &testerr) {

    cout << endl << "Begin of My BinaryTreeLst<int> Test:" << endl;
    binarytreetestint<lasd::BinaryTreeLnk<int>>(testnum, testerr);

    cout << endl << "Begin of My BinaryTreeVec<int> Test:" << endl;
    binarytreetestint<lasd::BinaryTreeVec<int>>(testnum, testerr);

    cout << endl << "End of All My BinaryTree<int> Tests! (Errors/Tests: " << testerr << "/" << testnum << ")" << endl;
}

/* ************************************************************************** */




void my_binarytree_test(unsigned int &testnum, unsigned int &testerr) {

    my_binarytree_int(testnum, testerr);

}
