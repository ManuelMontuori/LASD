
namespace lasd {

/* ************************************************************************** */
	template<typename Data>
	Vector<Data>::Vector(const unsigned long newSize)  {
		size = newSize;
		Elements = new Data[size]{};
	}

	template<typename Data>
	Vector<Data>::Vector(const TraversableContainer<Data>& con) : Vector(con.Size()) {
		unsigned long i = 0;
		con.Traverse(
			[this, &i](const Data& dat) {
				Elements[i++] = dat;
			}
		);
	}

	template<typename Data>
	Vector<Data>::Vector(MappableContainer<Data>&& con) : Vector(con.Size()) {
		unsigned long i = 0;
		con.Map(
			[this, &i](Data& dat) {
				Elements[i++] = std::move(dat);
			}
		);
	}

	template<typename Data>
	Vector<Data>::Vector(const Vector<Data>& vec) {
		size = vec.size;
		Elements = new Data[size];
		std::copy(vec.Elements, vec.Elements + size, Elements);
	}

	template<typename Data>
	Vector<Data>::Vector(Vector<Data>&& vec) noexcept {
		std::swap(size, vec.size);
		std::swap(Elements, vec.Elements);
	}

	template<typename Data>
	Vector<Data>::~Vector() {
		delete[] Elements;
	}

	template<typename Data>
	Vector<Data>& Vector<Data>::operator=(const Vector<Data>& vec) {
		Vector<Data>* tmpVec = new Vector<Data>(vec);
		std::swap(*tmpVec, *this);
		delete tmpVec;
		return *this;
	}

	template<typename Data> 
	Vector<Data>& Vector<Data>::operator=(Vector<Data>&& vec) noexcept {
		std::swap(size, vec.size);
		std::swap(Elements, vec.Elements);
		return *this;
	}

	template<typename Data>
	bool Vector<Data>::operator == (const Vector<Data>& vec) const noexcept {
		if (size == vec.size) {
			for (unsigned long i = 0; i < size; ++i) {
				if (Elements[i] != vec.Elements[i])
					return false;
			}
			return true;
		}
		else
			return false;
	} 

	template<typename Data>
	bool Vector<Data>::operator != (const Vector<Data>& vec) const noexcept {
		return !(*this == vec); // qui sto usando l'operatore == implementato prima.
								// potevo fare anche al contrario, ma non usare questo metodo
								// per tutti e due, si creerebbe un loop infinito di chiamate
								// tra i due operatori.
	}
// ... ClearableContainer

	template<typename Data>
	void Vector<Data>::Clear() {
		delete[] Elements;
		size = 0;
		Elements = nullptr;
	}

	template<typename Data>
	void Vector<Data>::Resize(const unsigned long newSize) {
		if (newSize == 0)
			Clear();
		else if (newSize != size) {
			Data* tmpElements = new Data[newSize]{};
			unsigned long minSize = (size <= newSize) ? size : newSize;
			for (unsigned long i = 0; i < minSize; ++i) {
				std::swap(Elements[i], tmpElements[i]);
			}
			std::swap(Elements, tmpElements);
			size = newSize;
			delete[] tmpElements;
		}
	}

	template<typename Data> // qui c'è errore run time
	const Data& Vector<Data>::operator[](const unsigned long i) const {
		if (i < size)
			return Elements[i];
		else 
			throw std::out_of_range("1L'accesso all'indice " + std::to_string(i) + " e' impossibile. La dimensione del vettore e' " + std::to_string(size));
	}

	template<typename Data>
	Data& Vector<Data>::operator[](const unsigned long i) {
		if (i < size)
			return Elements[i];
		else
			throw std::out_of_range("L'accesso all'indice " + std::to_string(i) + " e' impossibile. La dimensione del vettore e' " + std::to_string(size));

	}

	template<typename Data>
	const Data& Vector<Data>::Front() const {
		if (size != 0)
			return Elements[0];
		else
			throw std::length_error("Accesso impossibile ad un vettore vuoto.");
	}	

	template<typename Data>
	Data& Vector<Data>::Front()  {
		if (size != 0)
			return Elements[0];
		else
			throw std::length_error("Accesso impossibile ad un vettore vuoto.");
	}
		
	template<typename Data>
	const Data& Vector<Data>::Back() const {
		if (size != 0)
			return Elements[size - 1];
		else
			throw std::length_error("Accesso impossibile ad un vettore vuoto.");
	}

	template<typename Data>
	Data& Vector<Data>::Back() {
		if (size != 0)
			return Elements[size - 1];
		else
			throw std::length_error("Accesso impossibile ad un vettore vuoto.");
	}

	// SortableVector constructors

	template<typename Data>
	SortableVector<Data>::SortableVector(const unsigned long sz) : Vector<Data>(sz) { }
	
	template<typename Data>
	SortableVector<Data>::SortableVector(const TraversableContainer<Data>& con) : Vector<Data>(con) { }

	template<typename Data>
	SortableVector<Data>::SortableVector(MappableContainer<Data>&& con) : Vector<Data>(std::move(con)) { }


	// copy constructor 
	template<typename Data>
	SortableVector<Data>::SortableVector(const SortableVector<Data>& vec) : Vector<Data>(vec) { }

	// move constructor 
	template<typename Data>
	SortableVector<Data>::SortableVector(SortableVector<Data>&& vec) noexcept : Vector<Data>(std::move(vec)) { }


	// copy assignment 
	template<typename Data>
	SortableVector<Data>& SortableVector<Data>::operator=(const SortableVector<Data>& vec) {
		Vector<Data>::operator=(vec);
		return *this;
	}

	// move assignment 
	template<typename Data>
	SortableVector<Data>& SortableVector<Data>::operator=(SortableVector<Data>&& vec) noexcept {
		Vector<Data>::operator=(std::move(vec));
		return *this;
	}

/* ************************************************************************** */


}
