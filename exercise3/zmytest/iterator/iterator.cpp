#include <iostream>

/* ************************************************************************** */

#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/dictionary.hpp"
#include "../../zlasdtest/container/traversable.hpp"

#include "../../zlasdtest/iterator/iterator.hpp"
#include "../../zlasdtest/binarytree/binarytree.hpp"
#include "../../zlasdtest/bst/bst.hpp"

/* ************************************************************************** */

#include "../../vector/vector.hpp"

#include "../../iterator/iterator.hpp"
#include "../../binarytree/binarytree.hpp"
#include "../../binarytree/lnk/binarytreelnk.hpp"
#include "../../binarytree/vec/binarytreevec.hpp"
#include "../../bst/bst.hpp"

using namespace std; 

/* ************************************************************************** */

template <typename IT>
void EqualIterator(uint & testnum, uint & testerr, const IT & it1, const IT & it2) {
  bool tst;
  testnum++;
  try {
    cout << " " << testnum << " (" << testerr << ") The two iterators are " << ((tst = (it1 == it2)) ? "" : "not ") << "equal: ";
    cout << (tst ? "Correct" : "Error") << "!" << endl;
  }
  catch (exception & exc) {
    tst = false;
        cout << "\"" << exc.what() << "\": " << "Error!" << endl;
  }
  testerr += (1 - (uint) tst);
}

template <typename IT>
void NonEqualIterator(uint & testnum, uint & testerr, const IT & it1, const IT & it2) {
    bool tst;
    testnum++;
    try {
        cout << " " << testnum << " (" << testerr << ") The two iterators are " << ((tst = (it1 != it2)) ? "not " : "") << "equal: ";
        cout << (tst ? "Correct" : "Error") << "!" << endl;
    }
    catch (exception & exc) {
    tst = false;
        cout << "\"" << exc.what() << "\": " << "Error!" << endl;
    }
    testerr += (1 - (uint) tst);
}

/* ************************************************************************** */

template <typename IT>
void iteratorteststring(unsigned int &testnum, unsigned int &testerr) {
	unsigned int loctesterr{0};
	unsigned int loctestnum{0};

  	try {
		lasd::BST<string> tree;
        tree.Insert("Hello");
        tree.Insert("world");
        tree.Insert("!");
        tree.Insert("\n");
        tree.Insert("\t:)");

        IT it{tree};
        IT it2{tree};

        EqualIterator<IT>(loctestnum, loctesterr, it, it2);

        ++it2;
        
        NonEqualIterator<IT>(loctestnum, loctesterr, it, it2);

        lasd::BST<string> tree2 {tree};

        IT it3{tree2};

        NonEqualIterator<IT>(loctestnum, loctesterr, it, it2);
        


  	} 
  	catch (...) {
    	loctestnum++;
    	loctesterr++;
    	cout << endl << "Unmanaged error! " << endl;
  	}
 	cout << "End of My Iterator<string> Test! (Errors/Tests: " << loctesterr << "/" << loctestnum << ")" << endl;
	testnum += loctestnum;
	testerr += loctesterr;
}

/* ************************************************************************** */

void my_iterator_int(unsigned int &testnum, unsigned int &testerr) {
	unsigned int loctesterr{0};
	unsigned int loctestnum{0};
	cout << endl << "Begin of My Iterator<int> Test:" << endl;
	try {
        {
            cout << endl << "BrethOrderIterator<int> Test:" << endl;
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;

            lasd::BinaryTreeLnk<int> tree{vec};
            TraverseBreadth(loctestnum, loctesterr, tree, true, TraversePrint<int>);

            lasd::BTBreadthIterator<int> it{tree};

            for(int i = 0; !it.Terminated(); ++it, i++) {
                Terminated(loctestnum, loctesterr, it, false);
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);

            // test su albero vuoto
            tree.Clear();
            lasd::BTBreadthIterator<int> it2{tree};
            Terminated(loctestnum, loctesterr, it2, true);
            GetItrValue(loctestnum, loctesterr, it2, false, 0);

            // test reset
            lasd::BinaryTreeVec<int> tree2{vec};
            lasd::BTBreadthIterator<int> it3{tree2};
            GetItrValue(loctestnum, loctesterr, it3, true, vec[0]);
            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, vec[1]);
            it3.Reset();
            GetItrValue(loctestnum, loctesterr, it3, false, vec[1]);
            GetItrValue(loctestnum, loctesterr, it3, true, vec[0]);
            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, vec[1]);
            Terminated(loctestnum, loctesterr, it3, false);

            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, vec[2]);
            Terminated(loctestnum, loctesterr, it3, false);

            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, vec[3]);
            Terminated(loctestnum, loctesterr, it3, false);

            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, vec[4]);
            it3.Reset();

            Terminated(loctestnum, loctesterr, it3, false);
            GetItrValue(loctestnum, loctesterr, it3, true, vec[0]);


            // test settare valore
            lasd::BTBreadthMutableIterator<int> it4{tree2};
            for(int i = 0; !it4.Terminated(); ++it4, i++) {
                GetItrValue(loctestnum, loctesterr, it4, true, vec[i]);
                SetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
                GetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
            }
        }
        {
            cout << endl << "PreOrderIterator<int> Test:" << endl;
            // test generale
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;

            lasd::BinaryTreeLnk<int> tree{vec};

            lasd::BTPreOrderIterator<int> it{tree};
            TraversePreOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);


            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 0);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 1);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 3);
            ++it;
            std::cout << "POI QUI" << std::endl;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 4);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 2);
            ++it;

            Terminated(loctestnum, loctesterr, it, true);

            // test reset
            lasd::BinaryTreeVec<int> tree2{vec};
            lasd::BTPreOrderIterator<int> it3{tree2};
            GetItrValue(loctestnum, loctesterr, it3, true, 0);
            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, 1);
            it3.Reset();

            Terminated(loctestnum, loctesterr, it3, false);

            // test settare valore
            lasd::BTPreOrderMutableIterator<int> it4{tree2};
            for(int i = 0; !it4.Terminated(); ++it4, i++) {
                SetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
                GetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
            }
        }
        {
            cout << endl << "PostOrderIterator<int> Test:" << endl;
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;

            lasd::BinaryTreeLnk<int> tree{vec};

            lasd::BTPostOrderIterator<int> it{tree};
            TraversePostOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);


            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 3);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 4);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 1);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 2);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 0);
            ++it;

            Terminated(loctestnum, loctesterr, it, true);

            // test reset
            lasd::BinaryTreeVec<int> tree2{vec};
            lasd::BTPostOrderIterator<int> it3{tree2};
            GetItrValue(loctestnum, loctesterr, it3, true, 3);
            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, 4);
            it3.Reset();

            Terminated(loctestnum, loctesterr, it3, false);
            GetItrValue(loctestnum, loctesterr, it3, true, 3);


            // test settare valore
            lasd::BTPostOrderMutableIterator<int> it4{tree2};
            for(int i = 0; !it4.Terminated(); ++it4, i++) {
                SetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
                GetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
            }
        }
        {
            cout << endl << "InOrderIterator<int> Test:" << endl;
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;

            lasd::BinaryTreeLnk<int> tree{vec};

            lasd::BTInOrderIterator<int> it{tree};
            TraverseInOrder(loctestnum, loctesterr, tree, true, TraversePrint<int>);

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 3);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 1);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 4);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 0);
            ++it;

            Terminated(loctestnum, loctesterr, it, false);
            GetItrValue(loctestnum, loctesterr, it, true, 2);

            // test su albero vuoto
            tree.Clear();
            lasd::BTInOrderIterator<int> it2{tree};
            Terminated(loctestnum, loctesterr, it2, true);
            GetItrValue(loctestnum, loctesterr, it2, false, 0);

            // test reset
            lasd::BinaryTreeVec<int> tree2{vec};
            lasd::BTInOrderIterator<int> it3{tree2};
            GetItrValue(loctestnum, loctesterr, it3, true, 3);
            ++it3;
            GetItrValue(loctestnum, loctesterr, it3, true, 1);
            it3.Reset();

            Terminated(loctestnum, loctesterr, it3, false);
            GetItrValue(loctestnum, loctesterr, it3, true, 3);


            // test settare valore
            lasd::BTInOrderMutableIterator<int> it4{tree2};
            for(int i = 0; !it4.Terminated(); ++it4, i++) {
                SetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
                GetItrValue(loctestnum, loctesterr, it4, true, vec[i]+10);
            }
        }
        {
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            lasd::BTBreadthIterator<int> it{tree};
            lasd::BTBreadthIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);

            it.Reset();
            it2.Reset();

            Terminated(loctestnum, loctesterr, it, false);
            lasd::BTBreadthIterator<int> it3{move(it)};
            Terminated(loctestnum, loctesterr, it, true);

            it2.Reset();

        }
        {
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            lasd::BTBreadthMutableIterator<int> it{tree};
            lasd::BTBreadthMutableIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);
        }
         {

            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            vec[0] = 0;
            vec[1] = 1;
            vec[2] = 3;
            vec[3] = 4;
            vec[4] = 2;

            lasd::BTPreOrderIterator<int> it{tree};
            lasd::BTPreOrderIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);
        }
        {
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            vec[0] = 0;
            vec[1] = 1;
            vec[2] = 3;
            vec[3] = 4;
            vec[4] = 2;

            lasd::BTPreOrderMutableIterator<int> it{tree};
            lasd::BTPreOrderMutableIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);

            it.Reset();
            it2.Reset();

            Terminated(loctestnum, loctesterr, it, false);
            lasd::BTPreOrderMutableIterator<int> it3{move(it)};
            Terminated(loctestnum, loctesterr, it, true);

            for(int i = 0; !it2.Terminated(); ++i, ++it2, ++it3) {
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it3, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it2, true);
            Terminated(loctestnum, loctesterr, it3, true);

        }
        {

            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            vec[0] = 3;
            vec[1] = 4;
            vec[2] = 1;
            vec[3] = 2;
            vec[4] = 0;

            lasd::BTPostOrderIterator<int> it{tree};
            lasd::BTPostOrderIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);

        }
        {
            lasd::Vector<int> vec{5};
            for(int i = 0; i < 5; i++)
                vec[i] = i;
            
            lasd::BinaryTreeVec<int> tree{vec};

            vec[0] = 3;
            vec[1] = 4;
            vec[2] = 1;
            vec[3] = 2;
            vec[4] = 0;

            lasd::BTPostOrderMutableIterator<int> it{tree};
            lasd::BTPostOrderMutableIterator<int> it2{it};

            for(int i = 0; !it.Terminated(); ++i, ++it, ++it2) {
                GetItrValue(loctestnum, loctesterr, it, true, vec[i]);
                GetItrValue(loctestnum, loctesterr, it2, true, vec[i]);
            }
            Terminated(loctestnum, loctesterr, it, true);
            Terminated(loctestnum, loctesterr, it2, true);


        }
  	}
  	catch (...) {
		loctestnum++;
		loctesterr++;
		cout << endl << "Unmanaged error! " << endl;
	}
  	cout << "End of My Iterator<int> Test! (Errors/Tests: " << loctesterr << "/" << loctestnum << ")" << endl;
	testnum += loctestnum;
	testerr += loctesterr;
}


void my_iterator_str(unsigned int &testnum, unsigned int &testerr) {

    cout << endl << "Begin of BTPreOrderIterator<string> Test:" << endl;
    iteratorteststring<lasd::BTPreOrderIterator<string>>(testnum, testerr);

    cout << endl << "Begin of BTPostOrderIterator<string> Test:" << endl;
    iteratorteststring<lasd::BTPostOrderIterator<string>>(testnum, testerr);


    cout << endl << "Begin of BTInOrderIterator<string> Test:" << endl;
    iteratorteststring<lasd::BTInOrderIterator<string>>(testnum, testerr);


    cout << endl << "Begin of BTBreadthIterator<string> Test:" << endl;
    iteratorteststring<lasd::BTBreadthIterator<string>>(testnum, testerr);


}


/* ************************************************************************** */

void my_iterator_test(unsigned int &testnum, unsigned int &testerr) {
	my_iterator_int(testnum, testerr);
    my_iterator_str(testnum, testerr);

}