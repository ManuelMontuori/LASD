
namespace lasd {

/* ************************************************************************** */
// ... Node 
// ... operators
    // elemento uguale e stessa struttura dei figli (o non hanno figlio sx o lo hanno entrambi uguale, 
    // e o non hanno figlio dx o lo hanno entrambi uguale )
    template<typename Data>
    bool BinaryTree<Data>::Node::operator==(const Node& n) const noexcept {
        return Element() == n.Element() &&
            ((!HasLeftChild() && !n.HasLeftChild()) || (HasLeftChild() && n.HasLeftChild() && LeftChild() == n.LeftChild())) &&
            ((!HasRightChild() && !n.HasRightChild()) || (HasRightChild() && n.HasRightChild() && RightChild() == n.RightChild()));
    }

    template<typename Data>
    inline bool BinaryTree<Data>::Node::operator!=(const Node& n) const noexcept {
        return !(*this == n);
    }

    template<typename Data>
    inline bool BinaryTree<Data>::Node::IsLeaf() const noexcept {
        return !(HasLeftChild() || HasRightChild());
    }

/* ************************************************************************** */
// ... Binary Tree
// ... operators
    template<typename Data>
    bool BinaryTree<Data>::operator==(const BinaryTree& tree) const noexcept {
        if(this->Size() != tree.Size() )
            return false; 
        if(this->Size() != 0)
            return (this->Root() == tree.Root()); // utilizzo l'operatore ricorsivo == dalla radice degli alberi
        return true; // entrambi alberi vuoti
    }
    
    template<typename Data>
    inline bool BinaryTree<Data>::operator!=(const BinaryTree& tree) const noexcept {
        return !(*this == tree);
    }

    
// ... traverse function
    template<typename Data>
    inline void BinaryTree<Data>::Traverse(TraverseFun fun) const {
        PreOrderTraverse(fun);
    }    

    template<typename Data>
    void BinaryTree<Data>::PreOrderTraverse(TraverseFun fun) const {
        if(!Empty())
            PreOrderTraverse(fun, Root());
    }

    template<typename Data>
    void BinaryTree<Data>::PreOrderTraverse(TraverseFun fun, const Node& root) const {
        fun(root.Element());
        if(root.HasLeftChild())
            PreOrderTraverse(fun, root.LeftChild());
        if(root.HasRightChild())
            PreOrderTraverse(fun, root.RightChild());
    }

    template<typename Data>
    void BinaryTree<Data>::PostOrderTraverse(TraverseFun fun) const {
        if(!Empty())
            PostOrderTraverse(fun, Root());
    }
    
    template<typename Data>
    void BinaryTree<Data>::PostOrderTraverse(TraverseFun fun, const Node& root) const {
        if(root.HasLeftChild())
            PostOrderTraverse(fun, root.LeftChild());
        if(root.HasRightChild())
            PostOrderTraverse(fun, root.RightChild());
        fun(root.Element());
    }

    template<typename Data>
    void BinaryTree<Data>::InOrderTraverse(TraverseFun fun) const {
        if(!Empty())
            InOrderTraverse(fun, Root());
    }

    template<typename Data>
    void BinaryTree<Data>::InOrderTraverse(TraverseFun fun, const Node& root) const {
        if(root.HasLeftChild())
            InOrderTraverse(fun, root.LeftChild());
        fun(root.Element());
        if(root.HasRightChild()) 
            InOrderTraverse(fun, root.RightChild());
    }

    template<typename Data>
    void BinaryTree<Data>::BreadthTraverse(TraverseFun fun) const {
        const Node& root = Root();
        QueueLst<const Node*> queue;
        queue.Enqueue(&root);

        while (!queue.Empty()) {
            const Node* current = queue.Head();
            queue.Dequeue();

            fun(current->Element());

            if (current->HasLeftChild()) {
                queue.Enqueue(&current->LeftChild());
            }
            if (current->HasRightChild()) {
                queue.Enqueue(&current->RightChild());
            }
        }
    }

/* ************************************************************************** */
// ... mutable binary tree
// ... operators
template<typename Data>
inline void MutableBinaryTree<Data>::Map(MapFun fun) {
    PreOrderMap(fun);
}

template<typename Data>
void MutableBinaryTree<Data>::PreOrderMap(MapFun fun) {
    if(!Empty())
        PreOrderMap(fun, Root());
}

template<typename Data>
void MutableBinaryTree<Data>::PreOrderMap(MapFun fun, MutableNode& root) {
    fun(root.Element());
    if(root.HasLeftChild()) 
        PreOrderMap(fun, root.LeftChild());
    if(root.HasRightChild())
        PreOrderMap(fun, root.RightChild());
}

template<typename Data>
void MutableBinaryTree<Data>::PostOrderMap(MapFun fun) {
    if(!Empty())
        PostOrderMap(fun, Root());
}

template<typename Data>
void MutableBinaryTree<Data>::PostOrderMap(MapFun fun, MutableNode& root) {
    if(root.HasLeftChild()) 
        PreOrderMap(fun, root.LeftChild());
    if(root.HasRightChild())
        PreOrderMap(fun, root.RightChild());
    fun(root.Element());
}

template<typename Data>
void MutableBinaryTree<Data>::InOrderMap(MapFun fun) {
    if(!Empty())
        InOrderMap(fun, Root());
}

template<typename Data>
void MutableBinaryTree<Data>::InOrderMap(MapFun fun, MutableNode& root) {
    if(root.HasLeftChild()) 
        PreOrderMap(fun, root.LeftChild());
    fun(root.Element());
    if(root.HasRightChild())
        PreOrderMap(fun, root.RightChild());
}

template<typename Data>
void MutableBinaryTree<Data>::BreadthMap(MapFun fun) {
    MutableNode& root = Root();
    QueueLst<MutableNode*> queue;
    queue.Enqueue(&root);

    while (!queue.Empty()) {
        MutableNode* current = queue.Head();
        queue.Dequeue();

        fun(current->Element());

        if (current->HasLeftChild()) {
            queue.Enqueue(&current->LeftChild());
            }
        if (current->HasRightChild()) {
            queue.Enqueue(&current->RightChild());
        }
    }
}




/* ************************************************************************** */
// ... BTBreathOrder
// ... constructors

template<typename Data>
BTBreadthIterator<Data>::BTBreadthIterator(const BinaryTree<Data>& tree) {
    if(tree.Empty())
        node=nullptr;
    else {
        node=&tree.Root();
        que.Enqueue(node);
    }
}

template<typename Data>
BTBreadthIterator<Data>::BTBreadthIterator(const BTBreadthIterator& itr) {
    node=itr.node;
    que=itr.que;
}

template<typename Data> 
BTBreadthIterator<Data>::BTBreadthIterator(BTBreadthIterator&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(que, itr.que);
}

// ... copy e move assignment 

template<typename Data>
BTBreadthIterator<Data>& BTBreadthIterator<Data>::operator=(const BTBreadthIterator& itr) {
    node=itr.node;
    que=itr.que;
    return *this;
}

template<typename Data>
BTBreadthIterator<Data>& BTBreadthIterator<Data>::operator=(BTBreadthIterator&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(que, itr.que);
    return *this;
}

// Operator ==
template<typename Data>
bool BTBreadthIterator<Data>::operator==(const BTBreadthIterator<Data>& itr) const noexcept {
	return (node == itr.node && que == itr.que); 
}

// Operator !=
template<typename Data>
bool BTBreadthIterator<Data>::operator!=(const BTBreadthIterator<Data>& itr) const noexcept {		
    return !(*this == itr);
}

// operator*
template<typename Data>
const Data& BTBreadthIterator<Data>::operator*() const {
    if(!Terminated())
        return que.Head()->Element();
    else
        throw std::out_of_range("Accesso ad iteratore vuoto!");
}

// Terminated()
template<typename Data>
inline bool BTBreadthIterator<Data>::Terminated() const noexcept {
    return que.Empty();
}

// operator++
template<typename Data>
BTBreadthIterator<Data>& BTBreadthIterator<Data>::operator++() {
    if(Terminated()) throw std::out_of_range("Iteratore terminato.");
    const typename BinaryTree<Data>::Node& t {*(que.HeadNDequeue())};
    if(t.HasLeftChild()) que.Enqueue(&(t.LeftChild()));
    if(t.HasRightChild()) que.Enqueue(&(t.RightChild()));
    return *this; 
}

// Reset()  
template<typename Data>
inline void BTBreadthIterator<Data>::Reset() noexcept {
    que.Clear();
    if(node)
        que.Enqueue(node);
}

/* ************************************************************************** */
// ... BreadthMutableIterator

// constructor
template<typename Data>
BTBreadthMutableIterator<Data>::BTBreadthMutableIterator(const MutableBinaryTree<Data>& m_tree) : BTBreadthIterator<Data>::BTBreadthIterator(m_tree) {}

// copy constructor
template<typename Data>
BTBreadthMutableIterator<Data>::BTBreadthMutableIterator(const BTBreadthMutableIterator& m_itr) : BTBreadthIterator<Data>::BTBreadthIterator(m_itr) {}

// move constructor
template<typename Data> // vedi se serve lo swap
BTBreadthMutableIterator<Data>::BTBreadthMutableIterator(BTBreadthMutableIterator&& m_itr) noexcept : BTBreadthIterator<Data>::BTBreadthIterator(std::move(m_itr)) {}

// copy assignment 
template<typename Data>
BTBreadthMutableIterator<Data>& BTBreadthMutableIterator<Data>::operator=(const BTBreadthMutableIterator& m_itr) {
    BTBreadthIterator<Data>::operator=(m_itr);
    return *this;
}

// move assignment
template<typename Data>
BTBreadthMutableIterator<Data>& BTBreadthMutableIterator<Data>::operator=(BTBreadthMutableIterator&& m_itr) noexcept {
    BTBreadthIterator<Data>::operator=(std::move(m_itr));
    return *this;
}

// Operator ==
template<typename Data>
bool BTBreadthMutableIterator<Data>::operator==(const BTBreadthMutableIterator<Data>& m_itr) const noexcept {
	return BTBreadthIterator<Data>::operator==(m_itr); 
}

// Operator !=
template<typename Data>
bool BTBreadthMutableIterator<Data>::operator!=(const BTBreadthMutableIterator<Data>& m_itr) const noexcept {		
    return !(*this == m_itr);
}

// operator*
template<typename Data>
Data& BTBreadthMutableIterator<Data>::operator*() {
    return const_cast<Data&>(BTBreadthIterator<Data>::operator*());
}



/* ************************************************************************** */
// ... BTPreOrderIterator
// ... constructors

template<typename Data>
BTPreOrderIterator<Data>::BTPreOrderIterator(const BinaryTree<Data> & tree) {
    node=&tree.Root();
    if (node != nullptr) {
        stk.Push(node);
    }
}

// copy constructor
template<typename Data>
BTPreOrderIterator<Data>::BTPreOrderIterator(const BTPreOrderIterator<Data>& itr) {
    node=itr.node;
    stk=itr.stk;
}

// move constructor
template<typename Data> 
BTPreOrderIterator<Data>::BTPreOrderIterator(BTPreOrderIterator<Data>&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
}

// Copy Assignment
template<typename Data>
BTPreOrderIterator<Data>& BTPreOrderIterator<Data>::operator=(const BTPreOrderIterator& itr) {
    node=itr.node;
    stk=itr.stk;
    return *this;
}

// Move Assignment
template<typename Data>
BTPreOrderIterator<Data>& BTPreOrderIterator<Data>::operator=(BTPreOrderIterator&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
    return *this;
}


// Comparison operator
template<typename Data>
bool BTPreOrderIterator<Data>::operator==(const BTPreOrderIterator& itr) const noexcept {
    return (node==itr.node && stk==itr.stk);
}

template<typename Data>
inline bool BTPreOrderIterator<Data>::operator!=(const BTPreOrderIterator& itr) const noexcept {
    return !(*this == itr);
}

// operator*
template<typename Data>
const Data& BTPreOrderIterator<Data>::operator*() const {
    if(!Terminated())
        return node->Element();
    else
        throw std::out_of_range("Accesso ad iteratore vuoto!");
}

// Terminated()
template<typename Data>
bool BTPreOrderIterator<Data>::Terminated() const noexcept {
    return stk.Empty();
}

// operator++ 
template<typename Data>
BTPreOrderIterator<Data>& BTPreOrderIterator<Data>::operator++() {
    if (!Terminated())
		{
			if (node->HasLeftChild())
			{
				if (node->HasRightChild())
					stk.Push(&node->RightChild());
				node = &(node->LeftChild());
			}
			else if(node->HasRightChild())
                node=&(node->RightChild());
            else if(!stk.Empty())  
                node=stk.TopNPop();
            else
                node=nullptr;
		}
		else
		{
			node = nullptr;
			throw std::out_of_range("Iteratore terminato!");
		}
		return *this;
}

// reset
template<typename Data>
void BTPreOrderIterator<Data>::Reset() noexcept {
	stk.Clear();
    if(node)
	    stk.Push(node);
}

/* ************************************************************************** */
// ... PreOrderMutableIterator

// constructor
template<typename Data>
BTPreOrderMutableIterator<Data>::BTPreOrderMutableIterator(const MutableBinaryTree<Data> & m_tree) : BTPreOrderIterator<Data>::BTPreOrderIterator(m_tree) {}

template<typename Data>
BTPreOrderMutableIterator<Data>::BTPreOrderMutableIterator(const BTPreOrderMutableIterator& m_itr) : BTPreOrderIterator<Data>::BTPreOrderIterator(m_itr) {}

template<typename Data>
BTPreOrderMutableIterator<Data>::BTPreOrderMutableIterator(BTPreOrderMutableIterator&& m_itr) noexcept : BTPreOrderIterator<Data>::BTPreOrderIterator(std::move(m_itr)) {}


// Copy Assignment
template<typename Data>
BTPreOrderMutableIterator<Data>& BTPreOrderMutableIterator<Data>::operator=(const BTPreOrderMutableIterator& m_itr) {
    BTPreOrderIterator<Data>::BTPreOrderIterator(m_itr);
    return *this;
}

// Move Assignment
template<typename Data>
BTPreOrderMutableIterator<Data>& BTPreOrderMutableIterator<Data>::operator=(BTPreOrderMutableIterator&& m_itr) noexcept {
    BTPreOrderIterator<Data>::BTPreOrderIterator(std::move(m_itr));
    return *this;
}

// Comparison operator
template<typename Data>
bool BTPreOrderMutableIterator<Data>::operator==(const BTPreOrderMutableIterator& m_itr) const noexcept {
    return BTPreOrderIterator<Data>::operator=(m_itr);
}

template<typename Data>
inline bool BTPreOrderMutableIterator<Data>::operator!=(const BTPreOrderMutableIterator& m_itr) const noexcept {
    return !(*this == m_itr);
}

// operator*
template<typename Data>
Data& BTPreOrderMutableIterator<Data>::operator*() {
    return const_cast<Data&>(BTPreOrderIterator<Data>::operator*());
}

/* ************************************************************************** */
// ... InOrderIterator

// constructors
template<typename Data>
BTInOrderIterator<Data>::BTInOrderIterator(const BinaryTree<Data>& tree) {
    if(tree.Empty())
        root=nullptr;
    else 
        root=&tree.Root();
    node=leftMonstNode(root);
}

// copy constructor
template<typename Data>
BTInOrderIterator<Data>::BTInOrderIterator(const BTInOrderIterator& itr) {
    node=itr.node;
    stk=itr.stk;
}

// move constructor
template<typename Data>
BTInOrderIterator<Data>::BTInOrderIterator(BTInOrderIterator&& itr) noexcept { 
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
}

// copy assignment 
template<typename Data>
BTInOrderIterator<Data>& BTInOrderIterator<Data>::operator=(const BTInOrderIterator& itr) {
    node=itr.node;
    stk=itr.stk;
    return *this;
}

// move assignment
template<typename Data> 
BTInOrderIterator<Data>& BTInOrderIterator<Data>::operator=(BTInOrderIterator&& itr) noexcept { 
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
    return *this;
}

// comparison operators
template<typename Data>
bool BTInOrderIterator<Data>::operator==(const BTInOrderIterator& itr) const noexcept {
    return (node==itr.node && stk==itr.stk);
}

template<typename Data>
inline bool BTInOrderIterator<Data>::operator!=(const BTInOrderIterator& itr) const noexcept {
    return !(*this==itr);
}

// operator*
template<typename Data>
const Data& BTInOrderIterator<Data>::operator*() const {
    if(!Terminated())
        return node->Element();
    else
        throw std::out_of_range("Accesso ad iteratore vuoto!");
}
 
// Reset() 
template<typename Data>
void BTInOrderIterator<Data>::Reset() noexcept {
    stk.Clear();
    node=leftMonstNode(root);
}

// Funzioni ausiliarie
template<typename Data>
const typename BinaryTree<Data>::Node* BTInOrderIterator<Data>::leftMonstNode(const typename BinaryTree<Data>::Node* r) {
    while(r != nullptr && (r->HasLeftChild())) {
        stk.Push(r);
        r=&r->LeftChild();
    }
    return r;
}

// Terminated()
template<typename Data>
bool BTInOrderIterator<Data>::Terminated() const noexcept {
    return node==nullptr;
}

// operator ++
template<typename Data>
BTInOrderIterator<Data>& BTInOrderIterator<Data>::operator++() {
    if(!Terminated())
    {  
        if(node->HasRightChild()) {
            node=&(node->RightChild());
            node=leftMonstNode(node);
        }
        else {
            if(!stk.Empty()) 
                node=stk.TopNPop();
            else
                node=nullptr;
        }
    }
    else
        throw std::out_of_range("Iteratore terminato.");
    return *this;
}

/* ************************************************************************** */
// ... InOrderMutableIterator

// constructor
template<typename Data>
BTInOrderMutableIterator<Data>::BTInOrderMutableIterator(const MutableBinaryTree<Data>& m_tree): BTInOrderIterator<Data>::BTInOrderIterator(m_tree) {}

// copy constructor
template<typename Data>
BTInOrderMutableIterator<Data>::BTInOrderMutableIterator(const BTInOrderMutableIterator& m_itr) : BTInOrderIterator<Data>::InOrderIterator(m_itr) {}

// move constructor
template<typename Data> 
BTInOrderMutableIterator<Data>::BTInOrderMutableIterator(BTInOrderMutableIterator&& m_itr) noexcept : BTInOrderIterator<Data>::InOrderIterator(std::move(m_itr)) {}

// copy assignment 
template<typename Data>
BTInOrderMutableIterator<Data>& BTInOrderMutableIterator<Data>::operator=(const BTInOrderMutableIterator& m_itr) {
    BTInOrderIterator<Data>::operator=(m_itr);
    return *this;
}

// move assignment
template<typename Data>
BTInOrderMutableIterator<Data>& BTInOrderMutableIterator<Data>::operator=(BTInOrderMutableIterator&& m_itr) noexcept { 
    BTInOrderIterator<Data>::operator=(std::move(m_itr));
    return *this;
}


// comparison operators
template<typename Data>
bool BTInOrderMutableIterator<Data>::operator==(const BTInOrderMutableIterator& m_itr) const noexcept {
    return BTInOrderIterator<Data>::operator==(m_itr);
}

template<typename Data>
inline bool BTInOrderMutableIterator<Data>::operator!=(const BTInOrderMutableIterator& m_itr) const noexcept {
    return !(*this==m_itr);
}

// operator*
template<typename Data>
Data& BTInOrderMutableIterator<Data>::operator*() {
    return const_cast<Data&>(BTInOrderIterator<Data>::operator*());
}

/* ************************************************************************** */
// ... PostOrderIterator 

// constructor
template<typename Data>
BTPostOrderIterator<Data>::BTPostOrderIterator(const BinaryTree<Data>& tree) {
    if(tree.Empty())
        root=nullptr;
    else
        root=&tree.Root();
    node=leftMonstLeaf(root);
}

// copy constructor
template<typename Data>
BTPostOrderIterator<Data>::BTPostOrderIterator(const BTPostOrderIterator& itr) {
    node=itr.node;
    stk=itr.stk;
}

// move constructor
template<typename Data> 
BTPostOrderIterator<Data>::BTPostOrderIterator(BTPostOrderIterator&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
}

// copy assignment 
template<typename Data>
BTPostOrderIterator<Data>& BTPostOrderIterator<Data>::operator=(const BTPostOrderIterator& itr) {
    node=itr.node;
    stk=itr.stk;
    return *this;
}

// move assignment
template<typename Data>
BTPostOrderIterator<Data>& BTPostOrderIterator<Data>::operator=(BTPostOrderIterator&& itr) noexcept {
    std::swap(node, itr.node);
    std::swap(stk, itr.stk);
    return *this;
}

// comparison operators
template<typename Data>
bool BTPostOrderIterator<Data>::operator==(const BTPostOrderIterator& itr) const noexcept {
    return (node==itr.node && stk==itr.stk);
}

// comparison operators
template<typename Data>
inline bool BTPostOrderIterator<Data>::operator!=(const BTPostOrderIterator& itr) const noexcept {
    return !(*this==itr);
}

// operator*
template<typename Data>
const Data& BTPostOrderIterator<Data>::operator*() const {
    if(!Terminated())
        return node->Element();
    else 
        throw std::out_of_range("Iteratore vuoto.");
}

// Terminated()
template<typename Data>
bool BTPostOrderIterator<Data>::Terminated() const noexcept {
    return node==nullptr;
}

// operator++
template<typename Data>
BTPostOrderIterator<Data>& BTPostOrderIterator<Data>::operator++() {
    if (!Terminated())
		{
			if (!stk.Empty())
			{
				if (stk.Top()->HasRightChild())
				{
					if (&stk.Top()->RightChild() != node)
						node=leftMonstLeaf(&stk.Top()->RightChild());
					else
						node = stk.TopNPop();
				}
				else
					node = stk.TopNPop();
			}
			else
				node = nullptr;
		}
		else
			throw std::out_of_range("Iteratore terminato.");
		return *this;
}

// funzione ausiliaria 
template<typename Data>
const typename BinaryTree<Data>::Node* BTPostOrderIterator<Data>::leftMonstLeaf(const typename BinaryTree<Data>::Node* r) {
    if(r != nullptr) {
        while(r->HasLeftChild()) {
            stk.Push(r);
            r=&(r->LeftChild());
        }
        if(r->HasRightChild()) {
            stk.Push(r);
            r=&(r->RightChild());
            r=leftMonstLeaf(r);
        }
    }
    return r;
}

// Reset() -> verifica se devo fare node=nullptr;
template<typename Data>
void BTPostOrderIterator<Data>::Reset() noexcept {
    stk.Clear();
    node=leftMonstLeaf(root);
}

/* ************************************************************************** */
// ... PostOrderMutableIterator 

// constructor
template<typename Data>
BTPostOrderMutableIterator<Data>::BTPostOrderMutableIterator(const MutableBinaryTree<Data>& m_tree) : BTPostOrderIterator<Data>::BTPostOrderIterator(m_tree) {}

// copy constructor
template<typename Data>
BTPostOrderMutableIterator<Data>::BTPostOrderMutableIterator(const BTPostOrderMutableIterator& m_itr) : BTPostOrderIterator<Data>::BTPostOrderIterator(m_itr) {}

// move constructor
template<typename Data> // verifica se serve lo swap
BTPostOrderMutableIterator<Data>::BTPostOrderMutableIterator(BTPostOrderMutableIterator&& m_itr) noexcept : BTPostOrderIterator<Data>::BTPostOrderIterator(std::move(m_itr)) {}

// copy assignment 
template<typename Data>
BTPostOrderMutableIterator<Data>& BTPostOrderMutableIterator<Data>::operator=(const BTPostOrderMutableIterator& m_itr) {
    BTPostOrderIterator<Data>::operator=(m_itr);
    return *this;
}

// move assignment
template<typename Data>
BTPostOrderMutableIterator<Data>& BTPostOrderMutableIterator<Data>::operator=(BTPostOrderMutableIterator&& m_itr) noexcept {
    BTPostOrderIterator<Data>::operator=(std::move(m_itr));
    return *this;
}

// comparison operators
template<typename Data>
bool BTPostOrderMutableIterator<Data>::operator==(const BTPostOrderMutableIterator& m_itr) const noexcept {
    return BTPostOrderIterator<Data>::operator==(m_itr);
}

template<typename Data>
inline bool BTPostOrderMutableIterator<Data>::operator!=(const BTPostOrderMutableIterator& m_itr) const noexcept {
    return !(*this==m_itr);
}

template<typename Data>
Data& BTPostOrderMutableIterator<Data>::operator*() {
    return const_cast<Data&>(BTPostOrderIterator<Data>::operator*());
}


/* ************************************************************************** */

}
