#include <iostream>

#include "../../zlasdtest/vector/vector.hpp"
#include "../../zlasdtest/stack/stack.hpp"
#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/mappable.hpp"

#include "../../stack/lst/stacklst.hpp"
#include "../../stack/vec/stackvec.hpp"


using namespace std;
/*
void my_vector_string(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My Vector<string>; "  << endl;

    try
    {
        lasd::SortableVector<string> vec1;
        Empty(loctestnum, loctesterr, vec1, true);
        lasd::SortableVector<string> vec2(5);
        vec1=vec2;
        Empty(loctestnum, loctesterr, vec1, false);
        EqualVector(loctestnum, loctesterr, vec1, vec2, true);
        Size(loctestnum, loctesterr, vec1, false, 0);
        Size(loctestnum, loctesterr, vec2, true, 5);
        lasd::SortableVector<string> vec3;
        vec2=vec3;
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec3.Resize(10);
        Size(loctestnum, loctesterr, vec3, true, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 0, string("zero"));
        SetAt(loctestnum, loctesterr, vec3, true, 1, string("uno"));
        SetAt(loctestnum, loctesterr, vec3, true, 2, string("due"));
        SetAt(loctestnum, loctesterr, vec3, false, 16, string("non valido"));
        Empty(loctestnum, loctesterr, vec2, true);
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec2=(std::move(vec3));
        Size(loctestnum, loctesterr, vec2, true, 10);
        Size(loctestnum, loctesterr, vec3, true, 0);
        GetAt(loctestnum, loctesterr, vec2, true, 0, string("zero"));
        GetAt(loctestnum, loctesterr, vec2, true, 1, string("uno"));
        GetAt(loctestnum, loctesterr, vec2, true, 2, string("due"));
        GetAt(loctestnum, loctesterr, vec2, false, 16, string("non valido"));
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<string>);

        vec3.Resize(10);
        Size(loctestnum, loctesterr, vec3, true, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 0, string("10"));
        SetAt(loctestnum, loctesterr, vec3, true, 1, string("9"));
        SetAt(loctestnum, loctesterr, vec3, true, 2, string("8"));
        SetAt(loctestnum, loctesterr, vec3, true, 3, string("7"));
        SetAt(loctestnum, loctesterr, vec3, true, 4, string("6"));
        SetAt(loctestnum, loctesterr, vec3, true, 5, string("5"));
        SetAt(loctestnum, loctesterr, vec3, true, 6, string("4"));
        SetAt(loctestnum, loctesterr, vec3, true, 7, string("3"));
        SetAt(loctestnum, loctesterr, vec3, true, 8, string("2"));
        SetAt(loctestnum, loctesterr, vec3, true, 9, string("1"));
        vec2= (std::move(vec3));
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<string>);
        vec2.Sort();
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<string>);
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<string>);
        vec2.Resize(3);
        Size(loctestnum, loctesterr, vec2, true, 3);
        SetAt(loctestnum, loctesterr, vec2, true, 0, string("1"));
        SetAt(loctestnum, loctesterr, vec2, true, 1, string("2"));
        vec2.Sort();
        GetAt(loctestnum, loctesterr, vec2, true, 0, string("1"));
        GetAt(loctestnum, loctesterr, vec2, true, 1, string("2"));


    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Vector<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
}

void my_vector_double(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My Vector<double>; " << endl;

    try
    {
        lasd::SortableVector<double> vec1;
        Empty(loctestnum, loctesterr, vec1, true);
        lasd::SortableVector<double> vec2(5);
        vec1=vec2;
        Empty(loctestnum, loctesterr, vec1, false);
        EqualVector(loctestnum, loctesterr, vec1, vec2, true);
        Size(loctestnum, loctesterr, vec1, false, 0);
        Size(loctestnum, loctesterr, vec2, true, 5);
        lasd::SortableVector<double> vec3;
        vec2=vec3;
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec3.Resize(10);
        Size(loctestnum, loctesterr, vec3, true, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 0, 0.0);
        SetAt(loctestnum, loctesterr, vec3, true, 1, 1.1);
        SetAt(loctestnum, loctesterr, vec3, true, 2, 2.2);
        SetAt(loctestnum, loctesterr, vec3, false, 16, 0.0);
        Empty(loctestnum, loctesterr, vec2, true);
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec2=(std::move(vec3));
        Size(loctestnum, loctesterr, vec2, true, 10);
        Size(loctestnum, loctesterr, vec3, true, 0);
        GetAt(loctestnum, loctesterr, vec2, true, 0, 0.0);
        GetAt(loctestnum, loctesterr, vec2, true, 1, 1.1);
        GetAt(loctestnum, loctesterr, vec2, true, 2, 2.2);
        GetAt(loctestnum, loctesterr, vec2, false, 16, 0.0);
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<double>);

    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Vector<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
} */

template<typename Stk>
void my_stackTest_int(Stk& stk, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My List<int>; " << endl;

    try
    {
        Empty(loctestnum, loctesterr, stk, true);
        lasd::Vector<int> vec(10);
        SetAt(loctestnum, loctesterr, vec, true, 0, 10);
        SetAt(loctestnum, loctesterr, vec, true, 1, 9);
        SetAt(loctestnum, loctesterr, vec, true, 2, 8);
        SetAt(loctestnum, loctesterr, vec, true, 3, 7);
        SetAt(loctestnum, loctesterr, vec, true, 4, 6);
        SetAt(loctestnum, loctesterr, vec, true, 5, 5);
        SetAt(loctestnum, loctesterr, vec, true, 6, 4);
        SetAt(loctestnum, loctesterr, vec, true, 7, 3);
        SetAt(loctestnum, loctesterr, vec, true, 8, 2);
        SetAt(loctestnum, loctesterr, vec, true, 9, 1);
        Traverse(loctestnum, loctesterr, vec, true, TraversePrint<int>);
        Stk stk2(vec);
        Empty(loctestnum, loctesterr, stk2, false);
        Size(loctestnum, loctesterr, stk2, true, 10);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<int>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        stk.Clear();
        Empty(loctestnum, loctesterr, stk, true);
        stk=stk2;
        Empty(loctestnum, loctesterr, stk, false);
        EqualStack(loctestnum, loctesterr, stk, stk2, true);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<int>);
        Stk stk3(std::move(stk2));
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<int>);
        Traverse(loctestnum, loctesterr, stk3, true, TraversePrint<int>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, false);
        Empty(loctestnum, loctesterr, stk, true);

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


template<typename Stk>
void my_stackTest_double(Stk& stk, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My List<double>; " << endl;

    try
    {
        Empty(loctestnum, loctesterr, stk, true);
        lasd::Vector<double> vec(10);
        SetAt(loctestnum, loctesterr, vec, true, 0, 10.0);
        SetAt(loctestnum, loctesterr, vec, true, 1, 9.0);
        SetAt(loctestnum, loctesterr, vec, true, 2, 8.0);
        SetAt(loctestnum, loctesterr, vec, true, 3, 7.0);
        SetAt(loctestnum, loctesterr, vec, true, 4, 6.0);
        SetAt(loctestnum, loctesterr, vec, true, 5, 5.0);
        SetAt(loctestnum, loctesterr, vec, true, 6, 4.0);
        SetAt(loctestnum, loctesterr, vec, true, 7, 3.0);
        SetAt(loctestnum, loctesterr, vec, true, 8, 2.0);
        SetAt(loctestnum, loctesterr, vec, true, 9, 1.0);
        Traverse(loctestnum, loctesterr, vec, true, TraversePrint<double>);
        Stk stk2(vec);
        Empty(loctestnum, loctesterr, stk2, false);
        Size(loctestnum, loctesterr, stk2, true, 10);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<double>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        stk.Clear();
        Empty(loctestnum, loctesterr, stk, true);
        stk=stk2;
        Empty(loctestnum, loctesterr, stk, false);
        EqualStack(loctestnum, loctesterr, stk, stk2, true);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<double>);
        Stk stk3(std::move(stk2));
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<double>);
        Traverse(loctestnum, loctesterr, stk3, true, TraversePrint<double>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, false);
        Empty(loctestnum, loctesterr, stk, true);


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


template<typename Stk>
void my_stackTest_string(Stk& stk, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My List<string>; " << endl;

    try
    {
        Empty(loctestnum, loctesterr, stk, true);
        lasd::Vector<string> vec(10);
        SetAt(loctestnum, loctesterr, vec, true, 0, string("10.0"));
        SetAt(loctestnum, loctesterr, vec, true, 1, string("9.0"));
        SetAt(loctestnum, loctesterr, vec, true, 2, string("8.0"));
        SetAt(loctestnum, loctesterr, vec, true, 3, string("7.0"));
        SetAt(loctestnum, loctesterr, vec, true, 4, string("6.0"));
        SetAt(loctestnum, loctesterr, vec, true, 5, string("5.0"));
        SetAt(loctestnum, loctesterr, vec, true, 6, string("4.0"));
        SetAt(loctestnum, loctesterr, vec, true, 7, string("3.0"));
        SetAt(loctestnum, loctesterr, vec, true, 8, string("2.0"));
        SetAt(loctestnum, loctesterr, vec, true, 9, string("1.0"));
        Traverse(loctestnum, loctesterr, vec, true, TraversePrint<string>);
        Stk stk2(vec);
        Empty(loctestnum, loctesterr, stk2, false);
        Size(loctestnum, loctesterr, stk2, true, 10);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<string>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        stk.Clear();
        Empty(loctestnum, loctesterr, stk, true);
        stk=stk2;
        Empty(loctestnum, loctesterr, stk, false);
        EqualStack(loctestnum, loctesterr, stk, stk2, true);
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<string>);
        Stk stk3(std::move(stk2));
        Traverse(loctestnum, loctesterr, stk2, true, TraversePrint<string>);
        Traverse(loctestnum, loctesterr, stk3, true, TraversePrint<string>);
        EqualStack(loctestnum, loctesterr, stk, stk2, false);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, true);
        Pop(loctestnum, loctesterr, stk, false);
        Empty(loctestnum, loctesterr, stk, true);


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

void my_stack_int(unsigned int& testnum, unsigned int& testerr) {
    cout << endl << "Inizio My StackVec<int> Test:" << endl;
    lasd::StackVec<int> stkVec;
    cout << endl << "Inzio di My StackVec<int> test:" << endl;
    my_stackTest_int(stkVec, testnum, testerr);
    lasd::StackLst<int> stkLst;
    cout << endl << "Inzio di My StackLst<int> test:" << endl;
    my_stackTest_int(stkLst, testnum, testerr);

    cout << endl << "Fine di tutti i My Stack<int> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl;
}

void my_stack_double(unsigned int& testnum, unsigned int& testerr) {
    cout << endl << "Inizio My StackVec<double> Test:" << endl;
    lasd::StackVec<double> stkVec;
    cout << endl << "Inzio di My StackVec<double> test:" << endl;
    my_stackTest_double(stkVec, testnum, testerr);
    lasd::StackLst<double> stkLst;
    cout << endl << "Inzio di My StackLst<double> test:" << endl;
    my_stackTest_double(stkLst, testnum, testerr);

    cout << endl << "Fine di tutti i My Stack<double> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl;

}

void my_stack_string(unsigned int& testnum, unsigned int& testerr) {
    cout << endl << "Inizio My StackVec<string> Test:" << endl;
    lasd::StackVec<string> stkVec;
    cout << endl << "Inzio di My StackVec<string> test:" << endl;
    my_stackTest_string(stkVec, testnum, testerr);
    lasd::StackLst<string> stkLst;
    cout << endl << "Inzio di My StackLst<string> test:" << endl;
    my_stackTest_string(stkLst, testnum, testerr);

    cout << endl << "Fine di tutti i My Stack<string> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl << endl;

}


void my_stack_test(unsigned int& testnum, unsigned int& testerr) {
    my_stack_int(testnum, testerr);
    my_stack_double(testnum, testerr);
    my_stack_string(testnum, testerr);
}