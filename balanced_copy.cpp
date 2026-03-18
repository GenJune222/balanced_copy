#include <cstddef>

template < class T > struct List {
  T val;
  List< T >* next;
};

template< class T > struct Vec {
  T* data;
  size_t s, cap;
};

template <class T>
Vec<List<T>*> balanced_copy(Vec<List<T>*> v, size_t k) {
  size_t total = 0;
  for (size_t i = 0; i < v.s; ++i) {
    List<T>* cur = v.data[i];
    while (cur) {
      total++;
      cur = cur->next;
    }
  }

  size_t m = (total + k - 1) / k;
  size_t full_lists = total / k;
  size_t last_size = total % k;

  if (last_size == 0) {
    full_lists = m;
    last_size = k;
  } else {
    full_lists = m - 1;
  }

  Vec<List<T>*> result;
  result.s = m;
  result.cap = m;
  result.data = new List<T>*[m];

  List<T>** current_new_list = result.data;
  List<T>** tail_next = nullptr;

  size_t remaining_in_current = k;

  for (size_t i = 0; i < v.s; ++i) {
    List<T>* cur = v.data[i];
    while (cur) {
      List<T>* new_node = new List<T>{cur->val, nullptr};

      if (tail_next == nullptr) {
        *current_new_list = new_node;
        tail_next = &(new_node->next);
      } else {
        *tail_next = new_node;
        tail_next = &(new_node->next);
      }

      remaining_in_current--;

      if (remaining_in_current == 0) {
        current_new_list++;
        tail_next = nullptr;
        remaining_in_current = (current_new_list - result.data == full_lists) ? last_size : k;
      }
      cur = cur->next;
    }
  }
  return result;
}