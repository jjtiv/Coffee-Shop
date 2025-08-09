// CMSC 341 - Spring 2023 - Project 3
#include "cqueue.h"
CQueue::CQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure)//Overloaded constructor
{
    /*
    @param prifn_t priFn - desired priority for m_heap (Prio1 or Prio2)
    @param HEAPTYPE heapType - desired heaptype for m_heap (MAX or MIN)
    @param STRUCTURE structure - desired structure for m_heap (SKEW or LEFTIST)
    @return Creates a CQueue object
    */
    m_heap = nullptr;
    m_size = 0;
    m_priorFunc = priFn;    // Function to compute priority
    m_heapType = heapType;    // either a MINHEAP or a MAXHEAP
    m_structure = structure; 
}
CQueue::~CQueue()//Deconstructor
/*
    @return Frees all memory.
*/
{
    clear();
    m_heap = nullptr;
}
void CQueue::clear() {//used by deconstructor to free memory
    /*
        @return - void
    */
    clearHelper(m_heap);//call to helper
    m_size = 0;
}
void CQueue::clearHelper(Node* aNode) {//helper for clear
    /*
        @param Node* aNode - start node to clear from (usually the root)
        @return - void
    */
    if (aNode != nullptr) {//checks if curr node is empty
        clearHelper(aNode->m_left);//calls for left
        clearHelper(aNode->m_right);//calls for right
        delete aNode;//deletes the node
        aNode = nullptr;
    }
    
}
CQueue::CQueue(const CQueue& rhs)//copy constructor
/*
    @param const CQueue& rhs - CQueue object to be copied into a new CQueue object
    @return Creates new CQueue object with same data as rhs
*/
{
    m_structure = rhs.m_structure;//sets all member variables
    m_size = rhs.m_size;
    m_heapType = rhs.m_heapType;
    m_priorFunc = rhs.m_priorFunc;
    if (rhs.m_heap == nullptr) {//checks if old heap is empty
        m_heap = nullptr;
    }
    else {
        m_heap = assignHelper(rhs.m_heap);//call to helper for overloaded assign operator (they the same thing really)
    }
}
CQueue& CQueue::operator=(const CQueue& rhs) {//Overloaded assignment operator
    /*
        @param const CQueue& rhs - CQueue object to be copied into a new CQueue object
        @return Creates new CQueue object with same data as rhs
    */
    if (this != &rhs) {//checks for self assignment
        if (m_heap != nullptr) {//checks if curr heap is empty
            clear();//clears if not
        }
        if (rhs.m_heap == nullptr) {//checks if old heap is empty
            m_heap = nullptr;
            m_structure = rhs.m_structure;//setting member variables
            m_size = rhs.m_size;
            m_heapType = rhs.m_heapType;
            m_priorFunc = rhs.m_priorFunc;
        }
        
        else {
            m_heap = assignHelper(rhs.m_heap);//call to helper
            m_structure = rhs.m_structure;//setting member variables
            m_size = rhs.m_size;
            m_heapType = rhs.m_heapType;
            m_priorFunc = rhs.m_priorFunc;
        }

    }
    return *this;
}
Node* CQueue::assignHelper(Node* aNode) {//assignment and copy helper
    /*
        @param Node* aNode - node to start assigning at
        @return Node* - the new m_heap for the Queue
    */
    if (aNode == nullptr) {//checks if curr node is empty
        return nullptr;
    }
    else {
        Node* temp = new Node(aNode->getOrder());//makes new node with data from old (prevents doubly freeing)
        temp->m_left = assignHelper(aNode->m_left);//call for left
        temp->m_right = assignHelper(aNode->m_right);//call for right child
        return temp;//returns complete tree
    }
}
void CQueue::mergeWithQueue(CQueue& rhs) {//merges two trees together (sometimes a single node)
    /*
        @param CQueue& rhs - Queue with tree to be merged with current m_heap
        @return void
    */
    if (this == &rhs) {//checks to make sure trees are different
        return;
    }
    Node* bNode = nullptr;//declaration
    if (rhs.m_heap != nullptr && rhs.m_heap->m_left != nullptr && rhs.m_heap->m_right != nullptr) {//checks if we're working with a tree or Node


        if (rhs.m_heapType == MAXHEAP) {//checks what type of heap
            if (rhs.m_structure == LEFTIST) {//checks the structure
                bNode = rebuildLeftMax(rhs.m_heap);//rebuild helper for Left Max
            }
            else if (rhs.m_structure == SKEW) {
                bNode = rebuildSkewMax(rhs.m_heap);//rebuild hlper for SKew Max
            }
        }
        else if (rhs.m_heapType == MINHEAP) {
            if (rhs.m_structure == LEFTIST) {
                bNode = rebuildLeftMin(rhs.m_heap);//rebuild helper for Left Min
            }
            else if (rhs.m_structure == SKEW) {
                bNode = rebuildSkewMin(rhs.m_heap);//rebuild hlper for Skew Min
            }
        }
    }
    else {
        bNode = rhs.m_heap;//single node just gets set to bnode
    }
    if (m_structure != rhs.m_structure && m_heapType != rhs.m_heapType && m_priorFunc != rhs.m_priorFunc) {//checks if trees have the same attributes
        throw domain_error("Mismatch Types");//throw for tester file
    }
    


        if (m_heapType == MAXHEAP) {//checks for MAX
            if (m_structure == SKEW) {//CHECKS TYPE
                m_heap = mergeSkewMax(bNode, m_heap);//call to merge Skew Max
                m_size = m_size + rhs.m_size;
            }
            else if (m_structure == LEFTIST) {
                m_heap = mergeLeftMax(bNode, m_heap);//helper call to merge left Max
                m_size = m_size + rhs.m_size;
            }
        }
        else if (m_heapType == MINHEAP) {
            if (m_structure == SKEW) {
                m_heap = mergeSkewMin(bNode, m_heap);//helper call to merge skew min
                m_size = m_size + rhs.m_size;
            }
            else if (m_structure == LEFTIST) {
                m_heap = mergeLeftMin(bNode, m_heap);//helper call to merge left min
                m_size = m_size + rhs.m_size;
            }
        }
    
}
void CQueue::insertOrder(const Order & order) {//inserts a single node to tree
    /*
    @param const Order& order - the order to be added to the tree
    @return void
    */
     CQueue* aQueue = new CQueue(m_priorFunc, m_heapType, m_structure);//creates new cQueue
     Node* newNode = new Node(order);//creates the node
     aQueue->m_heap = newNode;//sets the m_heap to the node
     aQueue->m_size = 1;//sets size
     mergeWithQueue(*aQueue);//merges the single node
     aQueue->m_heap = nullptr;
     delete aQueue;//frees memory
}
int CQueue::numOrders() const{//returns size of tree
    return m_size;
}
prifn_t CQueue::getPriorityFn() const {//returns priority of tree
    return m_priorFunc;
}
Order CQueue::getNextOrder() {//returns the root and deletes it (DeQueue)
    /*
    @return Order that was the old root of tree
    */
    if (m_heap == nullptr) {//checks if empty
        throw out_of_range("EMPTY");//throw for tester
    }
    Node* temp = m_heap;//temp pointer
    Order originalOrder = m_heap->getOrder();//gets the original order
    Node* p1 = m_heap->m_left;//pointer to left
    Node* p2 = m_heap->m_right;//pointer to right
    if (m_heapType == MAXHEAP) {//Checks type and struct to merge the two children
        if (m_structure == SKEW) {
            m_heap = mergeSkewMax(p2, p1);
            m_size--;
        }
        else if (m_structure == LEFTIST) {
            m_heap = mergeLeftMax(p2, p1);
            m_size--;
        }
    }
    else if (m_heapType == MINHEAP) {
        if (m_structure == SKEW) {
            m_heap = mergeSkewMin(p2, p1);
            m_size--;
        }
        else if (m_structure == LEFTIST) {
            m_heap = mergeLeftMin(p2, p1);
            m_size--;
        }
    }
    delete temp;//deletes temp
    return originalOrder;//returns the old root of tree
    
}
void CQueue::setPriorityFn(prifn_t priFn, HEAPTYPE heapType) {//changes the prio of the tree
    /*
    * @param prifn_t priFn - new desired priority
    * @param HEAPTYPE heapType - new desired HEAPTYPE (Max or Min)
    * @return void;
    */
    if (m_priorFunc == priFn && m_heapType == heapType) {//checks if the tree already fits criteria
        return;
    }
    CQueue* temp = new CQueue(priFn, heapType, m_structure);//new temp structure

    while (m_heap != nullptr) {//loop while heap isnt empty
        Order currOrder = getNextOrder();//gets the old root order
        temp->insertOrder(currOrder);//puts it in the new tree (will automatically place correctly)
    }

    m_heap = temp->m_heap;//updating member variables
    m_size = temp->m_size;
    m_heapType = heapType;
    m_priorFunc = priFn;
    temp->m_heap = nullptr;
    delete temp;//no memory leaks for me :)
}
void CQueue::setStructure(STRUCTURE structure){//changes the structure of the tree and rebuilds it
    /*
    * @param STRUCTURE structure - new desired structure
    * @return void
    */
    m_structure = structure;//sets member variable
    if (m_heapType == MAXHEAP) {//checks what kind of tree we have
        if (m_structure == SKEW) {
            m_heap = rebuildSkewMax(m_heap);//helper calls accordingly
        }
        else if (m_structure == LEFTIST) {
            m_heap = rebuildLeftMax(m_heap);
        }
    }
    else if (m_heapType == MINHEAP) {
        if (m_structure == SKEW){
            m_heap = rebuildSkewMin(m_heap);
        }
        else if (m_structure == LEFTIST) {
            m_heap = rebuildLeftMin(m_heap);
        }
    }
}
STRUCTURE CQueue::getStructure() const {//returns the structure
    return m_structure;
}
HEAPTYPE CQueue::getHeapType() const {//returns the heap type
    return m_heapType;
}
void CQueue::printOrdersQueue() const {//Prints out all the orders in the tree
    printOrdersQueueHelper(m_heap);//helper call
}
void CQueue::printOrdersQueueHelper(Node* aNode) const{//helper for print orders
    /*
    * @param Node* aNode - place to start printing orders
    * @return nothing (prints to console)
    */
    if (aNode != nullptr) {//checks if curr node is empty
        cout << "[" << m_priorFunc(aNode->getOrder()) << "] " << aNode->getOrder() << endl;//prints info
        cout << endl;
        printOrdersQueueHelper(aNode->m_left);//calls left child
        printOrdersQueueHelper(aNode->m_right);//calls right child
    }
    
}
void CQueue::dump() const {
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
    dump(m_heap);
  }
  cout << endl;
}
void CQueue::dump(Node *pos) const {
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(pos->m_order) << ":" << pos->m_order.getOrderID();
    else
        cout << m_priorFunc(pos->m_order) << ":" << pos->m_order.getOrderID() << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}
ostream& operator<<(ostream& sout, const Order& order) {
  sout << "Order ID: " << order.getOrderID() 
        << ", customer ID: " << order.getCustomerID()
        << ", # of points: " << order.getPoints()
        << ", membership tier: " << order.getTierString()
        << ", item ordered: " << order.getItemString()
        << ", quantity: " << order.getCountString();
  return sout;
}
ostream& operator<<(ostream& sout, const Node& node) {
  sout << node.getOrder();
  return sout;
}
Node* CQueue::mergeSkewMax(Node* p2, Node* p1) {//Merges two skew max heaps
    /*
    * @param Node* p2 - newly added Heap to be merged with old heap
    * @param Node* p1 - old heap to be merged with newly added heap
    * @return Node* - new heap of combined p2 and p1
    */
    if (p1 == nullptr) {//checks if empty
        return p2;
    }
    else if (p2 == nullptr) {//checks if empty
        return p1;
    }
    if (m_priorFunc(p1->getOrder()) < m_priorFunc(p2->getOrder())) {//checks if the prio is correct
        swap(p1, p2);//swaps if not
    }
    swap(p1->m_left, p1->m_right);//skew swap
    p1->m_left = mergeSkewMax(p2, p1->m_left);//merge on the left child of original heap

    return p1;

}
Node* CQueue::mergeSkewMin(Node* p2, Node* p1) {//merges two skew min heaps
    /*
    * @param Node* p2 - newly added Heap to be merged with old heap
    * @param Node* p1 - old heap to be merged with newly added heap
    * @return Node* - new heap of combined p2 and p1
    */
    if (p1 == nullptr) {//checks if empty
        return p2;
    }
    else if (p2 == nullptr) {//checks if empty
        return p1;
    }
    if (m_priorFunc(p1->getOrder()) > m_priorFunc(p2->getOrder())) {//checks the prio is correct
        swap(p1, p2);//swaps if not
    }
    swap(p1->m_left, p1->m_right);//skew swap
    p1->m_left = mergeSkewMin(p2, p1->m_left);//call to left child to merge
    
    return p1;
    
}
Node* CQueue::mergeLeftMax(Node* p2, Node* p1) {//merges two leftist max heaps
    /*
    * @param Node* p2 - newly added Heap to be merged with old heap
    * @param Node* p1 - old heap to be merged with newly added heap
    * @return Node* - new heap of combined p2 and p1
    */
    if (p1 == nullptr) {//checks if empty
        return p2;
    }
    else if (p2 == nullptr) {//checks if empty
        return p1;
    }
    if (m_priorFunc(p1->getOrder()) < m_priorFunc(p2->getOrder())) {//checks the prio of the nodes
        swap(p1, p2);//swaps if need be
    }
    p1->m_right = mergeLeftMax(p1->m_right, p2);//merges with right child
    if (NPLHandler(p1->m_left) < NPLHandler(p1->m_right)) {//CHecks the NPL of nodes
        swap(p1->m_left, p1->m_right);//swaps if incorrect
    }
    NPLUpdate(p1);//updates the NPLs

    return p1;
}
Node* CQueue::mergeLeftMin(Node* p2, Node* p1) {//merges two leftist min heaps
    /*
    * @param Node* p2 - newly added Heap to be merged with old heap
    * @param Node* p1 - old heap to be merged with newly added heap
    * @return Node* - new heap of combined p2 and p1
    */
    if (p1 == nullptr) {//checks if empty
        return p2;
    }
    else if (p2 == nullptr) {//checks if empty
        return p1;
    }
    if (m_priorFunc(p1->getOrder()) > m_priorFunc(p2->getOrder())) {//checks prio
        swap(p1, p2);//swaps
    }
    p1->m_right = mergeLeftMin(p1->m_right, p2);//merges with right child
    if (NPLHandler(p1->m_left) < NPLHandler(p1->m_right)) {//checks NPL
        swap(p1->m_left, p1->m_right);//swaps
    }
    NPLUpdate(p1);//updates NPL

    return p1;
}
int CQueue::NPLHandler(Node* aNode) {//returns the NPL
    if (aNode != nullptr) {//checks for nullptr
        return aNode->getNPL();//returns NPL of node
    }
    else {
        return -1;//returns -1 if NPL is nullptr
    }
}
void CQueue::NPLUpdate(Node* aNode) {//updates the nPL of nodes
    if (aNode == nullptr) {//checks if nullptr
        return;
    }
    if (aNode->m_left == nullptr || aNode->m_right == nullptr) {//checks if either side is nullptr
        aNode->setNPL(0);
    }
    else {
        if (aNode->m_left->getNPL() <= aNode->m_right->getNPL()) {//checks which child is smaller
            aNode->setNPL(aNode->m_left->getNPL() + 1);//updates
        }
        else {
            aNode->setNPL(aNode->m_right->getNPL() + 1);
        }
    }
}
Node* CQueue::rebuildSkewMin(Node* aNode, Node* bNode) {//rebuilds skew min heap
    if (aNode != nullptr) {//checks if empty
        Node* newNode = new Node(aNode->getOrder());//creates new node
        bNode = mergeSkewMin(newNode, bNode);//merges and sets bNode to it
        rebuildSkewMin(aNode, bNode);//recursive call
        //rebuildSkewMin(aNode->m_right, bNode);//recursive call
    }
    return bNode;//returns bNode
}

Node* CQueue::rebuildSkewMax(Node* aNode, Node* bNode) {//rebuilds skew max heap
    if (aNode != nullptr) {//checks if empty
        Node* newNode = new Node(aNode->getOrder());//creates new node
        bNode = mergeSkewMax(newNode, bNode);//merges and sets bNode
        rebuildSkewMax(aNode->m_left, bNode);//call to children
        rebuildSkewMax(aNode->m_right, bNode);
        delete aNode;
    }
    return bNode;
}

Node* CQueue::rebuildLeftMin(Node* aNode, Node* bNode) {//rebuilds leftist min heap
    if (aNode != nullptr) {//checks if empty
        Node* newNode = new Node(aNode->getOrder());//new node
        bNode = mergeLeftMin(newNode, bNode);//merges to bNode
        rebuildLeftMin(aNode->m_left, bNode);//calls to children
        rebuildLeftMin(aNode->m_right, bNode);
    }
    return bNode;
}

Node* CQueue::rebuildLeftMax(Node* aNode, Node* bNode) {//rebuilds leftist max heap
    if (aNode != nullptr) {//checks if empty
        Node* newNode = new Node(aNode->getOrder());//new node
        bNode = mergeLeftMax(newNode, bNode);//sets bNode
        rebuildLeftMax(aNode->m_left, bNode);//recursion
        rebuildLeftMax(aNode->m_right, bNode);
    }
    return bNode;
}
