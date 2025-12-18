#include <iostream>

#include "../../zlasdtest/vector/vector.hpp"
#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/mappable.hpp"


using namespace std;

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
}

void my_vector_int(unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My Vector<int>; " << endl;

    try
    {
        lasd::SortableVector<int> vec1;
        Empty(loctestnum, loctesterr, vec1, true);
        lasd::SortableVector<int> vec2(5);
        vec1=vec2;
        Empty(loctestnum, loctesterr, vec1, false);
        EqualVector(loctestnum, loctesterr, vec1, vec2, true);
        NonEqualVector(loctestnum, loctesterr, vec1, vec2, false);
        Size(loctestnum, loctesterr, vec1, false, 0);
        Size(loctestnum, loctesterr, vec2, true, 5);
        lasd::SortableVector<int> vec3;
        vec2=vec3;
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec3.Resize(10);
        Size(loctestnum, loctesterr, vec3, true, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 0, 0);
        SetAt(loctestnum, loctesterr, vec3, true, 1, 1);
        SetAt(loctestnum, loctesterr, vec3, true, 2, 2);
        SetAt(loctestnum, loctesterr, vec3, false, 16, 0);
        Empty(loctestnum, loctesterr, vec2, true);
        Size(loctestnum, loctesterr, vec2, true, 0);
        vec2=(std::move(vec3));
        Size(loctestnum, loctesterr, vec2, true, 10);
        Size(loctestnum, loctesterr, vec3, true, 0);
        GetAt(loctestnum, loctesterr, vec2, true, 0, 0);
        GetAt(loctestnum, loctesterr, vec2, true, 1, 1);
        GetAt(loctestnum, loctesterr, vec2, true, 2, 2);
        GetAt(loctestnum, loctesterr, vec2, false, 16, 0);
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<int>);
        vec3.Resize(10);
        Size(loctestnum, loctesterr, vec3, true, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 0, 10);
        SetAt(loctestnum, loctesterr, vec3, true, 1, 9);
        SetAt(loctestnum, loctesterr, vec3, true, 2, 8);
        SetAt(loctestnum, loctesterr, vec3, true, 3, 7);
        SetAt(loctestnum, loctesterr, vec3, true, 4, 6);
        SetAt(loctestnum, loctesterr, vec3, true, 5, 5);
        SetAt(loctestnum, loctesterr, vec3, true, 6, 4);
        SetAt(loctestnum, loctesterr, vec3, true, 7, 3);
        SetAt(loctestnum, loctesterr, vec3, true, 8, 2);
        SetAt(loctestnum, loctesterr, vec3, true, 9, 1);
        vec2= (std::move(vec3));
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<int>);
        vec2.Sort();
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<int>);
        GetAt(loctestnum, loctesterr, vec2, true, 0, 1);
        GetAt(loctestnum, loctesterr, vec2, true, 1, 2);
        GetAt(loctestnum, loctesterr, vec2, true, 2, 3);
        GetAt(loctestnum, loctesterr, vec2, true, 3, 4);
        GetAt(loctestnum, loctesterr, vec2, true, 4, 5);
        GetAt(loctestnum, loctesterr, vec2, true, 5, 6);
        GetAt(loctestnum, loctesterr, vec2, true, 6, 7);
        GetAt(loctestnum, loctesterr, vec2, true, 7, 8);
        GetAt(loctestnum, loctesterr, vec2, true, 8, 9);
        GetAt(loctestnum, loctesterr, vec2, true, 9, 10);
        Fold(loctestnum, loctesterr, vec2, true, FoldAdd<int>, 0, 55);
        Map(loctestnum, loctesterr, vec2, true, [](int &i) {++i;});
        Traverse(loctestnum, loctesterr, vec2, true, TraversePrint<int>);
        vec2.Resize(3);
        Size(loctestnum, loctesterr, vec2, true, 3);
        SetAt(loctestnum, loctesterr, vec2, true, 0, 1);
        SetAt(loctestnum, loctesterr, vec2, true, 1, 2);
        vec2.Sort();
        GetAt(loctestnum, loctesterr, vec2, true, 0, 1);
        GetAt(loctestnum, loctesterr, vec2, true, 1, 2);

    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Vector<int> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;

}


void my_vector_test(unsigned int& testnum, unsigned int& testerr) {
    my_vector_int(testnum, testerr);
    my_vector_double(testnum, testerr);
    my_vector_string(testnum, testerr);
}