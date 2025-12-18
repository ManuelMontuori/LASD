#include <iostream>

/* ************************************************************************** */

#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/dictionary.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/testable.hpp"
#include "../../zlasdtest/container/mappable.hpp"

#include "../../zlasdtest/vector/vector.hpp"

#include "../../zlasdtest/binarytree/binarytree.hpp"
#include "../../zlasdtest/bst/bst.hpp"

/* ************************************************************************** */

#include "../../vector/vector.hpp"

#include "../../iterator/iterator.hpp"
#include "../../binarytree/binarytree.hpp"
#include "../../binarytree/lnk/binarytreelnk.hpp"
#include "../../binarytree/vec/binarytreevec.hpp"
#include "../../bst/bst.hpp"

/* ************************************************************************** */

using namespace std;

/* ************************************************************************** */

void my_bst_int(unsigned int &testnum, unsigned int &testerr) {

    cout << endl << "Begin of My BST<int> Test:" << endl;

    try {

        lasd::Vector<int> vec(5);

        for(unsigned long int i {0}; i < 5; ++i)
            vec[i] = i;

        lasd::BST<int> bst(vec);

        Traverse(testnum, testerr, bst, true, TraversePrint<int>);
        TraverseBreadth(testnum, testerr, bst, true, TraversePrint<int>);
        RemoveSuccessor(testnum, testerr, bst, true, -1);

        for(unsigned long int i {1}; i < 5; ++i)
            i % 2 ? RemoveMin(testnum, testerr, bst, true) : RemoveMax(testnum, testerr, bst, true);

        InsertC(testnum, testerr, bst, true, 5);
        InsertC(testnum, testerr, bst, true, 1);
        InsertC(testnum, testerr, bst, true, 2);
        InsertC(testnum, testerr, bst, true, 8);
        InsertC(testnum, testerr, bst, true, 6);

        
        
        // costruttore copy vuoto
        lasd::BST<int> bst3;
        lasd::BST<int> bst4{bst3};
        EqualBST(testnum, testerr, bst3, bst4);
        Empty(testnum, testerr, bst4, true);
        Empty(testnum, testerr, bst3, true);

        // costruttore move vuoto
        lasd::BST<int> bst5{move(bst3)};
        std::cout <<"QUI\n";
        EqualBST(testnum, testerr, bst4, bst5);
        Empty(testnum, testerr, bst5, true);
        Empty(testnum, testerr, bst3, true);

        Root(testnum, testerr, bst5, false, 0);
        Root(testnum, testerr, bst5, false, 0);
        Size(testnum, testerr, bst5, true, 0);

        Exists(testnum, testerr, bst4, false, 9);

        // vuoto = move(pieno)
        bst5 = move(bst4);
        Empty(testnum, testerr, bst5, true);
        

        bst5.Clear();
        Empty(testnum, testerr, bst5, true);


    }
    catch (...) {
        testnum++;
        testerr++;
        cout << endl << "Unmanaged error! " << endl;
    }
    
    cout << "End of My BST<int> Test! (Errors/Tests: " << testerr << "/" << testnum << ")" << endl;

}


void my_bst_double(unsigned int &testnum, unsigned int &testerr) {

    cout << endl << "Begin of My BST<double> Test:" << endl;

    try {

        lasd::Vector<double> vec(5);

        for(unsigned long int i {0}; i < 5; ++i)
            vec[i] = static_cast<double>(i);

        lasd::BST<double> bst(vec);

        Traverse(testnum, testerr, bst, true, TraversePrint<double>);
        TraverseBreadth(testnum, testerr, bst, true, TraversePrint<double>);
        RemoveSuccessor(testnum, testerr, bst, true, -1.0);

        for(unsigned long int i {1}; i < 5; ++i)
            i % 2 ? RemoveMin(testnum, testerr, bst, true) : RemoveMax(testnum, testerr, bst, true);

        InsertC(testnum, testerr, bst, true, 5.0);
        InsertC(testnum, testerr, bst, true, 1.0);
        InsertC(testnum, testerr, bst, true, 2.0);
        InsertC(testnum, testerr, bst, true, 8.0);
        InsertC(testnum, testerr, bst, true, 6.0);

        
        
        // costruttore copy vuoto
        lasd::BST<double> bst3;
        lasd::BST<double> bst4{bst3};
        EqualBST(testnum, testerr, bst3, bst4);
        Empty(testnum, testerr, bst4, true);
        Empty(testnum, testerr, bst3, true);

        // costruttore move vuoto
        lasd::BST<double> bst5{move(bst3)};
        std::cout <<"QUI\n";
        EqualBST(testnum, testerr, bst4, bst5);
        Empty(testnum, testerr, bst5, true);
        Empty(testnum, testerr, bst3, true);

        Root(testnum, testerr, bst5, false, 0.0);
        Root(testnum, testerr, bst5, false, 0.0);
        Size(testnum, testerr, bst5, true, 0);

        Exists(testnum, testerr, bst4, false, 9.0);

        // vuoto = move(pieno)
        bst5 = move(bst4);
        Empty(testnum, testerr, bst5, true);
        

        bst5.Clear();
        Empty(testnum, testerr, bst5, true);
    }

    catch (...) {
        testnum++;
        testerr++;
        cout << endl << "Unmanaged error! " << endl;
    }
    
    cout << "End of My BST<double> Test! (Errors/Tests: " << testerr << "/" << testnum << ")" << endl;
}

void my_bst_string(unsigned int &testnum, unsigned int &testerr) {

    cout << endl << "Begin of My BST<string> Test:" << endl;

    try {

    lasd::Vector<string> vec(5);

    for(unsigned long int i {0}; i < 5; ++i)
        vec[i] = string(std::to_string(i));

    lasd::BST<string> bst(vec);

    Traverse(testnum, testerr, bst, true, TraversePrint<string>);
    TraverseBreadth(testnum, testerr, bst, true, TraversePrint<string>);
    RemoveSuccessor(testnum, testerr, bst, true, string("-1"));

    for(unsigned long int i {1}; i < 5; ++i)
        i % 2 ? RemoveMin(testnum, testerr, bst, true) : RemoveMax(testnum, testerr, bst, true);

    InsertC(testnum, testerr, bst, true, string("5"));
    InsertC(testnum, testerr, bst, true, string("1"));
    InsertC(testnum, testerr, bst, true, string("2"));
    InsertC(testnum, testerr, bst, true, string("8"));
    InsertC(testnum, testerr, bst, true, string("6"));

    lasd::BST<string> bst3;
    lasd::BST<string> bst4{bst3};
    EqualBST(testnum, testerr, bst3, bst4);
    Empty(testnum, testerr, bst4, true);
    Empty(testnum, testerr, bst3, true);

    lasd::BST<string> bst5{move(bst3)};
    std::cout <<"QUI\n";
    EqualBST(testnum, testerr, bst4, bst5);
    Empty(testnum, testerr, bst5, true);
    Empty(testnum, testerr, bst3, true);

    Root(testnum, testerr, bst5, false, string("0"));
    Root(testnum, testerr, bst5, false, string("0"));
    Size(testnum, testerr, bst5, true, 0);

    Exists(testnum, testerr, bst4, false, string("9"));

    bst5 = move(bst4);
    Empty(testnum, testerr, bst5, true);

    bst5.Clear();
    Empty(testnum, testerr, bst5, true);

    } 

    catch (...) {
        testnum++;
        testerr++;
        cout << endl << "Unmanaged error! " << endl;
    }
    
    cout << "End of My BST<string> Test! (Errors/Tests: " << testerr << "/" << testnum << ")" << endl;
}

/* ************************************************************************** */

void my_bst_test(unsigned int &testnum, unsigned int &testerr) {

    my_bst_int(testnum, testerr);
    my_bst_double(testnum, testerr);
    my_bst_string(testnum, testerr);


}
