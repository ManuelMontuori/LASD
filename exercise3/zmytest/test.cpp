
/* ************************************************************************** */

#include <iostream>
#include "vector/vector.hpp"
#include "list/list.hpp"
#include "queue/queue.hpp"
#include "stack/stack.hpp"
#include "iterator/iterator.hpp"
#include "binarytree/binarytree.hpp"
#include "bst/bst.hpp"
#include <functional>


using namespace std;
unsigned int testnum{0}, testerr{0};
using TestFun= function<void(unsigned int &, unsigned int &)>;

/* ************************************************************************** */

void run(TestFun fun) {
  unsigned int loctestnum{0}, loctesterr{0};
  fun(loctestnum, loctesterr);
  testnum += loctestnum;
  testerr += loctesterr;
}


void runTest1() {

  run(my_vector_test);

  run(my_list_test);

  run(my_queue_test);

  run(my_stack_test);

}

void runTest2() {

  run(my_iterator_test);

  run(my_binarytree_test);

  run(my_bst_test);


}

void runTest3() {

//  run(my_hashtable_test);


}




void mytest() {

  cout << endl << endl << "==================== Inizio test personali Es1 ====================" << endl;
  runTest1();
  cout << "==================== Fine test personali Es1 ====================" << endl;
  cout << "Esercizio 1 Risutato: Errori/Test:" << testerr << "/" << testnum << endl;
  
  
  unsigned int testnum1 {testnum}, testerr1{testerr};
  testerr=testnum=0;
  cout << endl << endl << "==================== Inizio test personali Es2 ====================" << endl;
  runTest2();
  cout << "==================== Fine test personali Es2 ====================" << endl;
  cout << "Esercizio 2 Risutato: Errori/Test:" << testerr << "/" << testnum << endl;
  
  
  unsigned int testnum2 {testnum}, testerr2{testerr};
  testerr=testnum=0;
  cout << endl << endl << "==================== Inizio test personali Es3 ====================" << endl;
  runTest3();
  cout << "==================== Fine test personali Es3 ====================" << endl;
  cout << "Esercizio 1 Risutato: Errori/Test:" << testerr << "/" << testnum << endl;

  cout << endl << endl;
  cout << endl << "##################################### Fine test personali #####################################" << endl;
  cout << endl << "##################################### Risultati dei test  #####################################" << endl;
  cout << endl << "Esercizio 1 Risultato: Errori/Test: " << testerr1 << "/" << testnum1 << endl;
  cout << endl << "Exercise 2 Results: Errori/Test: " << testerr2 << "/" << testnum2 << endl;
  cout << endl << "Exercise 3 Results: Errori/Test: " << testerr << "/" << testnum << endl << endl;
  cout << endl << "Totale risultati: Errori/Test: " << testerr1 + testerr2 + testerr << "/" << testnum1 + testnum2 + testnum << endl;
  cout << endl << "##################################### Fine Risultati dei test #####################################" << endl;
  
  
  }
