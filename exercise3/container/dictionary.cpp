
namespace lasd {

/* ************************************************************************** */
	template <typename Data>
	bool inline DictionaryContainer<Data> :: InsertAll(const TraversableContainer<Data>& obj) {
		bool control = true;
		obj.Traverse([this, &control](const Data& dat) {  control = control && Insert(dat);  });
		return control;
	}
	template <typename Data>
	bool inline DictionaryContainer<Data> ::InsertAll(MappableContainer<Data>&& obj) {
		bool control = true;
		obj.Map([this, &control](const Data& dat) { control = control && Insert(std::move(dat)); });
		return control;
	}
	template<typename Data>
	bool inline DictionaryContainer<Data>::RemoveAll(const TraversableContainer<Data>& obj) {
		bool control = true;
		obj.Traverse([this, &control](const Data& dat) { control = control && Remove(dat); });
		return control;
	}
	template<typename Data>
	bool inline DictionaryContainer<Data>::InsertSome(const TraversableContainer<Data>& obj) {
		bool control = false;
		obj.Traverse([this, &control](const Data& dat) { control = control || Insert(dat); });
		return control;
	}
	template<typename Data>
	bool inline DictionaryContainer<Data>::InsertSome(MappableContainer<Data>&& obj) {
		bool control = false;
		obj.Map([this, &control](const Data& dat) { control = control || Insert(std::move(dat)); });
		return control;
	}
	template<typename Data>
	bool inline DictionaryContainer<Data>::RemoveSome(const TraversableContainer<Data>& obj) {
		bool control = false;
		obj.Traverse([this, &control](const Data& dat) { control = control || Remove(dat); });
		return control;
	}
// ...

/* ************************************************************************** */

}
