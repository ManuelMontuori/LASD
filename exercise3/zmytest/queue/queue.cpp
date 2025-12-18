#include <iostream>
#include <functional>
#include "../../zlasdtest/vector/vector.hpp"
#include "../../zlasdtest/container/container.hpp"
#include "../../zlasdtest/container/linear.hpp"
#include "../../zlasdtest/container/traversable.hpp"
#include "../../zlasdtest/container/mappable.hpp"
#include "../../zlasdtest/queue/queue.hpp"
#include "../../queue/vec/queuevec.hpp"
#include "../../queue/lst/queuelst.hpp"



using namespace std;

template<typename Que>
void queueTestString(Que& que, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My Queue<string>; "  << endl;

    try
    {
        Empty(loctestnum, loctesterr, que, true);
        Que que2;
        Que que3(que2);
        Que que4(std::move(que2));
        Empty(loctestnum, loctesterr, que2, true);
        Empty(loctestnum, loctesterr, que3, true);
        Empty(loctestnum, loctesterr, que4, true);
        EnqueueM(loctestnum, loctesterr, que3, string("1.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("2.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("3.0"));
        EnqueueC(loctestnum, loctesterr, que, string("1.0"));
        EnqueueC(loctestnum, loctesterr, que, string("2.0"));
        EnqueueC(loctestnum, loctesterr, que, string("3.0"));
        EqualQueue(loctestnum, loctesterr, que, que3, true);
        EnqueueM(loctestnum, loctesterr, que3, string("4.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("5.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("6.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("7.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("8.0"));
        EnqueueM(loctestnum, loctesterr, que3, string("9.0"));
        Size(loctestnum, loctesterr, que3, true, 9);
        for(unsigned int i=0; i<30; i++) 
            EnqueueC(loctestnum, loctesterr, que, string(to_string(i)));
        for(unsigned int i=0; i<30; i++) 
            Dequeue(loctestnum, loctesterr, que, true);


    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Queue<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
}

template<typename Que>
void queueTestDouble(Que& que, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout  << "Inizio test My Queue<double>; " << endl;

    try
    {
        Empty(loctestnum, loctesterr, que, true);
        Que que2;
        Que que3(que2);
        Que que4(std::move(que2));
        Empty(loctestnum, loctesterr, que2, true);
        Empty(loctestnum, loctesterr, que3, true);
        Empty(loctestnum, loctesterr, que4, true);
        EnqueueM(loctestnum, loctesterr, que3, 1.0);
        EnqueueM(loctestnum, loctesterr, que3, 2.0);
        EnqueueM(loctestnum, loctesterr, que3, 3.0);
        EnqueueC(loctestnum, loctesterr, que, 1.0);
        EnqueueC(loctestnum, loctesterr, que, 2.0);
        EnqueueC(loctestnum, loctesterr, que, 3.0);
        EqualQueue(loctestnum, loctesterr, que, que3, true);
        EnqueueM(loctestnum, loctesterr, que3, 4.0);
        EnqueueM(loctestnum, loctesterr, que3, 5.0);
        EnqueueM(loctestnum, loctesterr, que3, 6.0);
        EnqueueM(loctestnum, loctesterr, que3, 7.0);
        EnqueueM(loctestnum, loctesterr, que3, 8.0);
        EnqueueM(loctestnum, loctesterr, que3, 9.0);
        Size(loctestnum, loctesterr, que3, true, 9);
        for(unsigned int i=0; i<30; i++) 
            EnqueueC(loctestnum, loctesterr, que, (double)i);
        for(unsigned int i=0; i<30; i++) 
            Dequeue(loctestnum, loctesterr, que, true);

    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Queue<double> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;
} 

template<typename Que>
void queueTestInt(Que& que, unsigned int& testnum, unsigned int& testerr) {
    unsigned int loctestnum{0}, loctesterr{0};
    cout << "Inizio test My Queue<int>; " << endl;

    try
    {
        Empty(loctestnum, loctesterr, que, true);
        Que que2;
        Que que3(que2);
        Que que4(std::move(que2));
        Empty(loctestnum, loctesterr, que2, true);
        Empty(loctestnum, loctesterr, que3, true);
        Empty(loctestnum, loctesterr, que4, true);
        EnqueueM(loctestnum, loctesterr, que3, 1);
        EnqueueM(loctestnum, loctesterr, que3, 2);
        EnqueueM(loctestnum, loctesterr, que3, 3);
        EnqueueC(loctestnum, loctesterr, que, 1);
        EnqueueC(loctestnum, loctesterr, que, 2);
        EnqueueC(loctestnum, loctesterr, que, 3);
        EqualQueue(loctestnum, loctesterr, que, que3, true);
        EnqueueM(loctestnum, loctesterr, que3, 4);
        EnqueueM(loctestnum, loctesterr, que3, 5);
        EnqueueM(loctestnum, loctesterr, que3, 6);
        EnqueueM(loctestnum, loctesterr, que3, 7);
        EnqueueM(loctestnum, loctesterr, que3, 8);
        EnqueueM(loctestnum, loctesterr, que3, 9);
        Size(loctestnum, loctesterr, que3, true, 9);
        for(unsigned int i=0; i<30; i++) 
            EnqueueC(loctestnum, loctesterr, que, (int)i);
        for(unsigned int i=0; i<30; i++) 
            Dequeue(loctestnum, loctesterr, que, true);
        
    }
    catch (...) {
        loctestnum++;
        loctesterr++;
        cout << endl << "../Unmanaged error!" << endl;
    }
    cout << "End of Queue<int> Test! (Error/Test: " << loctesterr << "/" << loctestnum << ")" << endl << endl; 
    testnum += loctestnum;
    testerr += loctesterr;

}

void my_queue_int(unsigned int& testnum, unsigned int& testerr) {
    lasd::QueueVec<int> queuevec;
    cout << endl << "Inzio di My QueueVec<int> test:" << endl;
    queueTestInt(queuevec, testnum, testerr);
    lasd::QueueLst<int> queuelst;
    cout << endl << "Inzio di My QueueLst<int> test:" << endl;
    queueTestInt(queuelst, testnum, testerr);

    cout << endl << "Fine di tutti i My Queue<int> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl;

}

void my_queue_double(unsigned int& testnum, unsigned int& testerr) {
    lasd::QueueVec<double> queuevec;
    cout << endl << "Inzio di My QueueVec<double> test:" << endl;
    queueTestDouble(queuevec, testnum, testerr);
    lasd::QueueLst<double> queuelst;
    cout << endl << "Inzio di My QueueLst<double> test:" << endl;
    queueTestDouble(queuelst, testnum, testerr);

    cout << endl << "Fine di tutti i My Queue<double> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl;

}

void my_queue_string(unsigned int& testnum, unsigned int& testerr) {
    lasd::QueueVec<string> queuevec;
    cout << endl << "Inzio di My QueueVec<string> test:" << endl;
    queueTestString(queuevec, testnum, testerr);
    lasd::QueueLst<string> queuelst;
    cout << endl << "Inzio di My QueueLst<string> test:" << endl;
    queueTestString(queuelst, testnum, testerr);

    cout << endl << "Fine di tutti i My Queue<string> test! (Errrori/Test" << testerr << "/" << testnum <<")" << endl;

}

void my_queue_test(unsigned int& testnum, unsigned int& testerr) {
    my_queue_int(testnum, testerr);
    my_queue_double(testnum, testerr);
    my_queue_string(testnum, testerr);
}