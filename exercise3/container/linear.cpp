
namespace lasd {

/* ************************************************************************** */

	template<typename Data>
	bool LinearContainer<Data>::operator==(const LinearContainer<Data> & con) const noexcept {
		if(size!=con.size) 
			return false;
		for(ulong index=0; index<size; ++index) {
			if(operator[](index)!=con.operator[](index))
				return false;
		}
		return true;
	}

	template<typename Data>
	bool LinearContainer<Data>::operator!=(const LinearContainer<Data> & con) const noexcept {
		return !(*this == con);
	}

	template<typename Data>
	inline const Data& LinearContainer<Data>::Front() const {
		return operator[](0);
	}

	template<typename Data>
	inline Data& LinearContainer<Data>::Front() {
		return operator[](0);
	}

	template<typename Data>
	inline const Data& LinearContainer<Data>::Back() const {
		return operator[](size - 1);
	}

	template <typename Data>
	inline Data& LinearContainer<Data>::Back() {
		return operator[](size - 1);
	}

	template<typename Data>
	inline void LinearContainer<Data>::Traverse(TraverseFun fun) const {
		PreOrderTraverse(fun);
	}

	template<typename Data>
	inline void LinearContainer<Data>::PreOrderTraverse(TraverseFun fun) const {
		for (unsigned long i = 0; i < size; i++) 
			fun(operator[](i));
	}



	template<typename Data>
	inline void LinearContainer<Data>::PostOrderTraverse(TraverseFun fun) const {
		unsigned long i=size;
		while(i>0) {
			fun(operator[](--i));
		}
	}


// ... eredidato da MappableContainer

	template<typename Data>
	inline void LinearContainer<Data>::Map(MapFun fun) {
		PreOrderMap(fun);
	}

	template<typename Data>
	inline void LinearContainer<Data>::PreOrderMap(MapFun fun) {
		for (unsigned long i = 0; i < size; i++)
			fun(operator[](i));
	}

	template<typename Data>
	inline void LinearContainer<Data>::PostOrderMap(MapFun fun) {
		for (unsigned long i = size - 1; i >= 0; i--)
			fun(operator[](i));
	}

	// SortableContainer



	template<typename Data>
	void SortableLinearContainer<Data>::Sort() noexcept {
		QuickSort(0, size - 1);
	}

	template<typename Data>
	void SortableLinearContainer<Data>::QuickSort(unsigned long p, unsigned long r) noexcept {
		if (p < r) {
			unsigned long q = Partition(p, r);
			QuickSort(p, q);
			QuickSort(q + 1, r);
		}
	}

	template<typename Data>
	unsigned long SortableLinearContainer<Data>::Partition(unsigned long p, unsigned long r) noexcept {
		Data x = operator[](p);
		unsigned long i = p - 1;
		unsigned long j = r + 1;
		do {
			do {
				j = j - 1;
			} while (x < operator[](j));
			do {
				i = i + 1;
			} while (x < operator[](i));
			if (i < j)
				std::swap(operator[](i), operator[](j));
		} while (i < j);
		return j;
	}
/* ************************************************************************** */

}
