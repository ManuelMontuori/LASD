
namespace lasd {

/* ************************************************************************** */
	// PreOrderMap
	template<typename Data>
	void PreOrderMappableContainer<Data>::Map(MapFun fun) {
		PreOrderMap(fun);
	}
	
	// PostOrderMap
	template<typename Data>
	void PostOrderMappableContainer<Data>::Map(MapFun fun) {
		PostOrderMap(fun);
	}

	// InOrder

	template<typename Data>
	void InOrderMappableContainer<Data>::Map(MapFun fun) {
		InOrderMap(fun);
	}

	// BreadthOrder
	template<typename Data>
	void BreadthMappableContainer<Data>::Map(MapFun fun) {
		BreadthMap(fun);
	}

/* ************************************************************************** */

}
