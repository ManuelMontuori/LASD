#include <iostream>

#include "../../zlasdtest/vector/vector.hpp"
#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/mappable.hpp"
#include "../../zlasdtest/list/list.hpp"
#include "../../zlasdtest/container/dictionary.hpp"



using namespace std;


void my_list_string(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My List<string>; "  << endl;

    try
    {
        lasd::SortableVector<string> vec2(5);
        Size(loctestnum, loctesterr, vec2, true, 5);
        SetAt(loctestnum, loctesterr, vec2, true, 0, string("1"));
        SetAt(loctestnum, loctesterr, vec2, true, 1, string("2"));
        SetAt(loctestnum, loctesterr, vec2, true, 2, string("3"));
        SetAt(loctestnum, loctesterr, vec2, true, 3, string("4"));
        SetAt(loctestnum, loctesterr, vec2, true, 4, string("5"));
        lasd::List<string> lst(vec2);
        lasd::SortableVector<string> vec(lst);
        EqualVector(loctestnum, loctesterr, vec2, vec, true);
        Empty(loctestnum, loctesterr, lst, false);
        lasd::List<string> lst2;
        Empty(loctestnum, loctesterr, lst2, true);
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        lst2.Clear();
        Empty(loctestnum, loctesterr, lst2, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        InsertAtBack(loctestnum, loctesterr, lst, true, string("10"));
        InsertAtBack(loctestnum, loctesterr, lst, true, string("10"));
        InsertAtBack(loctestnum, loctesterr, lst, true, string("10"));
        InsertAtBack(loctestnum, loctesterr, lst, true, string("10"));
        InsertAtBack(loctestnum, loctesterr, lst, true, string("10"));
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveAll(loctestnum, loctesterr, lst, true, vec2);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        Size(loctestnum, loctesterr, lst, true, 5);

        InsertSomeM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        lst2.Clear();
        InsertSomeC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveSome(loctestnum, loctesterr, lst2, true, vec2);
        Empty(loctestnum, loctesterr, lst2, true);

        vec2.Clear();
        Empty(loctestnum, loctesterr, vec2, true);
        lst2.Clear();
        InsertAllM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveAll(loctestnum, loctesterr, lst2, true, vec2);
        lst2.Clear();
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        lst=lst2;
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        InsertAtFront(loctestnum, loctesterr, lst2, true, string("1"));
        InsertAtBack(loctestnum, loctesterr, lst, true, string("5"));     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        InsertAtBack(loctestnum, loctesterr, lst, true, string("1"));     
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        InsertAtBack(loctestnum, loctesterr, lst2, true, string("5"));     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Remove(loctestnum, loctesterr, lst2, true, lst.Back());
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<string>);
        EqualList(loctestnum, loctesterr, lst, lst2, false);

    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of List<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
}

void my_list_double(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My List<double>; " << endl;

    try
    {
        lasd::SortableVector<double> vec2(5);
        Size(loctestnum, loctesterr, vec2, true, 5);
        SetAt(loctestnum, loctesterr, vec2, true, 0, 1.0);
        SetAt(loctestnum, loctesterr, vec2, true, 1, 2.0);
        SetAt(loctestnum, loctesterr, vec2, true, 2, 3.0);
        SetAt(loctestnum, loctesterr, vec2, true, 3, 4.0);
        SetAt(loctestnum, loctesterr, vec2, true, 4, 5.0);
        lasd::List<double> lst(vec2);
        lasd::SortableVector<double> vec(lst);
        EqualVector(loctestnum, loctesterr, vec2, vec, true);
        Empty(loctestnum, loctesterr, lst, false);
        lasd::List<double> lst2;
        Empty(loctestnum, loctesterr, lst2, true);
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        lst2.Clear();
        Empty(loctestnum, loctesterr, lst2, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10.0);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10.0);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10.0);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10.0);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10.0);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveAll(loctestnum, loctesterr, lst, true, vec2);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        Size(loctestnum, loctesterr, lst, true, 5);

        InsertSomeM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        lst2.Clear();
        InsertSomeC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveSome(loctestnum, loctesterr, lst2, true, vec2);
        Empty(loctestnum, loctesterr, lst2, true);


        vec2.Clear();
        Empty(loctestnum, loctesterr, vec2, true);
        lst2.Clear();
        InsertAllM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveAll(loctestnum, loctesterr, lst2, true, vec2);
        lst2.Clear();

        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        lst=lst2;
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1.0);
        InsertAtBack(loctestnum, loctesterr, lst, true, 5.0);     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        InsertAtBack(loctestnum, loctesterr, lst, true, 1.0);     
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        InsertAtBack(loctestnum, loctesterr, lst2, true, 5.0);     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Remove(loctestnum, loctesterr, lst2, true, lst.Back());
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<double>);
        EqualList(loctestnum, loctesterr, lst, lst2, false);


    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of List<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
}

void my_list_int(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My List<int>; " << endl;

    try
    {
        lasd::SortableVector<int> vec2(5);
        Size(loctestnum, loctesterr, vec2, true, 5);
        SetAt(loctestnum, loctesterr, vec2, true, 0, 1);
        SetAt(loctestnum, loctesterr, vec2, true, 1, 2);
        SetAt(loctestnum, loctesterr, vec2, true, 2, 3);
        SetAt(loctestnum, loctesterr, vec2, true, 3, 4);
        SetAt(loctestnum, loctesterr, vec2, true, 4, 5);
        lasd::List<int> lst(vec2);
        lasd::SortableVector<int> vec(lst);
        EqualVector(loctestnum, loctesterr, vec2, vec, true);
        Empty(loctestnum, loctesterr, lst, false);
        lasd::List<int> lst2;
        Empty(loctestnum, loctesterr, lst2, true);
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        lst2.Clear();
        Empty(loctestnum, loctesterr, lst2, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10);
        InsertAtBack(loctestnum, loctesterr, lst, true, 10);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveAll(loctestnum, loctesterr, lst, true, vec2);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        Size(loctestnum, loctesterr, lst, true, 5);
        lst2.Clear();
        InsertSomeM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        lst2.Clear();
        InsertSomeC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveSome(loctestnum, loctesterr, lst2, true, vec2);
        Empty(loctestnum, loctesterr, lst2, true);
        vec2.Clear();
        Empty(loctestnum, loctesterr, vec2, true);
        lst2.Clear();
        InsertAllM(loctestnum, loctesterr, lst2, true, std::move(vec2));
        InsertAllC(loctestnum, loctesterr, lst2, true, vec2);
        RemoveAll(loctestnum, loctesterr, lst2, true, vec2);
        lst2.Clear();
        
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        lst=lst2;
        EqualList(loctestnum, loctesterr, lst, lst2, true);
        InsertAtFront(loctestnum, loctesterr, lst2, true, 1);
        InsertAtBack(loctestnum, loctesterr, lst, true, 5);     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, true);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        RemoveFromFront(loctestnum, loctesterr, lst, false);
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        InsertAtBack(loctestnum, loctesterr, lst, true, 1);     
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        InsertAtBack(loctestnum, loctesterr, lst2, true, 5);     
        EqualList(loctestnum, loctesterr, lst, lst2, false);
        Remove(loctestnum, loctesterr, lst2, true, lst.Back());
        Traverse(loctestnum, loctesterr, lst, true, TraversePrint<int>);
        EqualList(loctestnum, loctesterr, lst, lst2, false);


    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of List<int> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;

}


void my_list_test(unsigned int& testnum, unsigned int& testerr) {
    my_list_int(testnum, testerr);
    my_list_double(testnum, testerr);
    my_list_string(testnum, testerr);
}