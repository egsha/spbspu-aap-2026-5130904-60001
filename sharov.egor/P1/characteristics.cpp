#include "characteristics.hpp"

namespace sharov {
  bool isNonIncreasingStep(int previous, int current)
  {
    return current <= previous;
  }

  bool isLocalMaximum(int left, int middle, int right)
  {
    return left < middle && middle > right;
  }

  SequenceCharacteristics::SequenceCharacteristics():
    previous_(0),
    before_previous_(0),
    size_(0),
    current_dec_length_(0),
    max_dec_length_(0),
    loc_max_count_(0)
  {}

  void SequenceCharacteristics::add(int value)
  {
    if (size_ == 0) {
      current_dec_length_ = 1;
    } else if (isNonIncreasingStep(previous_, value)) {
      ++current_dec_length_;
    } else {
      current_dec_length_ = 1;
    }
    if (current_dec_length_ > max_dec_length_) {
      max_dec_length_ = current_dec_length_;
    }
    const bool hasPreviousNeighbours = size_ >= 2;
    if (hasPreviousNeighbours && isLocalMaximum(before_previous_, previous_, value)) {
      ++loc_max_count_;
    }
    before_previous_ = previous_;
    previous_ = value;
    ++size_;
  }

  int SequenceCharacteristics::getSize() const
  {
    return size_;
  }

  int SequenceCharacteristics::getMonDec() const
  {
    return max_dec_length_;
  }

  bool SequenceCharacteristics::isLocMaxDefined() const
  {
    return size_ > 0;
  }

  int SequenceCharacteristics::getLocMax() const
  {
    return loc_max_count_;
  }
}
