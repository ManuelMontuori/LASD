
namespace lasd {

/* ************************************************************************** */

// ... NodeVec
// constructors
template<typename Data>
BinaryTreeVec<Data>::NodeVec::NodeVec(const Data& data, ulong i, BinaryTreeVec<Data>* tree4node) {
    this->tree4node=tree4node;
    tree4node->Elements[i]=data;
    this->i=i;
}

template<typename Data>
BinaryTreeVec<Data>::NodeVec::NodeVec(Data&& data, ulong i, BinaryTreeVec<Data>* tree4node) noexcept {
    this->tree4node=tree4node;
    std::swap(tree4node->data[i], data);
    this->i=i;
}

// copy assignment 
template<typename Data>
BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::operator=(const NodeVec& node) {
    tree4node->Elements[i]=node.Elements[i];
    i=node.i;
    tree4node=node.tree4node;
    return *this;
}

// copy assignment 
template<typename Data>
BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::operator=(NodeVec&& node) noexcept {
    std::swap(tree4node->Elements[i], node.Elements[i]);
    std::swap(i, node.i);
    std::swap(tree4node, node.tree4node);
    return *this;
}

template <typename Data>
bool BinaryTreeVec<Data>::NodeVec::HasLeftChild() const noexcept {
    return (i*2+1 < (tree4node->NodeArray).Size()) && ((tree4node->NodeArray)[i*2+1] != nullptr);
}

template <typename Data>
bool BinaryTreeVec<Data>::NodeVec::HasRightChild() const noexcept {
    return i*2+2 < (tree4node->NodeArray).Size() && (tree4node->NodeArray)[i*2+2] != nullptr;
}

template <typename Data>
const BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::LeftChild() const {
    if(HasLeftChild()) {
        return *(tree4node->NodeArray[i*2+1]);
    }
    else {
        throw std::out_of_range("Non esiste il figlio sinistro");
    }
}

template <typename Data>
BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::LeftChild() {
    if(HasLeftChild()) {
        return *(tree4node->NodeArray[i*2+1]);
    }
    else {
        throw std::out_of_range("Non esiste il figlio sinistro.");
    }
}

template <typename Data>
const BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::RightChild() const {
    if(HasRightChild()) {
        return *(tree4node->NodeArray[i*2+2]);
    }
    else {
        throw std::out_of_range("Non esiste il figlio destro.");
    }
}

template <typename Data>
BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::NodeVec::RightChild() {
    if(HasRightChild()) {
        return *(tree4node->NodeArray[i*2+2]);
    }
    else {
        throw std::out_of_range("Non esiste il figlio destro.");
    }

}

template<typename Data>
BinaryTreeVec<Data>::BinaryTreeVec(const TraversableContainer<Data>& con) {
    this->Resize(con.Size());
    NodeArray.Resize(con.Size());
    int i = 0;
    this->size=con.Size();
    con.Traverse(
        [this, &i](const Data& data) {
            this->NodeArray[i] = new NodeVec(data, i, this);
            i++;
        }
    );
}

template <typename Data>
BinaryTreeVec<Data>::BinaryTreeVec(MappableContainer<Data>&& fun) noexcept {
    this->Resize(fun.Size());
    NodeArray.Resize(fun.Size());
    int i = 0;
    fun.Map(
        [this, &i](Data& data){
            this->NodeArray[i] = new NodeVec(std::move(data), i, this);
            i++;
        }
    );
}

template <typename Data>
BinaryTreeVec<Data>::BinaryTreeVec(const BinaryTreeVec<Data>& b_tree) {
    this->Clear();
    this->Resize(b_tree.Size());

    NodeArray.Resize(b_tree.Size());

    for(ulong index=0; index<this->Size(); index++) {
        NodeArray[index] = new NodeVec(b_tree.Elements[index], index, this);
    }
}

template <typename Data>
BinaryTreeVec<Data>::BinaryTreeVec(BinaryTreeVec<Data>&& b_tree) noexcept {
    std::swap(this->size, b_tree.size);
    std::swap(Elements, b_tree.Elements);
    std::swap(NodeArray, b_tree.NodeArray);

    for(ulong index=0; index<size; index++) {
        NodeArray[index]->tree4node = this;
    }
}


template <typename Data>
BinaryTreeVec<Data>::~BinaryTreeVec(){
    for(ulong index=0; index<NodeArray.Size(); ++index)
        delete NodeArray[index];
}

template <typename Data>
BinaryTreeVec<Data>& BinaryTreeVec<Data>::operator=(const BinaryTreeVec& b_tree) {
    this->Resize(b_tree.Size());
    NodeArray.Resize(b_tree.Size());

    for(ulong index=0; index<this->Size(); index++) {
        NodeArray[index] = new NodeVec(b_tree.Elements[index], index, this);
    }

    return *this;
}

// Move assignment
template <typename Data>
BinaryTreeVec<Data>& BinaryTreeVec<Data>::operator=(BinaryTreeVec &&b_tree) noexcept {
    std::swap(Elements, b_tree.Elements);
    std::swap(NodeArray, b_tree.NodeArray);
    std::swap(size, b_tree.size);

    for(unsigned long int index=0; index<size; index++) {
        NodeArray[index]->tree4node = this;
    }
    for(ulong index=0; index<b_tree.size; index++) {
        b_tree.NodeArray[index]->tree4node = &b_tree;
    }

    return *this;
}

template <typename Data>
const BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::Root() const {
    if(!this->Empty()) {
        return *NodeArray[0];
    }
    else {
        throw std::length_error("Albero vuoto.");
    }
}


template <typename Data>
BinaryTreeVec<Data>::NodeVec& BinaryTreeVec<Data>::Root() {
    if(!this->Empty()) {
        return *NodeArray[0];
    }
    else {
        throw std::length_error("Albero vuoto.");
    }
}


template <typename Data>
void BinaryTreeVec<Data>::Clear(){
    for(ulong index=0; index<this->Size(); index++){
        if(NodeArray[index]!=nullptr){
            delete NodeArray[index];
            NodeArray[index]=nullptr;
        }
    }
    Vector<Data>::Clear();
}

/* ************************************************************************** */
}