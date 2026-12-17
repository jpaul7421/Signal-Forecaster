#pragma once
// Sorting and searching written from scratch.
//
//   merge_sort    stable, O(n log n) time, O(n) extra space. Used to put the loaded ticker
//                 files in a deterministic order.
//   lower_bound   binary search in a sorted vector, O(log n). Returns the first index whose
//                 element is not less than the key.

#include <cstddef>
#include <utility>
#include <vector>

namespace sf {

namespace sorting_detail {

template <typename T, typename Less>
void merge_range(std::vector<T>& items, std::vector<T>& scratch, std::size_t lo, std::size_t mid,
                 std::size_t hi, Less less) {
  std::size_t left = lo;
  std::size_t right = mid;
  std::size_t out = lo;
  while (left < mid && right < hi) {
    // Take from the right only when it is strictly smaller: equal keys keep their order.
    if (less(items[right], items[left])) scratch[out++] = std::move(items[right++]);
    else scratch[out++] = std::move(items[left++]);
  }
  while (left < mid) scratch[out++] = std::move(items[left++]);
  while (right < hi) scratch[out++] = std::move(items[right++]);
  for (std::size_t i = lo; i < hi; ++i) items[i] = std::move(scratch[i]);
}

template <typename T, typename Less>
void sort_range(std::vector<T>& items, std::vector<T>& scratch, std::size_t lo, std::size_t hi,
                Less less) {
  if (hi - lo < 2) return;
  const std::size_t mid = lo + (hi - lo) / 2;
  sort_range(items, scratch, lo, mid, less);
  sort_range(items, scratch, mid, hi, less);
  merge_range(items, scratch, lo, mid, hi, less);
}

}  // namespace sorting_detail

template <typename T, typename Less>
void merge_sort(std::vector<T>& items, Less less) {
  if (items.size() < 2) return;
  std::vector<T> scratch(items.size());
  sorting_detail::sort_range(items, scratch, 0, items.size(), less);
}

template <typename T>
void merge_sort(std::vector<T>& items) {
  merge_sort(items, [](const T& a, const T& b) { return a < b; });
}

template <typename T, typename Key, typename Less>
std::size_t lower_bound(const std::vector<T>& sorted, const Key& key, Less less) {
  std::size_t lo = 0;
  std::size_t hi = sorted.size();
  while (lo < hi) {
    const std::size_t mid = lo + (hi - lo) / 2;
    if (less(sorted[mid], key)) lo = mid + 1;
    else hi = mid;
  }
  return lo;
}

template <typename T>
std::size_t lower_bound(const std::vector<T>& sorted, const T& key) {
  return sf::lower_bound(sorted, key, [](const T& a, const T& b) { return a < b; });
}

}  // namespace sf
