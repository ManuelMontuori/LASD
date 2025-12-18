
namespace lasd {

/* ************************************************************************** */
	template <typename Data>
	template <typename Accumulator>
	inline Accumulator TraversableContainer<Data>::Fold(FoldFun<Accumulator> fun, Accumulator acc) const {
		Traverse(
			[fun, &acc](const Data& dat) {
				acc = fun(dat, acc);
			}
		);
		return acc;
	}

	template <typename Data>
	inline bool TraversableContainer<Data>::Exists(const Data& val) const noexcept {
		bool verExist = false;
		Traverse(
			[val, &verExist](const Data& dat) {
				verExist |= (dat == val);
			}
		);
		return verExist;
	}
	// ... PreOrder

 	template<typename Data>
	template<typename Accumulator>
	Accumulator PreOrderTraversableContainer<Data>::PreOrderFold(FoldFun<Accumulator> fun, Accumulator acc) const {
		PreOrderTraverse(
			[fun, &acc](const Data& dat) {
				acc = fun(dat, acc);
			}
		);
		return acc;

	}

	template <typename Data>
	inline void PreOrderTraversableContainer<Data>::Traverse(TraverseFun fun) const  {
		PreOrderTraverse(fun);
	}
	

	// PostOrder
	template <typename Data>
	template <typename Accumulator>
	Accumulator PostOrderTraversableContainer<Data>::PostOrderFold(FoldFun<Accumulator> fun, Accumulator acc) const {
			PostOrderTraverse(
				[fun, &acc](const Data& dat) {
					acc = fun(dat, acc);
				}
			);
			return acc;
	}

	template <typename Data>
	inline void PostOrderTraversableContainer<Data>::Traverse(TraverseFun fun) const {
		PostOrderTraverse(fun);
	}

	// InOrder
	
	template <typename Data>
	template <typename Accumulator>
	Accumulator InOrderTraversableContainer<Data>::InOrderFold(FoldFun<Accumulator> fun, Accumulator acc) const {
		InOrderTraverse(
			[fun, &acc](const Data& dat) {
				acc = fun(dat, acc);
			}
		);
		return acc;

	}

	template <typename Data>
	inline void InOrderTraversableContainer<Data>::Traverse(TraverseFun fun) const {
		InOrderTraverse(fun);
	}

	// BreadthFold
	template <typename Data>
	template <typename Accumulator>
	Accumulator BreadthTraversableContainer<Data>::BreadthFold(FoldFun<Accumulator> fun, Accumulator acc) const {
		BreadthTraverse(
			[fun, &acc](const Data& dat) {
				acc = fun(dat, acc);
			}
		);
		return acc;
	}

	template <typename Data>
	inline void BreadthTraversableContainer<Data>::Traverse(TraverseFun fun) const {
		BreadthTraverse(fun);
	}

/* ************************************************************************** */

}
