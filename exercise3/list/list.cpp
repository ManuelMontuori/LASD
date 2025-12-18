
namespace lasd {

	/* ************************************************************************** */
		// Node
	//  constructor 
	template<typename Data>
	List<Data>::Node::Node(Data&& dat) noexcept {
		std::swap(element, dat);
	}

	// move constructor
	template<typename Data>
	List<Data>::Node::Node(Node&& nod) noexcept {
		std::swap(element, nod.element);
		std::swap(next, nod.next);
	}

	// destructor	
	template<typename Data>
	List<Data>::Node::~Node() {
		delete next;
	}

	// comparison operator
	template<typename Data>
	bool List<Data>::Node::operator==(const Node& nod) const noexcept {
		return (element == nod.element) && ((next == nullptr && nod.next == nullptr) || ((next != nullptr && nod.next != nullptr) && (*next == *nod.next)));
	}

	template<typename Data>
	inline bool List<Data>::Node::operator!=(const Node& nod) const noexcept {
		return !(*this == nod);
	}

	template<typename Data>
	typename List<Data>::Node* List<Data>::Node::Clone(Node* tail) {
		if (next == nullptr) {
			return tail;
		}
		else {
			Node* node = new Node(element);
			node->next = next->Clone(tail);
			return node;
		}
	}

	// constructors list

	template<typename Data>
	List<Data>::List(const TraversableContainer<Data>& con) {
		con.Traverse(
			[this](const Data& dat) {
				InsertAtBack(dat);
			}
		);
	}

	template<typename Data>
	List<Data>::List(MappableContainer<Data>&& con) {
		con.Map(
			[this](Data& dat) {
				InsertAtBack(std::move(dat));
			}
		);
	}


	// copy constructor

	template<typename Data>
	List<Data>::List(const List<Data>& _list) {
		if (_list.tail != nullptr) {
			tail = new Node(*_list.tail);
			head = _list.head->Clone(tail);
			size = _list.size;
		}
	}

	// move constructor

	template<typename Data>
	List<Data>::List(List<Data>&& _list) noexcept {
		std::swap(head, _list.head);
		std::swap(tail, _list.tail);
		std::swap(size, _list.size);
	}

	// destrunctor lsit

	template<typename Data>
	List<Data>::~List() {
		delete head;
	}

	// copy assignment list
	template<typename Data>
	List<Data>& List<Data>::operator=(const List<Data>& _list) {
		if (size <= _list.size) {
			if (tail == nullptr) {
				List<Data>* tmplst = new List<Data>(_list);
				std::swap(*tmplst, *this);
				delete tmplst;
			}
			else {
				Node* cur = _list.head;
				for (Node* ncur = head; ncur != nullptr; ncur = ncur->next, cur = cur->next) {
					ncur->element = cur->element;
				}
				if (cur != nullptr) {
					Node* newtail = new Node(*_list.tail);
					tail->next = cur->Clone(newtail);
					tail = newtail;
				}
			}
		}
		else {
			if (_list.tail == nullptr) {
				delete head;
				head = tail = nullptr;
			}
			else {
				Node* ncur = head;
				for (Node* cur = _list.head; cur != nullptr; cur = cur->next, tail = ncur, ncur = ncur->next) {
					ncur->element = cur->element;
				}
				delete ncur;
				tail->next = nullptr;
			}
		}
		size = _list.size;
		return *this;
	}

	// move assignment

	template<typename Data>
	List<Data>& List<Data>::operator=(List<Data>&& _list) noexcept {
		std::swap(head, _list.head);
		std::swap(tail, _list.tail);
		std::swap(size, _list.size);
		return *this;
	}

	//comparison operators 
	template<typename Data>
	inline bool List<Data>::operator==(const List<Data>& _list) const noexcept {
		return (size == _list.size) && ((head == nullptr && _list.head == nullptr) || ((head != nullptr && _list.head != nullptr) && (*head == *_list.head)));
	}

	template<typename Data>
	inline bool List<Data>::operator!=(const List<Data>& _list) const noexcept {
		return !(*this == _list);
	}

	template<typename Data>
	void List<Data>::InsertAtFront(const Data& dat) {
		Node* begin = new Node(dat);
		begin->next = head;
		head = begin;
		if (tail == nullptr)
			tail = head;
		++size;
	}

	template<typename Data>
	void List<Data>::InsertAtFront(Data&& dat) {
		Node* begin = new Node(std::move(dat));
		begin->next = head;
		head = begin;
		if (tail == nullptr)
			tail = head;
		++size;
	}

	template<typename Data>
	void List<Data>::RemoveFromFront() {
		if (head != nullptr) {
			Node* front = head;
			if (tail == head) {
				head = tail = nullptr;
			}
			else
			{
				head = head->next;
			}
			--size;
			front->next = nullptr;
			delete front;
		}
		else
		{
			throw std::length_error("Accesso a lista vuota.");
		}
	}

	template<typename Data>
	Data List<Data>::FrontNRemove() {
		if (head != nullptr) {
			Node* front = head;
			if (tail == head)
				head = tail = nullptr;
			else
				head = head->next;
			--size;
			front->next = nullptr;
			Data dat(std::move(front->element));
			delete front;
			return dat;
		}
		else
			throw std::length_error("Accesso a lista vuota.");
	}

	template<typename Data>
	void List<Data>::InsertAtBack(const Data& dat) {
		Node* end = new Node(dat);
		if (tail == nullptr) {
			head = end;
		}
		else {
			tail->next = end;
		}
		tail = end;
		++size;
	}

	template<typename Data>
	void List<Data>::InsertAtBack(Data&& dat) {
		Node* end = new Node(std::move(dat));
		if (tail == nullptr) {
			head = end;
		}
		else {
			tail->next = end;
		}
		tail = end;
		++size;
	}

	// function inherited from clearablecontainer

	template<typename Data>
	void List<Data>::Clear() {
		delete head;
		head = tail = nullptr;
		size = 0;
	}

	// function inherited from dictionarycontainer

	template<typename Data>
	bool List<Data>::Insert(const Data& dat) {
		for (Node* cur = head; cur != nullptr; cur = cur->next) {
			if (cur->element == dat) {
				return false;
			}
		}
		InsertAtBack(dat);
		return true;
	}

	template<typename Data>
	bool List<Data>::Insert(Data&& dat) {
		for (Node* cur = head; cur != nullptr; cur = cur->next) {
			if (cur->element == dat) {
				return false;
			}
		}
		InsertAtBack(std::move(dat));
		return true;
	}

	template<typename Data>
	bool List<Data>::Remove(const Data& dat) {
		Node* last = nullptr;
		for (Node** cur = &head; *cur != nullptr; last = *cur, cur = &((*cur)->next)) {
			if ((*cur)->element == dat) {
				Node* node = *cur;
				*cur = node->next;
				node->next = nullptr;
				delete node;
				size--;
				if (tail == node) {
					tail = last;
				}
				return true;
			}
		}
		return false;
	}


	// function inherited from linearcontainer

	template<typename Data>
	const Data& List<Data>::operator[](const unsigned long index) const {
		if (index < size) {
			Node* cur = head;
			for (unsigned long idx = 0; idx < index; ++idx, cur = cur->next) {}
			return cur->element;
		}
		else {
			throw std::out_of_range("Accesso all'indice " + std::to_string(index) + "; dimensione lista: " + std::to_string(size));
		}
	}

	template<typename Data>
	Data& List<Data>::operator[](const unsigned long index) {
		if (index < size) {
			Node* cur = head;
			for (unsigned long idx = 0; idx < index; ++idx, cur = cur->next) {}
			return cur->element;
		}
		else {
			throw std::out_of_range("Accesso all'indice " + std::to_string(index) + "; dimensione lista: " + std::to_string(size));
		}
	}

	template<typename Data>
	const Data& List<Data>::Front() const {
		if (head != nullptr) {
			return head->element;
		}
		else {
			throw std::length_error("Accesso a lista vuota.");
		}
	}

	template<typename Data>
	Data& List<Data>::Front() {
		if (head != nullptr) {
			return head->element;
		}
		else {
			throw std::length_error("Accesso a lista vuota.");
		}
	}

	template<typename Data>
	const Data& List<Data>::Back() const {
		if (tail != nullptr) {
			return tail->element;
		}
		else {
			throw std::length_error("Accesso a lista vuota.");
		}
	}

	template<typename Data>
	Data& List<Data>::Back() {
		if (tail != nullptr) {
			return tail->element;
		}
		else {
			throw std::length_error("Accesso a lista vuota.");
		}
	}

	// function inherited from traversablecontainer

	template<typename Data>
	inline void List<Data>::Traverse(TraverseFun fun) const {
		PreOrderTraverse(fun, head);
	}

	// function inherited from preordertraversablecontainer

	template<typename Data>
	inline void List<Data>::PreOrderTraverse(TraverseFun fun) const {
		PreOrderTraverse(fun, head);
	}

	// function inherited from preordertraversablecontainer

	template<typename Data>
	inline void List<Data>::PostOrderTraverse(TraverseFun fun) const {
		PostOrderTraverse(fun, head);
	}

	// function inherited from mappablecontainer

	template<typename Data>
	inline void List<Data>::Map(MapFun fun) {
		PreOrderMap(fun, head);
	}

	// function inherited from preordermappablecontainer

	template<typename Data>
	inline void List<Data>::PreOrderMap(MapFun fun) {
		PreOrderMap(fun, head);
	}

	// function inherited from postordertraversablecontainer

	template<typename Data>
	inline void List<Data>::PostOrderMap(MapFun fun) {
		PostOrderMap(fun, head);
	}

	// auxiliary function

	template<typename Data>
	void List<Data>::PreOrderTraverse(TraverseFun fun, const Node* cur) const {
		for (; cur != nullptr; cur = cur->next) {
			fun(cur->element);
		}
	}

	template<typename Data>
	void List<Data>::PostOrderTraverse(TraverseFun fun, const Node* cur) const {
		if (cur != nullptr) {
			PostOrderTraverse(fun, cur->next);
			fun(cur->element);
		}
	}

	template<typename Data>
	void List<Data>::PreOrderMap(MapFun fun, Node* cur) {
		for (; cur != nullptr; cur = cur->next) {
			fun(cur->element);
		}
	}

	template<typename Data>
	void List<Data>::PostOrderMap(MapFun fun, Node* cur) {
		if(cur!=nullptr)
		{
			PostOrderMap(fun, cur->next);
			fun(cur->element);
		}
	}


/* ************************************************************************** */

}
