#ifndef CHARACTERISTICS_HPP
#define CHARACTERISTICS_HPP

namespace sharov {
  bool isNonIncreasingStep(int previous, int current);
  bool isLocalMaximum(int left, int middle, int right);

  class SequenceCharacteristics {
  public:
    SequenceCharacteristics();

    void add(int value);

    int getSize() const;
    int getMonDec() const;
    bool isLocMaxDefined() const;
    int getLocMax() const;

  private:
    int previous_;
    int before_previous_;
    int size_;
    int current_dec_length_;
    int max_dec_length_;
    int loc_max_count_;
  };
}

#endif
