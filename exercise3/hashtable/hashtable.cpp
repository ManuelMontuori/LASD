
namespace lasd {

/* ************************************************************************** */
  // Hashable

 template <>
class Hashable<int>
{
public:
    inline unsigned long int operator()(const int& i) const noexcept
    {
        return (i >> 16) ^ (i << 16);
    }
};


 template <>
class Hashable<double>
{
public:
    inline unsigned long int operator()(const double& d) const noexcept
    {
        return *reinterpret_cast<const unsigned long int*>(&d);
    }
};

  
  template <>
  class Hashable<std::string>
  {
  public:

    inline unsigned long int operator()(const std::string& s) const noexcept
    {
      unsigned long int h {5381};
      for (unsigned long int i {0}; i < s.length(); ++i) h = (h << 5) + s[i];
      return h;
    }
  };

/* ************************************************************************** */
  // default constructor
  template <typename Data>
  inline HashTable<Data>::HashTable()
  {
    a = da(g);
    b = db(g);
  }

  // copy constructor
  template <typename Data>
  inline HashTable<Data>::HashTable(const HashTable<Data>& ht) : a {ht.a}, b {ht.b}, ht_size {ht.ht_size}
  {
    size = ht.size;
  }

  // move constructor
  template <typename Data>
  inline HashTable<Data>::HashTable(HashTable<Data>&& ht) noexcept
  {
    std::swap(a, ht.a);
    std::swap(b, ht.b);
    std::swap(size, ht.size);
    std::swap(ht_size, ht.ht_size);
  }

  // copy constructor
  template <typename Data>
  inline HashTable<Data>& HashTable<Data>::operator=(const HashTable<Data>& ht)
  {
    HashTable<Data> t {ht};
    std::swap(*this, t);
    return *this;
  }
  
  // move constructor
  template <typename Data>
  inline HashTable<Data>& HashTable<Data>::operator=(HashTable<Data>&& ht) noexcept
  {
    std::swap(a, ht.a);
    std::swap(b, ht.b);
    std::swap(size, ht.size);
    std::swap(ht_size, ht.ht_size);
    return *this;
  }

  // Auxiliary functions
  template <typename Data>
  inline unsigned long int HashTable<Data>::HashKey(const Data& d) const noexcept
  {
    return ((a * h(d) + b) % OF_PRIME) % ht_size;
  }

template <typename Data>
unsigned long int HashTable<Data>::NextPrime(unsigned long int s) const
{
    if (s > pv[HT_SIZES - 1]) throw std::out_of_range("Input troppo grande per calcolare il numero primo");

    unsigned long int i = 0;
    unsigned long int j = HT_SIZES;
    unsigned long int m;

    // Esegui la ricerca binaria
    while (i < j) {

        m = (i + j) / 2;

        if (pv[m] >= s) {
            j = m;
        }
        else {
            i = m + 1;
        }
    }

    return pv[i];
}

 
/* ************************************************************************** */

}
