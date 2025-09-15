/*
* Circular buffer implementation
* By Paschal Ahanmisi
* A Circular buffer continaer implementation taht when full
* overwrites existing elements

* It has a fixed capacity at compile time
* when a container is full it will overwrite the oldest  element in the
container
* Implementing random access to the elements both with subscript operator and
with iterators
*/
#include <algorithm>
#include <array>
#include <cassert>
#include <exception>
#include <iterator>
#include <print>
#include <stdexcept>
#include <string>
template <typename T, std::size_t N>
  requires(N > 0)
class circular_Buffer_iterator {
 public:
  using self_type = circular_Buffer_iterator<T, N>;
  using value_type = T;
  using reference = value_type&;
  using const_reference = const value_type&;
  using pointer = value_type*;
  using const_pointer = const value_type*;
  using iterator_category = std::random_access_iterator_tag;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;

 public:
  explicit circular_Buffer_iterator(circular_Buffer<T, N>& buffer,
                                    size_type const index)
      : buffer_{buffer}, index_{index} {}
  self_type& operator++() {
    if (index_ >= buffer_.get().size()) {
      throw std::out_of_range{
          "Iterator cannot increment past the end of the range "};
    }
    index_++;
    return *this;
  }
  self_type operator++(int) {
    self_type temp = *this;
    ++*this;
    return temp;
  }

  bool operator==(self_type const& other) const {
    return compatible(other) && index_ == other.index_;
  }

 private:
  std::reference_wrapper<circular_Buffer<T, N>> buffer_;
  size_type index_{0};
};

template <typename T, std::size_t N>
  requires(N > 0)
class circular_Buffer {
 public:
  using value_type = T;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using reference = value_type&;
  using const_reference = const value_type&;
  using pointer = value_type*;
  using const_pointer = const value_type*;
  using iterator = circular_Buffer_iterator<T, N>;
  using const_iterator = circular_Buffer_iterator<const T, N>;

 private:
  std::array<value_type, N> m_data_;
  size_type m_size_ = 0;
  size_type m_tail = 0;
  size_type m_head_ = 0;
  friend circular_Buffer_iterator<T, N>;

 public:
  constexpr circular_Buffer() = default;
  constexpr circular_Buffer(value_type const (&values)[N])
      : m_size_(N), m_tail(N - 1) {
    std::copy(std::begin(values), std::end(values), m_data_.begin());
  }
  constexpr circular_Buffer(const_reference v) : m_size_(N), m_tail(N - 1) {
    std::fill(m_data_.begin(), m_data_.end(), v);
  }
  constexpr size_type size() const noexcept { return m_size_; }
  constexpr size_type capacity() const noexcept { return N; }
  constexpr bool empty() const noexcept { return m_size_ == 0; }
  constexpr bool full() const noexcept { return m_size_ == N; }
  constexpr void clear() noexcept {
    m_head_ = 0;
    m_tail = 0;
    m_size_ = 0;
  }
  constexpr reference operator[](size_type const pos) {
    return m_data_[(m_head_ + pos) % N];
  }
  constexpr const_reference operator[](size_type const pos) const {
    return m_data_[(m_head_ + pos) % N];
  }
  constexpr reference at(size_type const pos) {
    if (pos < m_size_) return m_data_[(m_head_ + pos) % N];
    throw std::out_of_range{"Index is out of range "};
  }
  constexpr const_reference at(size_type const pos) const {
    if (pos < m_size_) return m_data_[(m_head_ + pos) % N];
    throw std::out_of_range{"Index is out of range "};
  }
  constexpr reference front() {
    if (m_size_ > 0) return m_data_[m_head_];
    throw std::logic_error{"buffer is empty"};
  }
  constexpr const_reference front() const {
    if (m_size_ > 0) return m_data_[m_head_];
    throw std::logic_error{"buffer is empty"};
  }
  constexpr reference back() {
    if (m_size_ > 0) return m_data_[m_tail];
    throw std::logic_error{"buffer is empty"};
  }
  constexpr const_reference back() const {
    if (m_size_ > 0) return m_data_[m_tail];
    throw std::logic_error{"buffer is empty"};
  }
  constexpr void push_back(T const& value) {
    if (empty()) {
      m_data_[m_tail] = value;
      m_size_++;
    } else if (!full()) {
      m_data_[++m_tail] = value;
      m_size_++;
    } else {
      m_head_ = (m_head_ + 1) % N;
      m_tail = (m_tail + 1) % N;
      m_data_[m_tail] = value;
    }
  }
  constexpr void push_back(T const&& value) {
    if (empty()) {
      m_data_[m_tail] = value;
      m_size_++;
    } else if (!full()) {
      m_data_[++m_tail] = std::move(value);
      m_size_++;
    } else {
      m_head_ = (m_head_ + 1) % N;
      m_tail = (m_tail + 1) % N;
      m_data_[m_tail] = std::move(value);
    }
  }

  constexpr T pop_front() {
    if (empty()) throw std::logic_error{"buffer is emoty"};
    size_type index = m_head_;
    m_head_ = (m_head_ + 1) % N;
    m_size_--;
    return m_data_[index];
  }
  iterator begin() { return iterator(*this, 0); }
  iterator end() { return iterator(*this, m_size_); }
  const_iterator begin() const { return const_iterator(*this, 0); }
  const_iterator end() const { return const_iterator(*this, m_size_); }
};

// Quick test
int main() {
  int b[] = {1, 2, 3, 4};
  circular_Buffer<int, 4> b1(b);
  assert(b1.size() == 4);

  b1.push_back(90);

  return 0;
}
