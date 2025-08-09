#include "cqueue.h"
#include <iostream>
#include <random>
using namespace std;
int priorityFn1(const Order& order);// works with a MAXHEAP
int priorityFn2(const Order& order);// works with a MINHEAP
enum RANDOM { UNIFORMINT, UNIFORMREAL, NORMAL };

class Tester {
    friend class CQueue;
    friend class Node;
    friend class Order;
public:
    bool testInsertMinHeap(CQueue& aQueue);
    bool testInsertMinHeapHelper(CQueue& aQueue, Node* aNode);
    bool testInsertMaxHeap(CQueue& aQueue);
    bool testInsertMaxHeapHelper(CQueue& aQueue, Node* aNode);
    bool testRemoveMinHeap(CQueue& aQueue);
    bool testRemoveMinHeapHelper(CQueue& aQueue, Node* aNode);
    bool testRemoveMaxHeap(CQueue& aQueue);
    bool testRemoveMaxHeapHelper(CQueue& aQueue, Node* aNode);
    bool testLeftistNPL(CQueue& aQueue);
    bool testLeftistNPLHelper(CQueue& aQueue, Node* aNode);
    bool testSetPrior(CQueue& aQueue);
    bool testSetPriorHelper(CQueue& aQueue, Node* aNode);
    bool testMerge(CQueue& aQueue, CQueue& bQueue);
    bool testCopyConstructor(CQueue& aQueue);
    bool testAssignmentOperator(CQueue& aQueue, CQueue& bQueue);
    bool testDequeue(CQueue& aQueue);
    bool testMergeDomainError(CQueue& aQueue, CQueue& bQueue);

private:
};


bool Tester::testInsertMinHeap(CQueue& aQueue) {//Tests to make sure Min Heaps priorities are correct. Used frequently.
    bool result = true;
    result = testInsertMinHeapHelper(aQueue, aQueue.m_heap);//iterates over the whole tree
    return result;
}
bool Tester::testInsertMinHeapHelper(CQueue& aQueue, Node* aNode) {//Helper for testInsertMinheap
    bool result = true;
    if (aNode != nullptr) {//Checks if curr node is null, proceeds if not
        if (aNode->m_left != nullptr) {//checks if the left is null
            result = result && (aQueue.m_priorFunc(aNode->getOrder()) <= aQueue.m_priorFunc(aNode->m_left->getOrder()));//checks if parent has lower or equal prio
            result = result && testInsertMinHeapHelper(aQueue, aNode->m_left);//recusive for child
        }
        if (aNode->m_right != nullptr) {//checks if right child is nullptr
            result = result && (aQueue.m_priorFunc(aNode->getOrder()) <= aQueue.m_priorFunc(aNode->m_right->getOrder()));//checks the same prio as before
            result = result && testInsertMinHeapHelper(aQueue, aNode->m_right);//recursive for child
        }
    }
    return result;
}

bool Tester::testInsertMaxHeap(CQueue& aQueue) {//Exactly like minHeap, just for a MaxHeap
    bool result = true;
    result = testInsertMaxHeapHelper(aQueue, aQueue.m_heap);//Helper call

    return result;
}
bool Tester::testInsertMaxHeapHelper(CQueue& aQueue, Node* aNode) {//Helper for maxHeap
    bool result = true;
    if (aNode != nullptr) {//Checks if curr node is empty
        if (aNode->m_left != nullptr) {//checks if left child is empty
            result = result && (aQueue.m_priorFunc(aNode->getOrder()) >= aQueue.m_priorFunc(aNode->m_left->getOrder()));//checks prio of parent and left
        }
        if (aNode->m_right != nullptr) {//checks if right is empty
            result = result && (aQueue.m_priorFunc(aNode->getOrder()) >= aQueue.m_priorFunc(aNode->m_right->getOrder()));//checks prio of parent and right
        }
        result = result && testInsertMaxHeapHelper(aQueue, aNode->m_left);//Recursive call for left
        result = result && testInsertMaxHeapHelper(aQueue, aNode->m_right);//recursive call for right
    }
    return result;
}

bool Tester::testRemoveMinHeap(CQueue& aQueue) {//Tests if getNextOrder is working correctly for minHeap
    bool result = true;
    result = result && testRemoveMinHeapHelper(aQueue, aQueue.m_heap);//Helper call

    return result;
}
bool Tester::testRemoveMinHeapHelper(CQueue& aQueue, Node* aNode) {//Helper for testRemoveMinHeap
    bool result = true;
    while (aQueue.m_heap != nullptr) {//while loop that keeps going while m_heap isn't nullptr
        int originalID = aQueue.getNextOrder().getOrderID();//gets the ID the node that was just removed
        int newID = 0;//declare of variable for new ID
        if (aQueue.m_heap == nullptr) {//checks if the heap is empty
            newID = 0;
        }
        else {
            newID = aQueue.m_heap->getOrder().getOrderID();//grabs the ID of the m_heap after the call
            result = result && (originalID != newID);//checks if the IDs are different
            //these if statements might not be needed
            if (aQueue.m_heap->m_left != nullptr) {//chekcs if left is nullptr
                result = result && testInsertMinHeap(aQueue);//checks if heap properties are held
            }
            if (aQueue.m_heap->m_right != nullptr) {//checks if right is empty
                result = result && testInsertMinHeap(aQueue);//checks if heap properties are held
            }
        }
    }

    
    return result;
}

bool Tester::testRemoveMaxHeap(CQueue& aQueue) {//Just like removeMinHeap
    bool result = true;
    result = result && testRemoveMaxHeapHelper(aQueue, aQueue.m_heap);//Helper call

    return result;
}
bool Tester::testRemoveMaxHeapHelper(CQueue& aQueue, Node* aNode) {//Literally the same as removeMinHeap except for checking heap property calls
    bool result = true;//Refer to comments for testRemoveMinHeap
    while (aQueue.m_heap != nullptr) {
        int originalID = aQueue.getNextOrder().getOrderID();
        int newID = 0;
        if (aQueue.m_heap == nullptr) {
            newID = 0;
        }
        else {
            newID = aQueue.m_heap->getOrder().getOrderID();
            result = result && (originalID != newID);
            if (aQueue.m_heap->m_left != nullptr) {
                result = result && testInsertMaxHeap(aQueue);//Checks max properties instead of min
            }
            if (aQueue.m_heap->m_right != nullptr) {
                result = result && testInsertMaxHeap(aQueue);
            }
        }
    }


    return result;
}

bool Tester::testLeftistNPL(CQueue& aQueue) {//tests if Leftist Heap properties are upheld
    bool result = true;
    result = result && testLeftistNPLHelper(aQueue, aQueue.m_heap);//helper call
    return result;
}
bool Tester::testLeftistNPLHelper(CQueue& aQueue, Node* aNode) {//Helper for testLeftistNPL
    bool result = true;
    if (aNode != nullptr) {//checks if the node is empty
        if (aNode->m_left != nullptr && aNode->m_right != nullptr) {//checks if the children are both populated
            if (aNode->m_left->getNPL() <= aNode->m_right->getNPL()) {//determines which child is less
                result = result && (aNode->getNPL() - 1 == aNode->m_left->getNPL());//checks if parent is +1 NPL higher
            }
            else {
                result = result && (aNode->getNPL() - 1 == aNode->m_right->getNPL());
            }
        }
        else if (aNode->m_left != nullptr && aNode->m_right == nullptr) {//checks if right is empty and left isnt
            result = result && (aNode->getNPL() == 0);//checks if parent is 0 since it has a null
        }
        else if(aNode->m_left == nullptr && aNode->m_right != nullptr) {//checks if left is empty
            result = result && (aNode->getNPL() == 0);//checks if the parent has NPL 0
        }
        result = result && testLeftistNPLHelper(aQueue, aNode->m_left);//recursive call on left
        result = result && testLeftistNPLHelper(aQueue, aNode->m_right);//recursive call on right
    }
    return result;
}

bool Tester::testSetPrior(CQueue& aQueue) {//tests setPriority function
    bool result = true;
    result = result && testSetPriorHelper(aQueue, aQueue.m_heap);//helper call
    return result;
}
bool Tester::testSetPriorHelper(CQueue& aQueue, Node* aNode) {//helper function for testSetPriority
    bool result = true;
    if (aQueue.m_heapType == MINHEAP) {//checks what heap type is being worked with
        result = result && testInsertMinHeap(aQueue);//checks if old heap is correct
        aQueue.setPriorityFn(priorityFn1, MAXHEAP);//changes prio
        result = result && testInsertMaxHeap(aQueue);//checks if new heap is correct
    }
    else {
        result = result && testInsertMaxHeap(aQueue);//same as before but if its a MAXHEAP to MINHEAP
        aQueue.setPriorityFn(priorityFn2, MINHEAP);
        result = result && testInsertMinHeap(aQueue);
    }

    return result;
}

bool Tester::testMerge(CQueue& aQueue, CQueue& bQueue) {//tests the merge function (MADE ME WANT TO CRY)
    int totalSize = aQueue.m_size + bQueue.m_size;//gets what the size together should be
    bool result = true;
    aQueue.mergeWithQueue(bQueue);//calls the merge function
    result = result && (aQueue.m_size == totalSize);//checks if the size updated correctly
    return result;

}

bool Tester::testAssignmentOperator(CQueue& aQueue, CQueue& bQueue) {//tests the overloaded assignment operator
    bool result = true;
    aQueue = bQueue;//calls the overloaded assign
    result = result && ( & aQueue != &bQueue);//checks if memory locations are different
    result = result && testInsertMinHeap(aQueue);//checks if the heap is maintained
    return result;
}

bool Tester::testCopyConstructor(CQueue& aQueue) {//Tests the copy constructor
    bool result = true;
    CQueue newQueue(aQueue);//calls the copy
    result = result && (&aQueue != &newQueue);//checks if memory locations are different
    result = result && testInsertMinHeap(aQueue);//checks if heap is upheld
    return result;
}

bool Tester::testDequeue(CQueue& aQueue) {//tests getNextOrder on empty Queues
    bool result = true;
    try {
        aQueue.getNextOrder();//call
        result = false;//sets to false after calling
    }
    catch(std::out_of_range &error) {//if out_of_range error is caught
        result = true;//sets result to true (It worked!)
    }
    return result;
}

bool Tester::testMergeDomainError(CQueue& aQueue, CQueue& bQueue) {//Tests merge on two heaps with different properties
    bool result = true;
    try {
        aQueue.mergeWithQueue(bQueue);//call
        result = false;//sets false
    }
    catch (std::domain_error &error) {//checks if domain_error is caught
        result = true;//sets to true
    }
    return result;
}



class Random {
public:
    Random(int min, int max, RANDOM type = UNIFORMINT, int mean = 50, int stdev = 20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL) {
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean, stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min, max);
        }
        else { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min, (double)max);
        }
    }
    void setSeed(int seedNum) {
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    int getRandNum() {
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if (m_type == NORMAL) {
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while (result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT) {
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum() {
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result * 100.0) / 100.0;
        return result;
    }

private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};


int main() {
    Tester tester;
    Random orderIdGen(MINORDERID, MAXORDERID);
    Random customerIdGen(MINCUSTID, MAXCUSTID);
    customerIdGen.setSeed(0);
    Random membershipGen(0, 5); // there are six tiers
    Random pointsGen(MINPOINTS, MAXPOINTS);
    Random itemGen(0, 5); // there are six items
    Random countGen(0, 3); // there are three possible quantity values

    {//Testing insertMinHeap
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when inserting into a Min Leftist Heap: Expected 1:" << endl;
        cout << tester.testInsertMinHeap(aQueue) << endl;

        CQueue bQueue(priorityFn2, MINHEAP, SKEW);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when inserting into a Min Skew Heap: Expected 1:" << endl;
        cout << tester.testInsertMinHeap(bQueue) << endl;
    }

    {//Testing insertMaxHeap
        CQueue aQueue(priorityFn1, MAXHEAP, LEFTIST);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        
        cout << "Testing that heap properties are maintained when inserting into a Max Leftist Heap: Expected 1:" << endl;
        cout << tester.testInsertMaxHeap(aQueue) << endl;

        CQueue bQueue(priorityFn1, MAXHEAP, SKEW);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when inserting into a Max Skew Heap: Expected 1:" << endl;
        cout << tester.testInsertMaxHeap(bQueue) << endl;
    }

    {//Tesing removeMinHeap
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when removing from a Min Leftist Heap: Expected 1:" << endl;
        cout << tester.testRemoveMinHeap(aQueue) << endl;

        CQueue bQueue(priorityFn2, MINHEAP, SKEW);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when removing from a Min Skew Heap: Expected 1:" << endl;
        cout << tester.testRemoveMinHeap(bQueue) << endl;
    }

    {//Tesing removeMaxHeap
        CQueue aQueue(priorityFn1, MAXHEAP, LEFTIST);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when removing from a Max Leftist Heap: Expected 1:" << endl;
        cout << tester.testRemoveMaxHeap(aQueue) << endl;

        CQueue bQueue(priorityFn1, MAXHEAP, SKEW);
        for (int i = 0; i < 300; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when removing from a Max Skew Heap: Expected 1:" << endl;
        cout << tester.testRemoveMaxHeap(bQueue) << endl;
    }

    {//Tesing LeftistNPL
        CQueue aQueue(priorityFn1, MAXHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when creating a Max Leftist Heap: Expected 1:" << endl;
        cout << tester.testLeftistNPL(aQueue) << endl;

        CQueue bQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when creating a Min Leftist Heap: Expected 1:" << endl;
        cout << tester.testLeftistNPL(bQueue) << endl;
    }

    {//Tesing SetPrior
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when changing from a Min to Max Leftist Heap: Expected 1:" << endl;
        cout << tester.testSetPrior(aQueue) << endl;

        CQueue bQueue(priorityFn1, MAXHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that heap properties are maintained when changing from a Min to Max Leftist Heap: Expected 1:" << endl;
        cout << tester.testSetPrior(bQueue) << endl;
    }

    {//Testing merge
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }

        CQueue bQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            bQueue.insertOrder(anOrder);
        }
        cout << "Testing that merge Queues works with two Min Leftist Heaps: Expected 1:" << endl;
        cout << tester.testMerge(aQueue, bQueue) << endl;
    }

    {//Testing overloaded assignment operator
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
            for (int i = 0; i < 10; i++) {
                Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                    static_cast<COUNT>(countGen.getRandNum()),
                    static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                    pointsGen.getRandNum(),
                    customerIdGen.getRandNum(),
                    orderIdGen.getRandNum());
                aQueue.insertOrder(anOrder);
            }

            CQueue bQueue(priorityFn2, MINHEAP, LEFTIST);
            for (int i = 0; i < 10; i++) {
                Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                    static_cast<COUNT>(countGen.getRandNum()),
                    static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                    pointsGen.getRandNum(),
                    customerIdGen.getRandNum(),
                    orderIdGen.getRandNum());
                bQueue.insertOrder(anOrder);
            }
            cout << "Testing that the overloaded Assignment Operator is working. Expected 1:" << endl;
            cout << tester.testAssignmentOperator(aQueue, bQueue) << endl;

            CQueue cQueue(priorityFn2, MINHEAP, LEFTIST);

            CQueue dQueue(priorityFn2, MINHEAP, LEFTIST);
            cout << "Testing that the overloaded Assignment Operator is working (EDGE). Expected 1:" << endl;
            cout << tester.testAssignmentOperator(cQueue, dQueue) << endl;
    }

    {//Testing Copy Constructor
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        for (int i = 0; i < 10; i++) {
            Order anOrder(static_cast<ITEM>(itemGen.getRandNum()),
                static_cast<COUNT>(countGen.getRandNum()),
                static_cast<MEMBERSHIP>(membershipGen.getRandNum()),
                pointsGen.getRandNum(),
                customerIdGen.getRandNum(),
                orderIdGen.getRandNum());
            aQueue.insertOrder(anOrder);
        }
        cout << "Testing the copy constructor. Expected 1." << endl;
        cout << tester.testCopyConstructor(aQueue) << endl;

        CQueue bQueue(priorityFn2, MINHEAP, LEFTIST);
        cout << "Testing the copy constructor. EDGE. Expected 1." << endl;
        cout << tester.testCopyConstructor(aQueue) << endl;
    }

    {//Testing DeQueue
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        cout << "Testing DEQUEUE, Expecting 1:" << endl;
        cout << tester.testDequeue(aQueue) << endl;

    }

    {//Testing Merge Error
        CQueue aQueue(priorityFn2, MINHEAP, LEFTIST);
        CQueue bQueue(priorityFn1, MAXHEAP, SKEW);
        cout << "Testing Merge Error, Expecting 1:" << endl;
        cout << tester.testMergeDomainError(aQueue, bQueue) << endl;

    }
    return 0;
}

int priorityFn1(const Order& order) {
    //this function works with a MAXHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [0-5003]
    //the highest priority would be 3+5000 = 5003
    //the lowest priority would be 0+0 = 0
    //the larger value means the higher priority
    int priority = static_cast<int>(order.getCount()) + order.getPoints();
    return priority;
}

int priorityFn2(const Order& order) {
    //this funcction works with a MINHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [0-10]
    //the highest priority would be 0+0 = 0
    //the lowest priority would be 5+5 =10
    //the smaller value means the higher priority
    int priority = static_cast<int>(order.getItem()) + static_cast<int>(order.getMemebership());
    return priority;
}
